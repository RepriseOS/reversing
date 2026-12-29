# Power and sleep

## Sleep

`Power_EnterLightSleep(mode)` enters light sleep and returns after wake with a set of wake flags. The power controller is a state machine (`PowerController_Transitions`, `PowerController_StateHandlers`), and two state handlers call it:

| Caller | Mode | Entered by |
|---|---|---|
| `PowerController_HandleIdleSleep` (`PowerState_IdleSleep`) | 0 | `PowerEvent_Sleep` |
| `PowerController_HandleRequestedSleep` (`PowerState_RequestedSleep`) | 1 | `PowerEvent_SleepAgain`, from `PowerState_IdleSleep` only |

`PowerController_PostEvent` only queues an event. The UI loop runs one event per pass through `PowerController_RunNextEvent`, so two posted events take two passes. `PowerController_event_count` is the number of waiting events.

After an idle-sleep wake, `PowerController_HandleIdleSleep` posts `PowerEvent_SleepAgain` when `PowerController_sleep_after_wake` is set; it posts `PowerEvent_Sleep` after a wake with the hold switch on and after some other wakes, and otherwise restores the UI. Only `PowerController_SetSleepAfterWake` sets the flag, on hardware message 0x11 (sender unknown). No button, timer or setting leads to mode 1 directly. The mode 1 wake calls the display object's vtable +8 method, which reloads the identity gamma ramp (see [Display pipe](display.md#gamma)). To reach mode 1 in the emulator, set the flag by hand before an idle sleep.

Light sleep was seen only on battery or USB power. On the power adapter the iPod stays awake, so sleep hooks (site `Sleep_Idle_call` or `Sleep_Request_call`) never run there. TODO: confirm on hardware.

### While music plays

The media player and the radio tell the power controller when playback starts and stops. `PowerController_NotifyPlaybackStarted` and `PowerController_NotifyPlaybackStopped` post the events.

| State | Display | Next on `PowerEvent_BacklightTimeout` |
|---|---|---|
| `PowerState_PlayingBacklightOn` | on | `PowerState_PlayingBacklightOff` |
| `PowerState_PlayingBacklightOff` | backlight off | `PowerState_IdleClock` after 60 s |
| `PowerState_IdleClock` | clock (`RES_NowPlaying_Idle_Screen`), backlight off | |

The clock needs battery power. On external power `PowerController_HandlePlayingBacklightOff` starts no timer.

### While the recording screen is open

`RES_VoiceMemos_Screen` posts `PowerEvent_RecordingOpened` when it opens and `PowerEvent_RecordingClosed` when it closes. Between them the state is `PowerState_RecordingBacklightOn` or `PowerState_RecordingBacklightOff`. Both ignore `PowerEvent_Sleep` and `PowerEvent_IdleTimer`, so the iPod stays awake, also during a pause. The backlight follows its timer.

### Charging screen

On external power the way to sleep ends in `PowerState_Charging`. `PowerController_HandleCharging` opens the screen of `ChargingScreen_Create`. Its layout is `RES_ChargingMode_Charging_Layout` or `RES_ChargingMode_Charged_Layout`.

`PowerController_screen` holds the clock or the charging screen. `PowerController_CloseScreen` closes it.

### Timers across sleep

An armed `EventTimer` keeps its deadline as an absolute `Clock_GetMicroseconds` value. No code shifts or restarts the timers after a wake.

After requested sleep the count restarts at 0 and the old deadlines stay. `TimeManager_Run` compares with a signed difference. A deadline of 2^31 µs (about 35.8 minutes) or more counts as passed, and the timer expires on the task's first pass (seen with shifted deadlines in the emulator). A timer with a smaller deadline runs late by the count at the sleep.

`PowerController_HandleRequestedSleep` runs on the UI task (seen), at priority 0x34. `Power_EnterLightSleep` raises the task to priority 2 and masks interrupts before the sleep. After the wake it unmasks them, restores the priority and then waits for the PMU. TimeManager has priority 0x31, so from the restored priority on it can run before `Power_EnterLightSleep` returns. In the emulator its first pass came after the return.

Kernel ticks stand still during both sleeps. The wait of `TimeManager_Run` continues after the wake with the ticks it had left.

Code that moves the deadlines has to take these facts into account:

- A timer armed after the restart already has a deadline in the new count.
- `TimeManager_wake_us` is in the same count as the deadlines. `TimeManager_Unlink` compares the two.
- `TimeManager_Run` works out its wait again only after `TimeManager_semaphore` is posted or its wait ends.
- `TimeManager_lock` is recursive, so its owner can arm timers. If the owner stops or arms an expired timer that TimerEventManager is still handling, both tasks hang (from the code).

Idle sleep (mode 0) does not call `Platform_InitMicrosecondCounter`. It gates most clocks off through `ClockRegister_PowerGate0` and `ClockRegister_PowerGate1`. TODO: check on hardware whether the count stands still during idle sleep.

## CPU speed

`CpuSpeed_level` runs from 0 (fastest) to 3. `CpuSpeed_Apply` picks it from the request bits, the boost and the governor's level. `CpuSpeed_dividers` holds the clock dividers of each level. The core voltage is 1200 mV at level 0 and 1100 mV at the others.

| Level | CPU clock | Bus clocks | Bus dividers |
|---|---|---|---|
| 0 | 216 MHz | 108, 54 MHz | 2, 4 |
| 1 | 108 MHz | 54, 27 MHz | 4, 8 |
| 2 | 36 MHz | 18, 9 MHz | 12, 24 |
| 3 | 18 MHz | 9, 9 MHz | 24, 24 |

The clocks follow from the PLL setup in [soc.md](soc.md#clocks). The power log of the firmware prints 192, 96, 32 and 16 MHz for the four levels: it divides the constant `CpuSpeed_FullMHz`.

The disk holds level 0 while it has power (`CpuSpeedRequest_Disk`), idle or busy. The bit can be cleared while the powered disk is idle. Set it again and call `CpuSpeed_Apply` before the next read; reads are then correct (seen on an iPod Classic with a flash adapter).

A boost holds level 0. It is a counter: `CpuSpeed_RunGovernor` subtracts 50 per pass and waits 100 ticks between passes. TODO: measure the clock of each level on hardware.

## Saving state

`System_SaveAll` flushes the media database state, the event log and `Preferences_FlushIfDirty`, which writes `iPod_Control/Device/Preferences` only when its dirty flag is set. It has three callers, USB disk mode among them, so site `Preferences_FlushIfDirty_call` fires on every full save.

## Preferences and the clicker

`Preferences_FlushIfDirty` writes the object at `App` → `App_browser` → `MediaBrowser_preferences`. Its dirty byte is `PreferencesFile_dirty`: `Preferences_MarkDirty` sets it, and `Preferences_FlushIfDirty` clears it once the file is open, whatever the write returns. A setting change starts no timer and sends no notification; the file is written at the next flush.

Settings change preferences through the preferences service (`Service_Preferences`, returned by `PreferencesService_Get` and held at `SettingsModel` + `Preferences_object`). `Preferences_set_method` takes `(service, property, Service_Preferences, value)`; the value `Preference_Toggle` cycles the setting. `Preferences_get_method` takes `(service, property, Service_Preferences)` and returns the value.

`Preference_Clicker` holds `Clicker_Both`, `Clicker_Off`, `Clicker_Headphones` or `Clicker_Speaker`. Setting it stores the choice in the service and calls `Preferences_SetClickerRoute`, which writes the route bits (`ClickerRoute_Speaker`, `ClickerRoute_Headphones`; Both is 3, Off 0) to `PreferencesFile_clicker_route` and to `ClickerRoute`, and marks the file dirty only if the bits changed. The click code reads `ClickerRoute` on every click (seen), not the file copy. Writing `PreferencesFile_clicker_route` directly changes what the next flush writes without touching the clicks or the dirty byte. Stock Settings labels 0x608f "Speaker" and 0x6090 "Headphones". RepriseOS found the routing reversed on the device, and the names here follow the routing. TODO: check the routing on hardware.

`SettingsModel_ToggleClicker` (`ToggleSetting_Clicker` in `Settings_HandleAction`) sets `Preference_Toggle`: Both becomes Off; Off, Headphones and Speaker become Both. It then calls `SettingsModel_NotifyClicker` for `SettingsProperty_ClickerImage`, `SettingsProperty_ClickerValue` and `SettingsProperty_ClickerDescription`; `SettingsModel_GetProperty` answers all three for every value. The value is the Off, Speaker, Headphones or On string (Both shows "On"), the description the matching `RES_Settings_Clicker*_Description`, and the image `RES_Settings_ClickerOn_Image` when route bit `ClickerRoute_Speaker` is set, else `RES_Settings_ClickerOff_Image`. 0x6090 was seen showing Headphones with the On picture and 0x608f Speaker with the Off picture.

## Disk power

`Disk_GetPowerState` reports whether the ATA block is powered. Unpowered means the disk is not spinning; powered does not prove it is, since a powered disk can be in standby. It only reads registers: the disk driver reports its clock gate in `ClockRegister_PowerGate0`, `PowerGate0_ATA` or `PowerGate0_CEATA`. It takes no lock and sends no command, so any task can poll it.

### ATA and CE-ATA drives

`Disk_SelectDriver` picks the driver once, from a GPIO pin (`Disk_GetStorageKind`). `Disk_Driver` then points to `ATA_DriverTable` or, on the 2007 iPods with a CE-ATA drive, to `CEATA_DriverTable` (seen). The two tables have the same layout, and the methods take the same arguments. A hook on one table sees nothing of the other.

| | ATA | CE-ATA |
|---|---|---|
| Read and write slots | `ATA_DriverTable_ReadSectors`, `ATA_DriverTable_WriteSectors` | `CEATA_DriverTable_ReadSectors`, `CEATA_DriverTable_WriteSectors` |
| Unit of `lba` and `count` | 512 bytes | 512 bytes |
| Start of the drive | `ATA_Open` waits up to 10 s for it | `CEATA_Init` starts the bus and the drive. `CEATA_Open` only reads IDENTIFY |
| Registers in the drive record | `ATADrive_registers` is the task file | `ATADrive_registers` holds the ATA address, which this drive does not use |
| `ATADrive_open` | 1 while open | the same |

`Disk_ReadBlocks` and `Disk_WriteBlocks` call the slots for all file traffic. They count in units of 4096 bytes and convert, so `lba` and `count` arrive as multiples of 8. `CEATA_ReadSectors` and `CEATA_WriteSectors` do not round, so a direct caller has to keep to multiples of 8 for a drive with 4096-byte sectors.

Power is the same for both. `DiskHoldTask_Run` and `DiskPowerTask_Run` go through `Disk_Driver`:
- Up: `Disk_SetPower(1)`, then `Disk_InitAndOpen` through `ScsiDiskMedia_HandlePowerEvent`. This runs at every power-up.
- Down: `Disk_Standby(0)`, which also closes the drive, then `Disk_SetPower(0)`.

Drive limits, commands and partitions are in [disk.md](disk.md). UI timers are in [ui.md](ui.md).

## Clock and reset

`Clock_GetMicroseconds` returns the 32-bit timer register `ClockRegister_Microseconds`, which wraps after 2^32 µs (about 71.6 minutes). `Platform_InitMicrosecondCounter` configures, clears and starts the timer. The OSOS entry code calls it early, so the count starts at OSOS start, not SoC reset. `Hibernate_Resume` calls it again, so the count restarts at 0 after requested sleep (mode 1). No other tick counter since boot is known.

`SetWarmBootModeTag` copies an 8-byte tag to `WarmBootTag_address` in IRAM. The modes are `WarmBootMode_None` through `WarmBootMode_RetailOS`, with tags "--------", "diskmode", "diskscan", "softupdt" and "retailOS". `ResetSocAndWait` stops the watchdog, requests a software SoC reset and spins until it happens. `System_CheckVolumeOrRestart`, the first call in `App_ExitDiskMode`, sets `WarmBootMode_RetailOS` and resets when its volume check fails. IRAM retention depends on the reset path: the reserved tail below `IRAM0_END` keeps the crash record across a controlled software restart. BootROM owns the context word at the top of IRAM.

TODO: establish crash-record retention for cold reset and power loss.

## PMU memory

`PMU_ReadMemory(offset, count, buffer)` and `PMU_WriteMemory(offset, count, buffer)` access the PMU general-purpose bytes and return zero on success. The physical bank has eight bytes; stay within it even though the wrappers accept a wider range.

| Bytes | Ownership |
|---|---|
| 0–3 | Apple's `rtcV` clock-metadata validity marker |
| 4–5 | Clock metadata, including the signed quarter-hour time-zone offset |
| 6–7 | Ownership unknown |

Clock initialisation and clock changes read or rewrite bytes 0–5.

TODO: identify ownership and power-loss retention of PMU bytes 6–7.

The wrappers take PMU/I2C locks, and Apple's lower-level polling path uses shared transfer state and unbounded waits. An interrupted operation can hold a lock or the bus, so panic handlers cannot use them.

## PMU, battery and charger

The PMU answers at I2C address 0x73. `PMU_ReadRegisters` and `PMU_WriteRegisters` reach any register; hold `PMU_Lock`, then `I2C0_Lock`. The supply functions below take both locks themselves.

| Supply | Function | Values used |
|---|---|---|
| USB | `PMU_SelectUsbSupply` | 3300 mV active, 3000 mV idle |
| Audio codec | `PMU_SetCodecSupply` | 1800 mV, 2400 mV for recording and analog input |
| Dock accessory | `PMU_SetHcldo` | 3300 mV |
| Disk | `PMU_SetDiskSupply` | on or off |

`Power_GetSource` names the power source. `PMU_ReadAdcMillivolts` reads the battery and the USB data lines. `Battery_StepThresholds` holds 15 battery steps from 3569 to 4011 mV.

`Charger_SetEnabled` stops and allows charging. A later power change can allow it again. Use it to stop charging: the effect of a low current level depends on the level before it. `Charger_GetState` reads the charger. `UsbPower_SetCurrentLevel` limits the USB current to 100, 500 or 1000 mA. OSOS does not set the charge current of the external charger.

The disk needs 3400 mV on battery. Below that `Disk_SetPower` waits. When the battery stays low, `LowBatteryTask_Run` starts a 10000-tick timer and then turns the iPod off through `PMU_RequestShutdown`. Connecting power stops the timer. An accessory can stop charging with general lingo command 0x26, until it detaches or a later power change allows charging again (read from the code). A low system voltage without external power turns the iPod off at once.

## I2C bus

The known I2C devices share one bus: 0x73 PMU, 0x4a audio codec, 0x39 headset chip. A task reads a register in four steps: `I2C0_Lock`, `I2C0_Write` with the register number, `I2C0_Read`, `I2C0_Unlock`. Transfers start at least 100 µs apart. `I2C0_RecoverBus` resets a stuck controller.

## Panic backlight

`PMU_BacklightEnableRegister` controls LEDENA. Writing `PMU_BacklightEnabled` turns the backlight on without changing brightness, current limits, voltage protection or power rails. The panic path polls `I2C0Controller` with bounds, enables only the `PowerGate1_I2C0` gate and refuses a bus transaction already in progress.

Clear stale transfer-completion flags before START. Byte progress uses `I2C_ByteDone`; a completion flag left by an earlier transfer says nothing about the new byte. Check `I2C_StatusNack` after each transfer stage. Bound the controller-ready, byte-completion, settling and STOP waits so a backlight failure cannot block the crash screen or restart.
