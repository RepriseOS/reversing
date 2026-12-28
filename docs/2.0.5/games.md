# Games

The eApp host: how a game image imports firmware services, and what each service does. Names refer to the files in `symbols/osos-2.0.5/games/`.

## Import resolution

`GameLoader_ResolveImportsAndEntryPoints` walks the image's import list (`GameImageHeader_imports`). Each `GameImport` record names a module, carries its interface id and holds `function_count` stubs (`ldr pc, [pc, #imm]`) followed by as many literal words. The loader finds the module with `GameAPI_FindModuleByName` in `GameAPI_ModuleRegistry`, requires `function_count` to equal `GameAPIInterface_function_count`, and writes the module's function pointers into the literals. A record named `GameImport_EndOfListName` ends the list. Each record ends with `GameImport_Tail`.

A `GameAPIModule` record is the 32-byte name, counts, `next`, the function pointers, one `GameAPIInterface` (16-byte id and count) and `GameAPIModule_Tail`. The ids are `GameAPI_<Module>_Id0..3`, the counts `GameAPI_<Module>_Count`.

| Module | Count | Functions |
|---|---|---|
| miscTBD | 13 | `GameSystem_*` |
| DebugUtil | 5 | `GameDebug_*` |
| MemoryAlloc | 3 | `GameMemory_*` |
| InputEvents | 2 | `GameInput_*` |
| Settings | 1 | `GameSettings_GetValue` |
| AsyncFileIO | 17 | `GameFile_*`, `GameDirectory_*`, `GameSaveFile_*` |
| SoundEffect | 42 | `GameSound_*` |
| OpenGLES | 170 | `gl*` (139), `egl*` (29), two `gl*APPLE` |
| Audio | 54 | `GameAudio_*` |
| Metadata | 169 | `GameMetadata_*` |
| Users | 10 | `GameUser_*` |

The trailing comment on each function entry in the `games/` files gives its module and index.

The Games list reads each package's `Manifest.plist` (`GameCatalog_ReadManifestMetadata`). `LocalizedNames` is a dict keyed by locale strings from `GameSettings_LanguageTable` (such as `en_US`). The value for the current language replaces `Name` in the Games list and in `GameSystem_GetGameName` with `localized` set.

## Launch

`GameRuntime_RequestLaunch` stores the identifier and the storage, and the runtime task does the rest. That task is `eAppMotor`, started by `GameRuntime_Construct` with priority 0x10 and a stack of 0x4800 bytes. It also runs the game's own entries.

1. `GameRuntime_LoadManifestAndLaunch` reads `Manifest.plist` without its signature. It sets up the game heap from `GameManifest_heap_kb`, the file service and the audio bridge.
2. `GameRuntime_LoadExecutableAndResolveImports` calls `GameLoader_ReadVerifyAndDecryptExecutable`. This reads the manifest again with its signature, then the image. The image may be 0x100000 bytes long.
3. `GameLoader_ResolveImportsAndEntryPoints` fills the imports and `GameRuntime_entry_count` onwards.
4. The data cache is cleaned and the instruction cache invalidated.

The games service reads the same manifest when it scans for games, through `GameCatalog_ReadManifestMetadata`.

## Host objects

Most entries are shims. miscTBD and the file services go through the game runtime (`GameRuntime_file_service` is the AsyncFileIO worker, `GameRuntime_game_heap` the game heap). Audio goes through a media-player bridge that posts games-service events; the UI task applies them, and the bridge predicts the result until then. SoundEffect objects live in a table indexed by the handle `GameSound_Create` returns. Metadata keeps its objects in handle tables. Users is the games service's player vector.

## Settings

`GameSettings_GetValue` looks the name up in `GameSettings_Table` (`GameSetting` records):

| Name | Answer |
|---|---|
| `TimeFormat` | "12" or "24", from its preference through `GameSettings_TimeFormatTable` |
| `Language` | the current language's index from `Preference_LanguageFirst`, as a 4-byte int |
| `HoldSwitch` | one byte from `HoldSwitch_ReadSetting` |

Errors are `GameSettingsStatus_*`.

## Files

A game drives AsyncFileIO with a `GameFileRequest` whose `type` is one of `GameFileRequest_*`. The Queue function for that type answers 1 when queued. Paths are relative to the game's directory of the given kind (`GameDirectory_Package`, `UserData`, `Stats`, `SharedData`; see `GameFiles_BuildPath`). Opening for writing, deleting and renaming need a kind other than Package or 4.

The worker task (`eAppAsyncIO`) performs the operation and stores `result`, `transferred`, `size` and `handle`. It writes the size (file size, or entry count of a listing) to `GameFileCompletion_size` of the record at `completion` when set, and links the request into the list the next frame input carries in `GameFrameInput_completed_requests` (`GameRuntime_AppendCompletedRequest`). The request's own `next` is not cleared, so the game zeroes it before queueing. At teardown `GameFileService_Drain` queues a `GameFileRequest_Complete` barrier, waits for it and drops every handle.

`ReadFile` and `WriteFile` open, transfer and close in one request. The transfer starts at offset 0 and moves at most `length` bytes; `transferred` is the count moved and `size` the file size. The handle is closed even when the open failed. `WriteFile` opens read-write and creates missing parent folders. It overwrites from offset 0 without truncating: 10 bytes over a 100-byte file was seen leaving 100 bytes.

A failed `Open` still returns a handle and keeps its `FileHandle` registered on the path until the game queues `Close`. A leaked read handle makes a later write open of the same path fail in `FileHandle_OpenNative` with a sharing conflict that leaves `FileHandle_status` unwritten, so the request can report success with a garbage size and a dead handle. Close every handle an `Open` returns, success or not.

Seek takes `offset` and `whence` 0, 1 or 2. A target outside the file gives `FileStatus_EndOfFile`. Directory lists stop at 500 entries with result 0x14.

### Serving a file from inside another file

`FileHandle_Read` stops at `FileHandle_size` and reads from `FileHandle_position`. A hook can open the outer file read-only, seek to the part and set the size to the end of the part. These sites cover the files a game or the player opens:

| Files | Sites |
|---|---|
| game files | `SITE_GameFileService_PerformOpen_Open_call`, `SITE_GameFileService_PerformOpen_StoreSize_call`, `SITE_GameFileService_PerformSeek_Seek_call` |
| folder listings | `SITE_GameFileService_PerformList_BuildList_call` |
| music | `SITE_MediaFile_Open_Open_call`, `SITE_MediaFile_Seek_Seek_call`, `SITE_MediaFile_GetSize_GetSize_call`, `SITE_MediaFile_GetPosition_GetPosition_call` |
| music added by path | `SITE_TrackData_CreateFileRecord_GetStat_call` |
| icons in the Games list | `SITE_GameArtworkProvider_GetImageLocation_entry` |

`FileHandle_buffer` is used while the handle is constructed. The file handle functions do not read it later. The game file service and `MediaFile` do not read it either.

A track added by path keeps at most `MediaRecordPath_MaxChars` (35) characters of the path. A longer path is cut. Keep the path of such a track at 34 characters or less.

`GameSaveFile_*` is a write-behind store of four files (`GameSave_MaxSlots`, `GameSave_MaxBytes` in total). `Open` binds a slot to a path without reading the disk, `Write` replaces the contents in memory and `Read` copies from memory. The files are written at `System_SaveAll` and in `GameRuntime_LoadManifestAndLaunch` before the next game's init entry, not when a game ends.

`GameDebug_*` opens up to ten plain files by path and reads or writes them synchronously.

## Sound effects

A `GameSound` is a PCM buffer with these fields:

| Field | Meaning |
|---|---|
| `data`, `byte_count` | the samples |
| `sample_rate` | `GameSound_SampleRateMin`..`GameSound_SampleRateMax` |
| `channels` | 1 or 2 |
| `bits_per_sample` | 8 (signed) or 16 |
| `volume` | 0..`GameSound_VolumeMax` |
| `pan` | -`GameSound_PanMax`..`GameSound_PanMax` |
| `speed` | `GameSound_SpeedMin`..`GameSound_SpeedMax`, per mille |
| `play_count` | 0 loops until stopped |
| `next`, `tail_ms` | optional sound played after `tail_ms` of silence |

`GameSound_Create` returns the index in a table of ten slots that doubles when full, and -1 only when allocation fails. Setters store the raw value and answer 1. `SetData` refuses a null pointer and keeps only the pointer, so the game owns the samples for the sound's lifetime. `SetNext` needs two valid handles and cannot clear a chain. The format is checked when a voice is set up (`AudioMixer_SetVoiceFormat`); a rejected format can leave the voice's rate or bits changed and keeps its mix function.

`Play` takes one of `AudioMixer_VoiceCount` voices, stealing the oldest when none is free, and answers 1 for any valid handle. `lead_in_ms` plus `duck_ms` are silence before the sound, while the music drops to `duck_level`. Voice setup holds the audio clock only when `flags` is 0. `GameSoundFlags_QueueTone` makes `Play` queue a tone. Nothing reads `flag_c` in `Play`, voice setup or rendering.

`AudioVoice_Render` mixes a voice into the output buffer through `AudioVoice_mix_method`, one of eight functions in `AudioVoice_MixMethods`: 8 or 16 bits, mono or stereo, with or without resampling. A sound resamples when its rate times its speed differs from the output rate. The resampling functions interpolate linearly. A replacement for one of them can go in its `AudioVoice_Mix*Resampled_slot`. It has to work with `out` and `mix_in` pointing to the same buffer. It has to write the frames done to `*frames` and advance `AudioVoice_source_frame` and `AudioVoice_fraction`. `AudioVoice_Render` advances `AudioVoice_samples` itself from `*frames` and `AudioVoice_step`.

The resampling functions compute each output frame like this, with arithmetic shifts:

- `pos` starts at `AudioVoice_fraction` and grows by `AudioVoice_step` per output frame.
- `s0` is source frame `pos >> 16`, and `s1` is the frame after it. An 8-bit sample is shifted left by 8 first.
- `w` is `(pos & 0xffff) >> 1`, and `s` is `s0 + (((s1 - s0) * w) >> 15)`.
- The output is `mix_in + ((s * gain) >> 15)`, limited to 16 bits. Without scaling it is `mix_in + s`.
- When `source_frame + 1 >= source_frame_count` after the frame and `AudioVoice_plays_left` is not 1, the function sets `AudioVoice_source_ended` and stops. Otherwise it has to finish all of `*frames`. While plays are left, `AudioVoice_Render` starts the next one after any shorter result.

`*frames` can be 0 on a repeated call. It can be far larger than the buffer for a resampled sound with fewer than 10 source frames left on its last play.

`state` is `GameSoundState_*`. `Play`, `Pause`, `Resume` and `Stop` write it along the `next` ring, so `SetState(Playing)` before `Play` changes nothing. A voice renders only while its sound is Playing. A sound that ends by itself clears `attached` and `voice` but leaves `state` at Playing, so test completion with `IsPlaying` (attached and Playing), not `GetState`. `GetVoicePosition` is the voice's frame cursor in the current pass. Nothing is required per frame. `Destroy` detaches the voices and deletes only the object. At game end the teardown resets every voice and destroys remaining sounds before the game heap goes.

## Graphics

The OpenGLES module is Apple's software OpenGL ES-CM 1.1 with an EGL 1.1 front end; nothing drives hardware. `glGetString` answers "Software", "OpenGL ES-CM 1.1" and the OES fixed-point, single-precision, read-format, query-matrix, point-size-array, point-sprite and paletted-texture extensions plus `GL_APPLE_binary_shader`. The rasteriser is a JIT that writes ARM code into RAM. Its compare instructions carry a nonzero Rd field (for example `0xe350a801`, `cmp r0, #0x10000` with Rd = sl), which the ARM926 ignores and a strict decoder rejects as undefined. The 139 GL entries follow the Khronos header order and the 29 EGL entries the egl.h 1.1 order; the comment in `games/runtime.toml` lists omissions and stubs. `eglGetProcAddress` is not in the table. `EGL_ProcedureTable` holds five extension names, including `glPointSizePointerOES`, which is reachable only that way.

The host owns the context. `GameRuntime_CreateGraphicsContext` runs when the runtime goes active, after the game's init entry. It saves the current context and surfaces, then calls `eglChooseConfig`, `eglCreateWindowSurface` for a 320 × 240 `EGLNativeWindow` (RGB565 from the chosen config), `eglCreateContext`, stores the game heap pointer in the context, and calls `eglMakeCurrent`. `GameRuntime_DestroyGraphicsContext` undoes it before the shutdown entry. A game has a current context in every frame callback and needs only `eglGetCurrentSurface` and `eglSwapBuffers`.

`GameGraphics_ConstructWindowSurface` builds two 320 × 240 display buffers (`GameSurface_pixels` points at the second). `eglSwapBuffers` goes to `GameGraphics_PresentAndSwapSurface`, which submits the back buffer to the display layer, swaps the two descriptors and repoints the pixel pointer: a flip, not a copy. `GameFrameInput_pixels` is refreshed from `GameGraphics_GetCurrentPixelBuffer` before each frame callback and is the buffer the next `eglSwapBuffers` presents. Cover Flow and the Now Playing art use the same GL (`glClear`, `glClearColorx`).

`GameRuntime_ChooseFrameInterval` answers the time to the next frame callback, 33 to 102 ms. The runtime starts a one-shot timer with it before each callback. After the callback, `GameRuntime_DispatchInputMessages` handles input until that timer ends. A callback that takes longer than the interval is followed by the next one at once. No known field of `GameFrameInput` holds the elapsed time. A game can read `Clock_ReadMicroseconds`. `GameRuntime_InvokeFrameCallback` calls `CpuSpeed_Boost` with three times that interval on every frame.

The UI loop keeps running during a game. It skips its display commits while `GamesService_IsGameActive` answers nonzero.

## Music

`GameAudio_*` controls the media player:

| Group | Functions |
|---|---|
| playback list | `InitPlaybackList`, `AppendMediaSelection`, `RemoveEntryAtIndex`, `ClearPlaybackList` |
| transport | `PlayIndex`, `TogglePlayPause`, `Stop`, `NextTrack`, `PreviousTrack`, `Seek`, the scan functions |
| settings | repeat `GameRepeatMode_*`, order `GamePlaybackOrder_*`, EQ, speed, gain, volume 0..`GameAudio_VolumeMax` |

Positions are milliseconds. Setters post a games-service event that the UI task applies (`FUN_080f5d94`). Until the queue drains, the bridge predicts the playback state, entry count and last volume payload: `GetPlaybackState` and `GetEntryCount` answer the prediction, while other queries read the player and lag a queued command. `TogglePlayPause` with `wait` set delays 150 ms after pausing. `GameInput_ForwardButtonEvent` acts on releases only: Menu leaves the game, Next and Previous skip, Play toggles.

`GameAudio_SnapshotPlayerSettings` runs at launch and `GameAudio_RestorePlayerSettings` at game end. Repeat and order are restored, speed returns to 1000 and gain to 0. The EQ is restored only when the game set it through `SetEQMenuIndexTemporary`. Volume is not restored. The playback list is reset when the game changed it, according to the bridge's `GameAudioBridge_playback_changed`. Launch clears it, `InitPlaybackList`, `AppendMediaSelection`, `RemoveEntryAtIndex` and `ClearPlaybackList` set it, and `SetPlaybackChanged` stores its argument, all in queue order. `SetPlaybackChanged(0)` after the last list change leaves the game's list in the player.

## Metadata

The Metadata module reads the music library, photo library and artwork, with a few writes. Every object is a handle, an index into one of nine handle tables (`GameMetadata_GetTrackers`), one per Apple class.

| Prefix | Apple class | Created by |
|---|---|---|
| `Library` | SMusicLibrary | `LibraryCreate` |
| `Filter` | ISL::SMediaFilter | `FilterCreate`, `LibraryGet{Artist,Album,Genre,Composer,TVShow}At` |
| `Playlist` | SPlaylist | `LibraryGetPlaylistAt`, `LibraryGetFilteredPlaylistAt`, `LibraryFindPlaylist`, `PhotoAlbumGetPlaylist` |
| `Track` | STrack | `LibraryGetTrackAt`, `LibraryFindTrack`, `PlaylistGetTrackAt`, `PhotoAlbumGetTrack` |
| `ArtworkLibrary` | SArtworkLibrary | `ArtworkLibraryCreate` |
| `PhotoLibrary` | SPhotoLibrary | `PhotoLibraryCreate` |
| `PhotoAlbum` | SPhotoAlbum | `PhotoLibraryGetAlbumAt` |
| `Image` | SImage | `PhotoLibraryGetImage{At,ById}`, `PhotoAlbumGetImageAt`, `ArtworkLibraryGetTrackImage`, `LibraryGetAlbumImage` |
| `ImageData` | TCountedPointer<SImageData> | `ImageGetThumbAt`, `ImageGetThumbBeforeAbove` |

Creating entries allocate with operator new on the default heap, not the game heap, and answer the handle or -1. An object lives until its `Destroy` entry; at game end the teardown deletes the rest (`GameMetadata_DestroyTrackers`). A stale handle does nothing: the `Get*At`, `Find*` and `FormatIdAt` entries answer -1, the others 0.

A library is a `LibraryBrowser` over the main `MediaBrowser` that the Music menus share, so its selections and order settings change that browser. A new library starts from the browser's current state, including the include and exclude kind masks (`LibrarySetKindMasks`, `GameMediaKind_*` bits) the last menu set: a library opened after Videos lists only videos. Neither `LibraryDestroy` nor the teardown resets selections, order or masks.

A query is a selection followed by counts and indexed reads. `LibrarySelectPlaylist`, `LibrarySelect{Artist,Album,Genre,Composer,TVShow}` (by Filter) and `LibrarySelectSeasonAt` narrow the track list. `LibraryGet*Count` builds a value list for the current selection and answers its length. `LibraryGet*At` answers one value as a Filter (name and index) or, for tracks, a Track. `LibraryReset` returns to the library list with nothing selected. `LibrarySet{Genre,Artist,Album,Composer,Title,Database}Order` and `LibrarySetOrderModeN` pick the track-list sort and survive `LibraryReset`; `games/metadata.toml` lists each one's first sort keys. `LibrarySetDatabaseOrder` keeps the list's own order, which under a playlist selection is playlist order for an unshuffled playlist (seen). The counts walk every track of the selection and allocate, so they are slow on a large library. Playlists are counted without the library list.

`TrackIsValid` and `PlaylistIsValid` check magic words and the database generation, `ImageIsValid` a magic word only, so removing a track from a playlist does not invalidate its Track. Tracks and playlists carry the 64-bit iTunes persistent id (`TrackGetPersistentId`, `PlaylistGetPersistentId`), which `LibraryFindTrack`, `LibraryFindPlaylist` and `ArtworkLibraryGetTrackImage` take. `GameAudio_GetItemHandleAtIndex` answers a Track handle in the same table. `GameAudio_AppendMediaSelection` takes no handle: with `use_record` 0 it takes a UTF-8 path, and the UI task makes a new 'FILE' record for it without a library lookup. The record holds file size, modification date, path and the last argument as duration, with no title, artist, album or persistent id (seen). A path that names no existing file queues nothing.

Strings are copied. A `Copy` entry writes UTF-8 into the caller's buffer with strncpy (no terminator when it fills the buffer) and stores the full UTF-8 length in the size argument; compare it with the buffer size to detect truncation. Track strings come from UTF-16 records of up to 255 units, except `TrackCopyPodcastRssUrl`, which copies raw UTF-8 without that limit. Dates are `DateTime` records in local time. Numeric getters answer the record field: durations and bookmarks in milliseconds, rating 0..100.

Artwork takes two steps. An Image is an artwork database entry; `ImageGetThumbAt` picks a thumb by format id and index and gives an ImageData. `ImageDataLoad` (or the `load` argument) reads the thumb's pixels from its .ithmb file synchronously on the game task into a default-heap buffer the ImageData owns. `ImageDataGetPixels` and `ImageDataGetByteCount` then describe it; before the load they answer garbage. The `GetFormat` entries describe a format id as a `GameImageFormat` (height, width, row bytes, bits per pixel, RGB565 order) from a static table. An id missing from the table, or one that is not RGB565 (0x3fb, 0x3fe, 0x428, 0x42b), calls `Runtime_Abort`. The `ArtworkFormatId_*` constants are the accepted ids.

Writes: `TrackSetRating`, `TrackSetBookmarkMs`, `TrackIncrementPlayCount` and `TrackIncrementSkipCount` change the track record and mark the database for the next sync. `PlaylistRemoveEntryAt` removes a playlist entry. Nothing locks the database against the UI task.

## Users

`GameUser_*` edits the games service's player list. `GameUserList_Transfer` saves it to `iPod_Control/Device/Users` at `System_SaveAll` when dirty. `System_SaveAll` runs when USB disk mode starts or ends, and on a player event of unknown source. No sleep or game-end path calls it directly, and a user added in a game was seen unsaved after sleep, so a reboot can lose it unless disk mode or such an event came first. A user is a name, an id from `GameUserList_next_id` and two `DtTm` dates. The dates carry no information: the firmware only sets them to the default from `ResourceDtTm_CopyDefault` (both on `Add`, the second on `SetName`; loading restores saved ones), and no entry sets them. `Add` has no limit on count or name length; names are read back into a 64-byte buffer. `Remove` takes the user out of the list and touches no game files.

## Open points

- `GameSound_SetFlagC` is named after what it touches; its purpose is unverified.
- Metadata entries named by mechanism (`LibrarySetOrderModeN`, `LibrarySetBrowserFlag*`, `LibraryGetTrackDataByte905` and `906`, `TrackCopyRecordString48`, `TrackGetRecordWordF4`, `TrackGetEntryWord18`, `ImageGetThumbBeforeAbove`) have unverified purposes. `TrackGetEntryId` and `TrackGetEntryWord18` answer 0 for every Track the firmware creates.
