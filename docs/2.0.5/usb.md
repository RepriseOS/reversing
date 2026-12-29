# USB device and disk mode

## Control endpoint

`USBDeviceTask_Run` is the body of the "USBDeviceTask" task. It runs `USB_RunDeviceLoop`, which handles endpoint completions and calls `USB_HandleSetupPacket` for each setup packet. Handlers run on that task and must not block. The device context is `USBDevice_bytes` long, with the setup packet at `USBDevice_setup` (`USBDevice_request_type`, `USBDevice_request`, `USBDevice_value`, `USBDevice_index`, `USBDevice_length`).

`USB_HandleSetupPacket` sorts requests three ways:

- Device-to-host requests go to `USB_DispatchControlRead`, which passes vendor reads to `USB_HandleVendorDeviceRead` (site `USB_HandleVendorDeviceRead_call`). That answers only `bRequest` 0x40.
- Host-to-device requests with data ask `USB_GetControlWriteBuffer` for a buffer (site `USB_GetControlWriteBuffer_call`), which accepts only class requests 0x21 and 0x22.
- Requests without data go to `USB_DispatchNoDataRequest` (site `USB_DispatchNoDataRequest_call`). Vendor request 0x40 there is `USB_HandleAppleVendorCommand`, which stores `wIndex` as extra current in mA while the bus is active and `wValue` as extra current while it is suspended. `USB_SetHostCurrent` adds the first to 100 (or 500 when configured) and sets the level.

A request nobody accepts stalls. `USB_StartControlTransfer` starts the data stage on an endpoint. For a write with data, `USB_RunDeviceLoop` passes each completed EP0 OUT packet to `USB_ContinueControlWrite` (site `USB_ContinueControlWrite_call`), which starts the next packet into the buffer from `USB_GetControlWriteBuffer` and, after the last, calls the class interface's handler through its vtable. A vendor write therefore stalls unless both sites are hooked. Apple's path limits `USBDevice_length` only by the buffer the handler returns. `USB_IsAccessoryMode` reports whether the device runs as an accessory rather than mass storage.

`USB_HandleSetupPacket` passes the buffer and length a read handler returns to `USB_StartControlTransfer`, which sends at most `USBDevice_max_packet` bytes (64). `USB_RunDeviceLoop` starts the next packet each time one completes on endpoint 0x80. The data stage ends when no bytes are left.

- The firmware adds no zero-length packet after the last bytes. A reply shorter than `USBDevice_length` whose size is a multiple of `USBDevice_max_packet` therefore gives the host no end marker, and the host waits for more. USB Debug makes such a reply 4 bytes longer. A reply of length 0 is sent as one zero-length packet.
- The controller reads each packet by DMA from the handler's buffer, after the handler has returned. The buffer must stay valid and unchanged until the last packet is sent or the next setup packet arrives. The next setup packet cancels a reply in progress before its handler runs.
- This path does not clean the data cache. The buffers for Apple's standard and vendor replies are addressed through `DRAM_UNCACHED_ALIAS`. A handler that returns a cached buffer has to clean its cache lines first. The transfer start clears bit 31 of the address, so both mappings work.

## Endpoints

The device layer has four endpoint slots (`USBEndpointSlots`).

| Address | Disk configuration | Audio configuration |
| --- | --- | --- |
| 0x02 OUT | mass storage | free |
| 0x04 OUT | free | free |
| 0x81 IN | free | audio stream |
| 0x83 IN | mass storage | HID |

Apple's interfaces never use 0x04. A further endpoint needs the address byte of a free slot changed.

`USB_SubmitInTransfer` and `USB_SubmitOutTransfer` move data and block unless `no_wait` is set. `USB_QueueIsoPackets` feeds an isochronous endpoint. `USB_SetEndpointStall` needs an endpoint that has a slot. `USBController_StartTransfer` does no cache maintenance.

`USBInterface` lists the methods of a class interface. `USB_FindInterfaceByEndpoint` finds the owner of an endpoint.

## Bus events

`USB_HandleSuspend` deactivates the interfaces of a configured device and stops the PHY clock. `USB_HandleResume` activates them again. The firmware never signals remote wake. It runs the controller in device mode only.

SET_FEATURE(TEST_MODE) stores the mode with `USBController_RequestTestMode`. `USBController_ApplyTestMode` starts it after the status stage. The stored mode lasts until `USBController_Start`.

## SCSI commands

`SCSI_DispatchCommand` runs each command in the mass storage task.

| Opcode | Handler | Notes |
| --- | --- | --- |
| 0x12 | `SCSI_HandleInquiry` | pages 0xc0 to 0xff hold SysInfo |
| 0x1b | `SCSI_HandleStartStopUnit` | requests or ejects the volume |
| 0x1c, 0x1d | `SCSI_HandleReceiveDiagnostic`, `SCSI_HandleSendDiagnostic` | drive data (meaning unverified), self-test |
| 0x3b, 0x3c | `SCSI_HandleWriteBuffer`, `SCSI_HandleReadBuffer` | mode 1 sets and reads the clock |
| 0xc6 | `SCSIFirmwareCommand_*` | writes the firmware partition |
| 0xd5 | `SCSI_HandleCommandD5` | purpose unverified |

It also accepts 0x00, 0x03, 0x15, 0x1a, 0x1e, 0x25, 0x28, 0x2a, 0x2f, 0x35, 0x55 and 0x5a. After a firmware begin or resize, an eject or the end of the USB session resets the iPod, also when the transfer is unfinished.

The 0xc6 commands can destroy data (read from the code). A resize always rewrites the partition table, and the data volume is lost. A write is not limited to the firmware partition.

## Disk mode

The storage arbiter (`StorageArbiter_Get`, `StorageArbiter_*` offsets) gives the data volume to one owner at a time. `StorageArbiter_Activate` enables arbitration, chooses the initial owner and notifies registered clients. At boot the owner is `DiskClient`, the OS side. USB mass storage uses a `ScsiDiskClient` from `ScsiDiskClient_Create`.

1. When the host selects the disk configuration, `USBMSC_Run` calls `SCSI_RequestMedium` (site `SCSI_RequestMedium_call`), which calls `ScsiDiskClient_Request`. This comes before the first SCSI command, so disk mode starts at the selection. A selection within a second of the last one ending keeps the earlier request and skips the call. `SCSI_HandleStartStopUnit` calls `SCSI_AcquireMedium`, which calls `ScsiDiskClient_Request` and polls `ScsiDiskClient_state` up to 80 times at 100 ms. If the request is not granted, the command fails with NOT READY, medium not present (ASC 0x3a).
2. `StorageArbiter_Request` asks the current owner through its yield slot. For `DiskClient` that is `DiskClient_Yield` (site `DiskClient_Yield_slot`), which posts `HardwareSource_DiskModeRequest` once with `HardwareEvent_Post` and returns 1. A yield slot that returns 0 refuses: the requester's state becomes `ScsiDiskClientState_Refused`, the SCSI side answers medium not present, and the UI stays up.
3. `HardwareEvent_MapSource` and `HardwareEvent_Dispatch` turn the source into `AppMessage_DiskModeRequest`. `SystemUI_DispatchSystemEvent` passes it to `App_HandleDiskModeRequest` (site `App_HandleDiskModeRequest_call`), which sets `App_disk_mode_requested` and shows the disk-mode screen.
4. `App_PollDiskModeEntry` calls `App_EnterDiskMode`, which sets `App_in_disk_mode` and runs `System_PrepareDiskMode`. That logs "Enter Disk Mode", stops playback, calls `System_SaveAll` and frees the databases. The volume goes to the SCSI client, whose state becomes `ScsiDiskClientState_Granted`.

`DiskClient_OnGranted` posts `HardwareSource_DiskGranted` (`AppMessage_DiskGranted`) when the volume comes back. `App` holds the pointer to the app object. The sequence and the refusal were seen.

## Leaving disk mode

At boot the library opens inline: `MediaBrowser_CreateRoot` opens the database and calls `Library_LoadDatabases` on the task that builds the app, and `App_library_load_started` starts set. No music-loading task runs at boot. The flag means loading has started, not finished; `App_PollMusicLoading` checks reload completion.

`App_EnterDiskMode` clears `App_library_load_started`. When the volume comes back, everything below runs on the UI task except the loading task:

1. `AppMessage_DiskGranted` reaches `App_HandleDiskGranted`. If `App_library_load_started` is clear, it starts a short app timer with handler `App_HandleReloadTimer`.
2. `App_HandleReloadTimer` calls `App_StartMusicLoading`, which returns early unless the arbiter's owner is `DiskClient` again and the app state allows the reload. Otherwise it creates the task with `MusicLoadingTask_Create`, starts it, starts a polling timer and sets `App_library_load_started`.
3. `MusicLoadingTask_Run` (site `MusicLoadingTask_Run_slot`) runs on its own task, "TMusicLoadingTask". It calls `Library_LoadDatabases` when a database is loaded, then refreshes the selection model unless the reload was cancelled.
4. `App_PollMusicLoading` runs on each polling tick until the task has finished, then calls `App_ExitDiskMode`. That checks `iPod_Control/Device` on the volume and, on failure, sets warm-boot tag 4 and resets. Otherwise it clears `App_in_disk_mode`, returns to the main menu with `Navigator_PopToMainScreen` (site `DiskModeExit_PopToMainScreen_call`) and calls `System_SaveAll`.

The OS owns the volume from `AppMessage_DiskGranted` on; `App_ExitDiskMode` is the UI-task point after the reload where it can be read. Steps 1–4 were seen. On the device, a sync and eject returns to the main menu without a reset.

`App_ExitDiskMode` has one caller, `App_PollMusicLoading`, and only `App_StartMusicLoading` starts the polling timer, after creating the task. A cancelled reload still ends the task, so the exit runs. If the starter returns early, nothing reaches `App_ExitDiskMode`.

The main menu is not rebuilt on exit. `Navigator_PopToMainScreen` pops back to the controller from before disk mode, and `MenuList_SetItemTable` binds the list views to the Main table again. It sees the same table id and keeps the old block list, so rows added in the meantime do not appear (seen).
