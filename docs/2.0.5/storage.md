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

## Write completion

`File_CloseLegacyHandle` returns zero and hides the underlying close result. `File_WriteLegacyHandle` with flags bit 0 calls a native flush but discards its result, so the byte count does not prove the data reached storage. Reading the file back in the same boot goes through the running filesystem and caches and says nothing about surviving power loss.

The FAT path can suppress a directory-entry update failure and leave metadata dirty. The ATA command dispatcher can report a successful flush after the physical driver returned an error. Durability needs both the native metadata update and the device flush checked.

These paths take filesystem and device locks, so panic-time writes are unsafe when the interrupted task may hold them. Write reports after a controlled restart, and keep the pending recovery record until a later boot confirms the report and settings.

## When files can be read

| Site | Disk reads |
|---|---|
| `ResourceBank_InitOverrides_call` (in `UI_InitResourceProviders`) | fail: the data volume is not readable yet |
| `Preferences_LoadFile_call` (in `Preferences_LoadAndMigrate`) | work: first point where file reads succeed |

Both results were seen. TODO: confirm on hardware with a spinning disk.
