# Input: click wheel buttons

`Wheel_HandleInterrupt` decodes each button packet from the wheel controller into the held-button mask at `WheelState_buttons` in `WheelState`:

| Bit | Button |
|---|---|
| `WheelButton_Center` | Center |
| `WheelButton_Next` | Next |
| `WheelButton_Previous` | Previous |
| `WheelButton_Play` | Play/Pause |
| `WheelButton_Menu` | Menu |

`Wheel_RunTask` polls the controller once at start. On each packet `Wheel_DispatchButtonChanges` compares the mask with `WheelState_reported_buttons` and calls `Input_HandleButton` for each change. `Input_HandleButton` maps the button to a UI key through `ButtonKeyCodes` and may swap Menu with Play and Next with Previous for a rotated layout. The mask always reports the physical button. `Input_FilterButton` then ignores a press less than 100 ms after the last press it recorded, unless it is the same button. It also ignores the release of that press. An ignored press and a repeat inside the 100 ms are not recorded.

Any task can read `WheelState_buttons` to see which buttons are held. A button held from power-on was seen there by the time `Preferences_LoadFile_call` runs.

## Hold switch

The hold switch is not polled. When its GPIO changes, the GPIO handler reads the raw bit and calls `HoldSwitch_NotifyRawChange` (site `HoldSwitch_NotifyRawChange_call`), which posts `HardwareSource_HoldChanged`. `HardwareEvent_Dispatch` reads `HoldSwitch_GetLogicalState` and, if it differs from its cached state, emits `AppMessage_HoldOn` or `AppMessage_HoldOff`. `SystemUI_DispatchSystemEvent` passes both to `SystemUI_HandleHoldChange` on the UI task (site `SystemUI_HandleHoldChange_call`) and marks them handled, so screen controllers never see a hold change. That handler updates the lock state and releases held keys.

`Input_HandleButton` and `PowerController_HandleIdleSleep` call `HoldSwitch_GetLogicalState` directly on each press or idle check, so key gating does not depend on the event. `HoldSwitch_GetLogicalState` reads the switch over the PMU bus through `HoldSwitch_ReadHardwareBit` on every call, and was seen called from several tasks: `Input_HandleButton` on the wheel task, `HardwareEvent_Dispatch` on its own task after a hold change and on the UI task after wake, and `PowerController_HandleIdleSleep` on the UI task. Its one-instruction thunk and `HoldSwitch_ReadSetting` both reach it, so an override goes at site `HoldSwitch_GetLogicalState_entry`. No reads were seen while idle. Injecting a hold state means replacing `HoldSwitch_GetLogicalState` and then posting `HardwareSource_HoldChanged`. TODO: try hold injection.

## Wheel touch and injection

`WheelState_touch` is the finger position (0 to `WheelPositions` - 1) OR `WheelTouch_Down`, and 0 when lifted. `WheelState_threshold`, `WheelState_motion`, `WheelState_position`, `WheelState_reported_position`, `WheelState_touch_count` and `WheelState_previous_touch` are the accumulator's working fields. `InputWheel_AccumulateMotion` counts a move when threshold ≤ |delta| < 36. `ListView_HandleWheel` sets the list's own threshold, 4 or 6, and carries the remainder. `WheelState_notify_pending` marks a queued wheel notification. The UI updates `WheelState_reported_position` when it consumes motion. Lifting also updates it, discarding unconsumed motion.

To inject input, do what `Wheel_HandleInterrupt` does:
- buttons: write the mask to `WheelState_buttons`;
- touch: write the position OR `WheelTouch_Down` to `WheelState_touch`;
- lift: write 0 to `WheelState_touch`, 6 to `WheelState_threshold` and 0 to `WheelState_motion`.

Then clear `WheelState_skip_packet` and call `Event_Signal(WheelEvent_Signal)`, which is safe from any task and from interrupts. The wheel task handles one step per wake, so pace steps one per request or timer tick. A loop on the UI task was seen starving the wheel task.

Before lifting, wait for `WheelState_position` to advance, `WheelState_reported_position` to match it and `WheelState_notify_pending` to clear. A fixed delay can discard motion before the UI consumes it. Because of the carried remainder, one injected movement is not necessarily one list row.

## Motion that lists ignore

Each touch starts with a dead zone. A lift sets `WheelState_threshold` to 6. Moves below the threshold are summed in `WheelState_motion`. At a sum of 4 in either direction `InputWheel_AccumulateMotion` sets threshold and sum to 0. These first positions never reach the UI. Every later position counts until the next lift. A single move of 6 or more counts at once and leaves the threshold at 6, so the next small moves still go through the dead zone.

A menu list ignores the wheel while it slides to another menu. `ListView_HandleWheel` returns early while `UI_IsListSliding` is 1. `UI_AnimateSharedInstance` sets `LayoutManager_list_sliding` at the start of the slide and `UI_FinishTransition` clears it.

The list's acceleration depends on `WheelSpeed_GetMean`, the mean time between the last 16 counted moves. After a pause of 1 s it answers 0, and a list then moves one row per event at most.

## Wheel motion in games

`GameInput_ReadWheel` and the UI share one motion counter. `InputWheel_ConsumeMotion` returns `WheelState_position` minus `WheelState_reported_position` and then sets the second to the first, so each reader takes the motion since the last take by anyone. On a step, touch-down or lift while `WheelState_notify_pending` is 0, `InputWheel_NotifyMotion` posts an `EventMessage_Wheel` message. The event manager and window manager tasks forward it to the UI task, which builds an `InputEvent_Wheel` event. Its observers include `PowerController_ObserveInput` and, while one exists, `TextViewTimer_ObserveInput`; both decode it with `WheelEvent_DecodeMotion` (through `InputWheel_ConsumeMotionAndExtra`) and so take the motion. Nothing on this path checks for a running game, and the game reads on its own task, so on this path a step reaches the game only when it reads before the UI decodes. The UI decodes nothing, and the game keeps the motion, when a queue on the way is full or the window manager has no root owner. With `PowerController_claims_wheel_events` or `PowerController_skips_wheel_decode` set, `PowerController_ObserveInput` does not decode, though other readers still may. Until a take clears `WheelState_notify_pending` no new message is posted and steps pile up for the next reader. `EventManager_ForwardMessage` also discards wheel motion when its event pool is empty. The UI-side readers all go through `InputWheel_ConsumeMotionAndExtra` (site `InputWheel_ConsumeMotionAndExtra_entry`); the game calls `InputWheel_ConsumeMotion` directly (site `GameInput_ReadWheel_entry`).

Input is not bound to a screen. The UI can change between a screen capture and the delivery of wheel input; on Now Playing the same motion changes the volume.
