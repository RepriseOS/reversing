# Kernel services and events

## Kernel objects

A kernel tick is 1 ms. Every call below needs a task. An interrupt handler may call only `Event_Signal` and `Semaphore_PostFromInterrupt`. `Condition_Signal` with 1 changes the waiter list without masking interrupts, so it can lose a waiter.

| Need | Call | Limits |
|---|---|---|
| Own task | `Process_Spawn` | 80 tasks for the whole system, those of the firmware included. The entry function returns to end the task. `Kernel_TerminateTask` does not release locks |
| Wait for an interrupt | `Kernel_WaitSemaphoreTimeout` | One task per semaphore. Signals do not count up |
| Counting semaphore | `Semaphore_Create` | 150 numbers for the whole system, shared with every condition wait. An empty pool is not reported |
| Lock | `Lock_Init` | 512 resources for the whole system. An empty pool is not reported. The owner may take it again |
| Wait for a state | `Condition_Wait` | The caller holds the lock once |
| Messages | `MessageQueue_Create` | The four kernel queues belong to the firmware |
| Signal after a time | `Kernel_StartTimer` | 16 timers for the whole system. `Kernel_FreeTimer` returns one, also after it has run out |
| Callback after a time | `EventTimer_callback` | Runs on the TimeManager task under its lock, so it only signals |

## Events

Handlers on the UI task must return quickly. A handler on another task only signals its own task.

| Change | Subscribe with | Value | Runs on |
|---|---|---|---|
| Track, chapter skip, stop, volume | `Observer_AddSubscription` on `NowPlayingModel_Get()` | `NowPlayingEvent_*` | the observer's task |
| Player events | `ListenerList_Add` on `MediaPlayer_listeners` | `MediaPlayerEvent_*` | the calling task, list locked |
| Volume | `ListenerList_Add` on the list at `Volume_Get()` +0x14 | `VolumeEvent_Changed` | the calling task, list locked |
| Headphones, external power, time zone | `UI_SetRootEventHandler`, kind `Event_Notification` | `AppMessage_*`, `SystemEvent_TimeZoneChanged` | UI task |
| Battery level | the same | `AppMessage_HalfMinute`, then `App_GetBatteryLevel` | UI task |
| Hold, USB power, alarm, clock set by the computer | `HardwareEvent_SetHandler`; read `HardwareEvent_handler` first and call it | `HardwareEventIndex_*` | the task that saw the change |
| Date and time set on the iPod | `RTC_SetTimeHook`; read `RTC_time_hook` first and call it | none | UI task |
| Every clock write | `RTC_WriteClock_entry` | the new time | the calling task |
| Accessories | `NotificationCenter_AddObserver` | `NotificationTopic_*` | iAP task, no lock, no removal |
| Sleep, wake, backlight | the sites of the power controller | `PowerState_*` | UI task |
| Disk spins down | `ATA_Standby`, `CEATA_Standby` | none | the calling task |

`UI_SetRootEventHandler` keeps one handler per kind for the whole system. A second call replaces the first, and no call that reads it was found.

An observer is an `EventRecipient`. `EventRecipient_Construct` with 0 binds it to the calling task. That task needs a message queue and the handlers of `UI_RegisterMessageHandlers`. The sender waits for observers on other tasks. `Observer_RemoveFromAllSubjects` comes before the memory is freed.

Seen on stock 2.0.5: a periodic `Kernel_StartTimer`, a root handler that got the external power, headphone and half-minute codes, and an observer on `NowPlayingModel` that got `NowPlayingEvent_ItemChanged` and `NowPlayingEvent_VolumeChanged`. A pause sent it no event. Use `MediaPlayerEvent_PlayStateChanged` for a pause. Playback that crosses a chapter boundary sends it none either, see [chapters.md](chapters.md). The other rows are read from the code.

## Alarms that wake the iPod

`WakeAlarm_SetSlot` takes slots 0 to 4. The sleep time-out uses slot 1, and `WakeAlarm_Set` uses 2 to 4. The PMU gets the earliest slot. When it runs out, the firmware clears the slot and signals its semaphore.

TODO: test slot 0 on an iPod. The emulator has no clock alarm.
