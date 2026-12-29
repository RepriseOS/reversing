# Memory

The CPU is an ARM926EJ-S (ARMv5TEJ): no `MOVW`/`MOVT`, no `LDREX`/`STREX`, no execute-never bit, separate I and D caches with a write buffer. Code that patches instructions must clean the D-cache by address, drain the write buffer and invalidate the I-cache.

DRAM is 64 MiB from `DRAM_BASE` to `DRAM_END`. IRAM starts at `IRAM_BASE`.

## MMU section map

During startup OSOS builds a 16 KiB first-level table at `MMU_TRANSLATION_TABLE`, maps 1 MiB sections and enables the MMU and caches.

| Virtual | Physical | Attributes |
|---|---|---|
| first 1 MiB | `IRAM_BASE` | uncached; exception vectors run from IRAM |
| `IRAM_BASE`, 1 MiB | same | uncached |
| DRAM (base and size from SysInfo) | same | cached, buffered |
| DRAM `\| DRAM_UNCACHED_ALIAS` | DRAM | uncached |
| `MMIO_BASE`, 128 MiB | same | uncached |

Every other first-level entry is 0, a translation fault, so a load from `MMU_UNMAPPED_ADDRESS` should raise a data abort (the entry was seen after boot; the abort was not triggered). Every section has access permission 3 (read/write in all modes), so Apple code in cached DRAM can be patched in place. DRAM base and size come from SysInfo (see [startup.md](startup.md)).

## OSOS image in DRAM

| Region | Start | End |
|---|---|---|
| code and read-only data | `OSOS_RUNTIME_BASE` | data start |
| initialised data | after code | BSS start |
| BSS | after data | `OSOS_NATIVE_HEAP_BASE` |
| heap | `OSOS_NATIVE_HEAP_BASE` | end of DRAM |

A file offset in the DRAM part of the OSOS image maps to `offset - OSOS_RUNTIME_FILE_OFFSET + OSOS_RUNTIME_BASE`.

## Heap

`Memory_InitPlatformHeapBounds` gets the heap from `Platform_GetHeapRegion` and hands it to the memory pool. `Platform_GetHeapRegion` takes the base from the literal at site `HeapRegionBase_literal` and computes the size as SysInfo RAM base plus RAM size minus that base. A second literal, site `RuntimeHeapBase_literal`, holds the same base, `OSOS_NATIVE_HEAP_BASE`. Rewriting both moves the start of the heap; the end always follows SysInfo.

`Heap_AllocateZeroed` and `Heap_Free` allocate from and free to this heap.

`MainHeap` has one lock. `Heap_Allocate`, `Heap_AllocateZeroed` and `Heap_AllocateWithTag` allocate through `Heap_AllocateBlock`. `Runtime_Malloc` and `Runtime_OperatorNew` reach it too. `Heap_Free` and `Heap_FreeWithTag` free through `Heap_FreeBlock`. `Runtime_Free` and `Runtime_OperatorDelete` reach it too. Both take `Heap_Lock` before the free-list work and call `Heap_Unlock` after it. The lock is a `Lock` at `MainHeap_lock`, a recursive kernel resource. A task that finds it held waits. Whether the resource raises the holder's priority is unverified. No heap or `Lock` code masks interrupts.

Every public allocator and free first sets up `MainHeap` on its first use, outside the lock. `Heap_Lock` creates the lock on its first call from a task that has a context (`Process_GetCurrentContext`) and then sets `MainHeap_lock_ready`. Calls before that run unlocked.

A heap is one or more regions filled with blocks (`HeapBlock`). `MainHeap_free_list` heads the free blocks in ascending size. `Heap_AllocateBlock` adds 8 bytes to a request and rounds it up to a multiple of 8, at least 16. `Heap_TakeFreeBlock` walks the list from the head to the first block that is large enough and cuts the request from its high end. `Heap_InsertFreeBlock` merges a freed block or a cut-off rest with its free neighbours and walks the list again to its place. A block goes ahead of blocks of the same size. When an allocation grows in place, `Heap_AllocateBlock` takes the free block that follows it.

After `Heap_Construct` sets up the empty list, only these three functions change it. All of this runs between `Heap_Lock` and `Heap_Unlock`. The game heap (`GameRuntime_game_heap`) and a few other heaps use the same functions.

Any task may allocate and free. The USB device task (`USBDeviceTask_Run`) allocates. The music loading task (`MusicLoadingTask_Run`) allocates in `Library_LoadDatabases`. The media player task (`AudioWorkerTask_Run`) frees. Allocation and freeing belong in tasks. An interrupt handler cannot wait for the lock, and the task it interrupted may hold it.

## Interrupts and interworking

The IRQ vector enters `IRQ_Entry` in IRAM. It switches to SVC mode, pushes an `IRQFrame_bytes` frame on the interrupted task's stack (`IRQFrame_spsr`, r0 to r12, `IRQFrame_lr`, `IRQFrame_pc`), counts nesting in `IRQ_Nesting` and, on the first level, moves to `IRQ_STACK_TOP`. It then calls `IRQ_Dispatch(frame)`, which returns the stack to resume. Tasks run in SVC mode, so the frame's LR is the task's own. Site `IRQ_Dispatch_entry` hooks every interrupt with interrupts off.

IRAM runs from `IRAM_BASE` to `IRAM_END`. OSOS's IRAM sections end well below that, and the boot descriptor lives near the top.

Some Apple routines return with `mov pc, lr`, which stays in ARM state: `IRQ_RestoreState` and anything that tail-calls it, such as `Event_Signal`. A Thumb caller comes back in ARM state and crashes, so call them from an ARM function, not as a tail call. `IRQ_DisableSave` masks interrupts and returns the previous CPSR for `IRQ_RestoreState`. `Clock_GetMicroseconds` reads the free-running microsecond counter in one load and is safe in interrupts.

## Memory window

One user at a time can hold the 1 MiB at `MemoryWindow`. The UI holds it for sliding windows while the menus show. A game holds it while it runs. Most slideshow transitions and the photo zoom take it for their duration.

1. On the UI task, read `LayoutManager_memory_window_token`. -1 means that the UI does not hold the window.
2. Call `UI_SetSlideMemoryWindow(UI_GetLayoutManager(), 0)`.
3. Call `MemoryWindowOwner_Take(MemoryWindowOwner_Get(), &token)`. It returns the physical address, which is mapped cached. 0 means that someone else holds the window.
4. Return it with `MemoryWindowOwner_GiveBack` and the same token.
5. Call `UI_SetSlideMemoryWindow` with 1 when the UI held the window in step 1, also after a failed take.

Without the window, slides take their bitmaps from the heap. These steps ran in the emulator with the menus showing. TODO: test this while screens slide.
