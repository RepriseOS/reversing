# Storage

## Files

| Function | Use |
|---|---|
| `File_OpenLegacyPath` | open a path; returns 0 and a handle |
| `File_ReadLegacyHandle` | read into a buffer, reports bytes read |
| `File_WriteLegacyHandle` | write from a buffer, reports bytes written |
| `File_CloseLegacyHandle` | close |
| `File_DeleteLegacyPath` | delete a file or an empty directory |
| `Directory_CreateWithParents` | create a directory and missing parents; returns 0, also when it exists |
| `File_RenameNativePaths` | rename between two `NativePath` objects on a volume |

The legacy path calls have no rename. `File_RenameNativePaths` takes a source and a destination `NativePath` and a volume; the destination holds a name inside the source's parent. `File_OpenLegacyPath` accepts `Dir\name`, `\Dir\name` and `/Dir/name` on the data volume. A missing file returns `FileError_NotFound`; other open errors do not mean the file is absent.

`Directory_CreateWithParents` takes `Dir/sub` or `/Dir/sub` (`/` only) and volume 0 for the data volume. It locks the volume and creates each prefix in turn. Apple calls it before writing `iPod_Control/Device/radio`.

A positive-length read starting at EOF returns `FileError_EndOfFile` with zero bytes. A read spanning EOF can succeed with a short count. Either one means truncation when the expected length is known. On any other read error, leave the pending report unchanged and retry.

### Opening for writing

`File_OpenLegacyPath` with `FileOpenMode_Write` or 3 creates a missing file and its missing folders. An existing file keeps its content. On success of the call, check `FileHandle_IsOpen` too: the call also returns 0 and a handle for a file that it could not find or create, and reads and writes on that handle return `FileError_NotFound`.

While a file is open for writing, every other open of the same path fails with `FileStatus_OpenForWrite`.

### Growing a file

`File_SeekLegacyHandle64` accepts positions from 0 to the file size. A seek past the end returns `FileStatus_EndOfFile` and leaves the position. To make a file longer, seek to its end and write.

The new part holds only the bytes that were written. The firmware writes no zeros when it grows a file.

### Number of open files

The FAT driver has `Fat_DescriptorCount` descriptors for the files of all volumes. When they are used up, an open fails with `FileStatus_TooManyOpenFiles`. The HFS+ driver allocates an object for each open file. `FileStatus_NoSlot` belongs to the file service of the eApps, which has its own handles.

### Files that stay open

A file can stay open across both kinds of sleep. The sleep code unmounts no volume, and memory keeps its content. `FileVolume_DrainAndFlush` is the only function that invalidates open files.

`FileVolume_Flush` calls it. It marks every open file of the volume as lost, then waits without a timeout until all of them are closed. After the mark, a seek returns `FileStatus_VolumeUnavailable`. A file that nobody closes blocks these callers for good:

- `System_ReleaseVolumesForDiskMode`, on the way to disk mode.
- `System_CheckVolumeOrRestart`, when it restarts the iPod.
- `FileVolume_Unmount`.

Close the file before `System_PrepareDiskMode_ReleaseVolumes_call` and before a restart that calls `FileVolume_Flush`.

`FileVolume_DrainAndFlush_entry` is one place for all of these callers. It runs before the volume is marked as draining, so another task can still open a file there. Block opens of the file before you close it, and keep them blocked until the function returns. The function runs for every volume, so compare `r0` with `FileVolumeTable_Lookup` of `FileVolume_Disk`.

The file system is unmounted when the function returns. Opening a file does not mount it. `FileVolume_MountFileSystem` does.

A shutdown or a reset loses the memory. The next start is a cold start. `AlarmTask_Run` shuts the iPod down when the sleep timeout ends while byte 0x089d359f is set. TODO: find what sets that byte.

## Write completion

`File_CloseLegacyHandle` returns zero and hides the underlying close result. `File_WriteLegacyHandle` with flags bit 0 calls a native flush but discards its result, so the byte count does not prove the data reached storage. Reading the file back in the same boot goes through the running filesystem and caches and says nothing about surviving power loss.

The FAT path can suppress a directory-entry update failure and leave metadata dirty. The ATA command dispatcher can report a successful flush after the physical driver returned an error. Durability needs both the native metadata update and the device flush checked.

These paths take filesystem and device locks, so panic-time writes are unsafe when the interrupted task may hold them. Write reports after a controlled restart, and keep the pending recovery record until a later boot confirms the report and settings.

## The drive's write cache

A drive can report a write as done while the data is in its own cache. `FileVolume_Flush` writes the file system's sectors and sends no flush command, on FAT and on HFS+.

`DiskDevice_FlushCache(DiskDevice_Get(FileVolume_Disk))` sends the flush. It holds `DiskDevice_lock` until the drive has answered. Every read, write and power change takes the same lock, so it is safe while music streams. A read of another task waits until the flush is done.

- The call hides an error of the drive. `DiskMedia_ExecuteCommand` drops the answer of `Disk_FlushCache`.
- It leaves a disk without power as it is. `ATA_Standby` was sent before the power went off.
- `TaskMessage_PostKind5` runs the same flush on the disk task and waits for it. The disk then powers down when no client holds it.

`Disk_FlushCache`, `ATA_FlushCache` and `ATA_SendCommand` take no lock. Two tasks that write the drive's registers at once break both commands. With `reopen` nonzero `ATA_FlushCache` sends nothing to an open drive and returns 0xe.

### Playback before a restart

`System_PrepareDiskMode` stops playback with `MediaPlayer_stop_method` (`MediaPlayer_Stop`) before `System_SaveAll`. The player is the only argument.

`MediaPlayer_Stop` waits for the audio worker in `AudioWorker_WaitUntilIdle`, without a timeout. It must run on a task other than the audio worker. It clears the playback list.

The position is stored for an item that `MediaItem_RemembersPosition` accepts, such as an audiobook. `MediaTrack_RecordStop` puts it in the track's record and marks the play counts dirty. `System_SaveAll` then writes it with `PlayCounts_Write`. The position in any other song is not stored. `System_SaveAll` needs a disk hold, and its stock callers use client 3 (`TaskMessage_PostBegin`).

The order for a restart is `MediaPlayer_Stop`, `System_SaveAll`, `FileVolume_Flush`, `DiskDevice_FlushCache`. This order was read in the code and is unverified on an iPod.

## When files can be read

| Site | Disk reads |
|---|---|
| `ResourceBank_InitOverrides_call` (in `UI_InitResourceProviders`) | fail: the data volume is not readable yet |
| `Preferences_LoadFile_call` (in `Preferences_LoadAndMigrate`) | work: first point where file reads succeed |

Both results were seen. TODO: confirm on hardware with a spinning disk.
