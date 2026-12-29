# Accessories

The firmware knows an accessory in one of four ways. iAP accessories speak a serial protocol over the dock connector or USB. Simple docks have a resistor on the accessory-detect pin. Headset remotes sit on the headphone jack. A USB host uses the iPod as a disk (see [usb.md](usb.md)).

## Types

| Accessory | How the iPod knows it | Code |
|---|---|---|
| Dock with buttons, remote | lingo 2 | `IAPSimpleRemote_HandleCommand` |
| Remote with a display | lingo 3 | `IAPDisplayRemote_HandleCommand` |
| Car stereo, speaker with its own menu | lingo 4 | `IAPExtendedInterface_HandleCommand` |
| Microphone on the dock | lingo 1 | `IAPMicrophone_HandleCommand` |
| FM transmitter | lingo 5 | `IAPTransmitter_HandleEvent` |
| FM radio remote | lingo 7 | `IAPTuner_HandlePacket`, see [audio.md](audio.md) |
| Speaker with tone presets | lingo 8 | `IAPEqualizer_HandleCommand` |
| Digital audio | lingo 10 | `IAPDigitalAudio_HandleCommand` |
| Hardware tester | lingo 11 | `IAPHardwareTest_HandleCommand` |
| Radio that tags songs, storage | lingo 12 | `IAPStorage_HandleCommand` |
| Component and composite TV cable | authenticated iAP accessory with a known name | `IAPGeneral_HandleEvent` |
| Resistor dock | `ResistorAccessory_ReadId` | `ResistorAccessoryTask_Run` |
| Headset with remote | I2C chip behind the jack | `MikeyTask_Run` |
| Headphones | GPIO `HeadphoneJack_GpioPin` | `HPhoneDetTask_Run` |

`IAPModelLingoes` lists the transports and lingoes of each hardware version. The iPod classic has version 0x13 with lingo mask 0x1dbf. That is lingoes 0 to 5, 7, 8, 10, 11 and 12. Lingo 6 (USB host) and lingo 9 (Nike+ and gym equipment) are left out. A lingo that is left out gets the object of `IAPDisabledLingo_Construct`.

## Lingoes

Each lingo is an object with a command handler at vtable +8 and an event handler at +0xc. `IAPPorts_SetLingoEvents` stores which `IAPLingoEvent_*` bits the lingo wants. Lingoes post what they receive with `NotificationCenter_Post`, and an observer such as `AccessoryManager_OnNotification` turns it into an event for the interface.

A lingo that needs authentication starts at state 4, after the certificate. State 6 follows the signature (see [iap-auth.md](iap-auth.md)). `IAPManager_IsPortAuthenticated` accepts states 4, 5 and 6.

The general lingo compares an accessory's name with "Apple Component AV Cable" and "Apple Composite AV Cable" after sleep. It asks other serial accessories to identify themselves again. An authenticated accessory for video sets `AccessoryStatus_SetVideoAccepted`, which TV out needs.

## The incoming queue

Packets and lingo timers run on the `CIapIncomingProcessThread` task, one at a time. `MessageThread_Run` takes a message and calls `IAPIncoming_HandleMessage`. The loop holds no lock during that call.

`IAPIncoming_Post` returns before the handler runs, so a slow handler leaves the senders free. The queue has 30 places. When it is full, `IAPIncoming_PostPacket` drops the packet of the dock serial port. The other transport keeps its data, and `IAPIncoming_ResumeTransport` makes it post again (read from code).

Events of the ports, such as plug and unplug, come from `IAPManager_HandleEvent` on other tasks. They reach the lingoes while a packet waits.

Disk mode starts once every file on the disk is closed, and that wait has no timeout. An accessory closes its files with lingo 12 packets, which go through the same queue. A hook that waits in the handler while an entry of `IAPStorage_files` is open holds up that packet too, and disk mode never starts.

One message can hold several packets. `IAPIncomingMessage_Data` carries raw bytes, and `IAPIncoming_HandleData` handles each packet in them.

An accessory can connect while the library loads after disk mode. `MediaArtworkProvider_Stop` aborts while the artwork provider's state is 0. `RemoteUI_Activate` calls it when the Remote UI screen opens.

## Resistor ids

`ResistorAccessory_ReadId` gives 0 to 15, or `ResistorAccessory_None`. The general lingo receives a new id as event 0x80. It waits for an iAP identification before it reports an accessory by its resistor alone (inferred from the open request it adds). Id 1 repeats the baud rate detection. Id 11 changes a charging-related PMU setting (meaning unverified). TODO: match the other ids with products.

## Speakers and Tone Control

The Speakers item of the Main menu follows lingo 8. Commands from the iPod:

| Command | Payload | Answer |
|---|---|---|
| 1 get current preset | none | 2: u8 index |
| 3 set current preset | u8 index | 0: u8 status, u8 command |
| 4 get preset count | none | 5: u8 count |
| 6 get preset name | u8 index | 7: u8 index, UTF-8 name |

1. The accessory reaches authentication state 4. The iPod sends 4, then 1, then 6 for each preset.
2. The last name posts `EqualizerNotification_Ready`. A count of 0 and four attempts without an answer do the same.
3. `SpeakersMenu_Show` makes the item visible.
4. `SpeakersMenu_Hide` hides it when an accessory with lingo 8 leaves.

Tone Control lists the preset names. Choosing one calls `AccessoryEqualizer_SetPreset`, which sends command 3. Backlight and Large Album Art are settings of the iPod (`Preference_SpeakersBacklight`, `Preference_SpeakersLargeAlbumArt`). The accessory hears nothing about them.

## Storage and song tags

Lingo 12 needs `IAPManagerMode_PowerOn` and an authenticated accessory. Numbers are big-endian. Commands from the accessory:

| Command | Payload | Answer |
|---|---|---|
| 1 get capabilities | none | 2, below |
| 3 open file | u8 mode, name | 4: u8 handle |
| 7 write | u32 offset, u8 handle, data | 0 |
| 8 close | u8 handle | 0 |
| 0x10 get free space | none | 0x11: u64 bytes |
| 0x12 open feature file | u8 type | 4: u8 handle |

While the disk drains for disk mode, its free space reads as 0. Opening a file for writing and writing then get status 3. Opening for reading fails too, and `IAPStorage_OpenFile` leaks the handle of a failed open. A leaked handle keeps disk mode from starting until a restart (read from code).

Command 0 holds a status, the command and the handle. The status is 0 for success, 3 for no space or no handle, 4 for a bad payload, 0xd for a bad handle and 0x10 outside `IAPManagerMode_PowerOn`.

The capabilities are 22 bytes: u64 disk size, u32 largest file (0x40000000), u16 largest write (`IAPStorage_MaxWriteBytes`), u16 0, u16 10000, u8 200, u8 0, u8 1, u8 2. The last two look like version 1.2, and the meaning of 10000 and 200 is unverified.

Command 3 opens a file in `/iPod_Control/Device/Accessories`. Each port has 16 handles. Commands 0x80 to 0x91 answer requests the iPod sends to storage in the accessory.

A song tag is a feature file of type `IAPFeatureFile_RadioTag`:

1. The radio sends 0x12 with the single byte 1.
2. `IAPStorage_OpenFeatureFile` checks for `IAPStorage_MinFreeBytes` of free space and creates `Tags/<number>.plist`. It answers with the handle. Every other payload is answered with status 4.
3. The radio writes the plist in pieces with command 7. The iPod hashes them.
4. The radio sends 8. `IAPStorage_FinishFeatureFile` closes the file and writes the signature to `Tags/<number>.p7`.

The radio starts a tag. No command from the iPod asks for one, and the firmware has no text or button for tagging. The radio decides by itself when its tag button works, from the station data it receives. Lingo 7 carries no tag command that `IAPTuner_HandlePacket` accepts.

## Remote UI

Two screens replace the menus while an accessory is in charge.

| Screen | Opens | Closes |
|---|---|---|
| `RemoteUI_Screen` | an accessory with lingo 4 enters Remote UI mode | the mode ends, back to the Main menu |
| `Unsupported_Screen` | `AboutAccessory_HandleEvent` on `AccessoryEvent_AuthenticationFailed` | one screen back (trigger unverified) |

General lingo command 5 enters the mode and command 6 leaves it. Command 3 asks for it. An accessory that identifies itself with command 1 as lingo 4 enters the mode at once. On the dock's serial port, entering needs a resistor id from 0 to 15. The mode also ends when the accessory leaves or its authentication fails. The commands run `IAPExtendedInterface_EnterRemoteUI` and `IAPExtendedInterface_ExitRemoteUI`, which call `RemoteUI_SetActive`. `RemoteUI_ApplyState` then pushes or pops the screen on the interface task.

`RemoteUI_Screen` has two layouts. It opens with `RemoteUI_Screen_Main`. Lingo 4 command 0x32 sends a picture in pieces, up to 310 x 168 pixels:

| Piece | Payload |
|---|---|
| first | u16 0, u8 format, u16 width, u16 height, u32 bytes per row, pixels |
| next | u16 index, pixels |

Format 1 has 2 bits per pixel, 2 and 3 have 16. A row is padded to 4 bytes. `RemoteUI_SetImage` stores the finished picture and switches to `RemoteUI_Screen_DisplayImage`. Without a picture it switches back.

`RemoteUI_HandleAction` consumes the wheel, Play/Pause, Next, Previous and Select on this screen.

## Hardware test lingo

Lingo 11 lets an accessory operate the iPod's hardware. The classic has it enabled. The name is ours, from what the commands do.

| Command | Payload | Effect | State 6 |
|---|---|---|---|
| 1 | u8 0 or 1 | leaves the USB role in use, enters role 1 for 0 and role 0 for 1; refused over USB | yes |
| 2 | u8 0 or 1 | plays the codec's analog input for 1, returns to digital playback for 0 | yes |
| 5 | u8 0 or 1 | stops or starts the disk reader | yes |
| 6 | u8 key, u8 down | presses or releases a `UIKey_*` button | no |
| 7 | none | resets the iPod at once | yes |
| 8 | none | answers 9 with a text ending in 0 | no |
| 0xa | u32 tone, u32 duration | plays a tone | no |
| 0xb | none | puts the iPod to sleep | no |
| 0xc | u8 0 or 1 | backlight off or on | no |
| 0xd | none | answers 0xe with u32 battery millivolts | no |

"State 6" marks the commands that check for a finished authentication. The handler of the others has no such check. TODO: test on an iPod whether an accessory without authentication reaches them. Command 0 is the acknowledgement with u8 status and u8 command. The text of command 8 is a system value (`AccessoryStatus_Get` vtable +0x38, meaning unverified).

## Nike+

The firmware carries Nike+ for other models. The parts:

- Lingo 9, `IAPSports_HandleCommand`. It takes the receiver's version and 28-byte sensor packets.
- `MainMenu_NikePlus_Item`, whose action is `HandleNikePlusSelected`.
- `TrainerScreen_Create`, the controller for workouts and the PowerSong.
- More than 200 resources named `NikePlus_*` for workouts, history, calibration and the remote.
- The spoken feedback. Own code can use it ([voice-prompts.md](voice-prompts.md)).

The classic cannot use the others. `IAPModelLingoes` leaves lingo 9 out, so a receiver finds no handler. No code makes the menu item visible.

## Headphone jack at boot

GPIO `HeadphoneJack_GpioPin` has these readers: `HeadphoneJack_ReadPin` in the "AudioOutStateTask" task, `TopPlugTask_Run`, `HPhoneDetTask_Run` and the wake path of `PowerController_HandleIdleSleep`. Each task runs its own loop. None of them mounts the disk or starts the interface, so an empty jack holds up neither (read from code).

A headset with a remote that is in the jack before startup is set up like one that is plugged in later. Seen in the emulator:

1. `HPhoneDetTask_Run` stores 0 in `HeadphoneJack_reported`, because `HeadphoneJack_detector` is null at that point.
2. `TopPlugTask_Run` creates the detector 60 ms later and signals `KernelSemaphore_HeadphoneJack`.
3. `HPhoneDetTask_Run` sees the plug stay in for 1000 ms and signals `KernelSemaphore_MikeyPlugChange`.
4. `MikeyTask_Run` runs `Mikey_Init`, and the chip's interrupt then starts `Mikey_IdentifyHeadset`.

After sleep, `Mikey_RequestSetup` starts step 4 again (read from code).
