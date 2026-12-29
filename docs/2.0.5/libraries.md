# Libraries

Read from the code. The emulator confirmed the missing journal rollback.

## SQLite 3.5.9

`sqlite.toml` names the common functions. `Sqlite_apis` holds 137 functions in the order of SQLite's `sqlite3_api_routines`.

| Part | State |
|---|---|
| Present | views, triggers, virtual tables, ATTACH, VACUUM, ANALYZE, ALTER TABLE, blob I/O, UTF-16, shared cache, trace |
| Absent | mutexes, column metadata, FTS, RTREE |

- **Names:** `Sqlite_PrepareV2` is `sqlite3_prepare_v2`. The other functions follow the same rule.
- **Tasks:** the library has no locks. Run it only where no Genius query can run at the same time.
- **Memory:** an open file takes about 1 MB, a database with its journal about 2 MB. `Sqlite_SoftHeapLimit` is shared by all connections: 512 KB, and 1.5 MB while a Genius playlist builder is active.
- **Paths:** UTF-8, relative to the data volume, at most 247 bytes. A path of 248 to 257 bytes returns 14. A longer path stops the firmware.
- **Size:** a database stays below 2 GB. File locks do nothing.
- **Journal:** `SqliteVfs_Access` reports every `-journal` file as absent. A transaction cut off by a crash is not rolled back. The next open shows its unfinished changes, `PRAGMA integrity_check` can answer `ok`, and the journal file stays on the disk.
- **Disk mode:** `System_PrepareDiskMode` closes only Extras.itdb. `FileVolume_Flush` then waits for all other files without a timeout, so close your own database first. Calls on a database that is still open return I/O errors.
- **One connection per file:** a second open of a file fails with 14 when either one can write.

`SqliteDatabase_*` is Apple's object around a connection. `GeniusDatabase_Get` returns the one for Extras.itdb. `PrimaryDatabase_Get` returns one for `iPod_Control/iTunes/primary.db`, which nothing opens.

## zlib 1.2.3

The decoder reads zlib, gzip and raw deflate data. `Zlib_Crc32` and `Zlib_Adler32` are present. There is no compressor. Call `Zlib_InflateEnd` after an error too.

## Plist files

1. `PlistDocument_Load` reads the file. `PlistDocument_status` 0 means the cursor at `PlistDocument_cursor` is on the top dict.
2. `PlistCursor_FindKey` returns the index of a key.
3. `PlistCursor_GetInteger`, `PlistCursor_GetString` and `PlistCursor_GetArray` read the value at an index. Keep the index below `PlistCursor_GetCount`.
4. `PlistDocument_Destroy` frees the tree.

To write, call `PlistWriter_Construct` with a buffer, `PlistWriter_Begin`, `PlistWriter_OpenBareDict`, the values, `PlistWriter_CloseDict` and `PlistWriter_End`. `PlistWriter_missing` above 0 means the buffer was too small. One element, tags included, has at most 511 bytes. A longer one is cut without an error.

## Digests and base64

`Md5_*` and `Sha1_*` run in software. `Sha1Hw_Process` uses the SHA-1 block of the SoC. `Sha1HwStream_*` hashes data in pieces with it. The block has one lock, and each call saves and restores the running state, so several tasks can hash at the same time (read from the code). The functions at 0x0805a7fc, 0x0805a850 and 0x0805a680 compute SHA-0. `Base64_Encode` takes at most 383 bytes per call; a larger input can overwrite other heap blocks. It breaks lines after 64 characters. `Base64_DecodeInPlace` skips the line breaks.

## C library

`runtime.toml` names division, sorting, searching, formatting, memory and double functions. They use no locks and no heap.

- **Callers:** a comment says "ARM callers only" where a function returns with `mov pc, lr`. A Thumb caller resumes in ARM state there and crashes. Call it through a small ARM function.
- **Division:** a zero divisor in an integer division stops the firmware. Test the divisor first. `Double_Divide` returns infinity or NaN.
- **Sorting:** the order of equal elements can change in all four sort functions.
- **Accents:** `Unicode_ComposePair` joins a letter and a combining mark.
- **Formatting:** [formatting.md](formatting.md) compares the two formatters.
