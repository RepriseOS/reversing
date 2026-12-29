# Diagnostics

Names refer to `symbols/osos-2.0.5/diagnostics.toml`, `usb.toml` (`DebugOptions`) and `kernel.toml`. The emulator with stock 2.0.5 confirmed `_show_memory`, `_show_fps`, `_show_voltage`, `_enable_logging`, `Demo Mode`, the usage log and the debug text hook. The rest was read in the code.

## Marker files

`DebugOptions_Load` runs with every library load. It looks for files in `iPod_Control/Device/` and stores one option per file in `DebugOptions`. Create an empty `_enable_options` first. `_locked`, `_volumelocked`, `_powerprints` and `_quick_3bits` work without it. `Demo Mode` and `Demo Mode Silent` also work without it. These two belong in the root of the volume.

| File | Effect |
|---|---|
| `_show_memory` | free heap in KB and block counts in a strip at the bottom edge |
| `_show_fps` | frame rate in the same strip |
| `_show_voltage` | on battery, the bolt in place of the battery symbol. No voltage is shown |
| `Demo Mode` | on a charger, the video titled "Demo" plays full screen after a pause. Without such a video the screen turns black |
| `_heap_beep` | three tones when an allocation fails |
| `_go_fast` | CPU stays at the top speed |
| `_disable_sleep` | no sleep timer after the backlight goes off |
| `_quick_3bits` | on battery with music playing, the idle clock comes 200 ms after the backlight goes off |
| `_battery_always_low` | battery gauge always reads low |
| `_enable_logging` | usage log in `/Logs` |
| `_enable_pcm_out_` | creates `MeCCA_PCM_Output.wav` with a header and no audio |
| `_mockup_mode` | loads `MockupMode/MockupMode.xml` |

## Usage log

`EventLog_Post(EventLog_Get(), event, argument)` adds a record while `_enable_logging` exists. Call it from the UI task: the list has no lock. `EventLog_FlushBinary` appends the 12-byte records to `/Logs/Data File`. Entering disk mode writes `/Logs/Event Log.txt` and a numbered file with totals. Apple's code posts library, cache and heap sizes, disk mode and some sleep events. The other totals stay 0.

## Debug text

Apple's debug printf ends in `svc 0x123456` with the operation in r0 and its argument in r1. `Semihost_Dispatch` drops it. Redirect `SvcVector_Dispatch_call` to capture the text. The hook runs with IRQs off on the caller's stack, so it must not block or call the kernel. It also gets `CPU_exception_handler` when the firmware crashes. The emulator answers these calls itself and never reaches the hook. Start it with `-machine semihosting=off` to test one.

## Kernel console

`RTXCbug_Run` waits for `Semaphore_RTXCbug`. Its menus list tasks, semaphores, resources, timers and stack use. It blocks all other tasks while it runs. Do not signal the semaphore unless an svc hook supplies input: the console loops without it.

## Task statistics

Read `Kernel_tasks` up to `Kernel_task_count`. `KernelTask_run_ticks` counts CPU time, and `CpuSpeed_RunGovernor` clears it on every pass. Count untouched `Kernel_StackPaintWord` pairs from `KernelTask_stack` for unused stack. `Kernel_GetTaskName` gives the name.

## Mockup mode

The XML holds `<Mockups width height folder rotate>`, then `<Screen name rootview>` with `<Frame index img trans select selecthold startindex>`. `trans` is `none`, `fade` or `slide`. `select` names the next screen. Images are raw 24-bit RGB in `MockupMode/<folder>/`. No menu that opens the screen was found. `MockupMode_CreateScreen` creates it.

## Debug menu

`MenuItem_SetVisible(ExtrasMenu_Debug_Item, 1)` shows a Debug row in Extras. Call it after `DebugMenu_CreateProvider` has run, because that hides the row.

| Row | Effect |
|---|---|
| Unit Tests | the iPod restarts: the controller class is missing |
| Memory Use, Disk Browser, Monitor | none |
| Demo Mode | opens `DemoMode_Screen` |

The row, the menu and the restart were seen in the emulator.
