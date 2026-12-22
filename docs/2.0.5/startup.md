# OSOS startup

## Relocation

The OSOS file starts with a 0x800-byte IMG1 header. `Startup_CopyImageToRuntimeRegions` copies the IRAM part of the body to `IRAM_BASE` and the DRAM code and data to `OSOS_RUNTIME_BASE`, clears the IRAM BSS and branches to the relocated IRAM entry. Some functions appear twice in Ghidra under one name, an IRAM veneer and the DRAM implementation. The symbols file names the DRAM one.

Startup also builds the MMU section map (see [memory.md](memory.md)).

## SysInfo

The NOR loader passes a boot-info record. `Platform_ImportBootSysInfo` checks its `SysI` magic and copies the 0x120-byte SysInfo into OSOS data, and `Platform_GetImportedSysInfo` returns that copy. SysInfo carries the region flags and the DRAM base and size, among others. `Platform_HasRegionalVolumeLimit` returns bit 0 of the region flags.

## Tasks

`System_CreateAndStartConfiguredTasks` creates all 21 tasks in its descriptor table, then starts them. The graphics manager is one of them, so UI code can run before startup returns.

One task runs `UITask_Main`, which registers the built-in view factories and calls `UI_InitResourceProviders` before building the UI. A hook in `UI_InitResourceProviders` therefore runs on the UI task, after all configured tasks have started.

`Thread_Create` gives each task a `ThreadRecord_bytes` record with its name and `ThreadRecord_stack_base`. `Thread_GetCurrentRecord` returns the calling task's record. The UI task's stack is `UITask_stack_bytes` long and grows down from `ThreadRecord_stack_base + UITask_stack_bytes`.
