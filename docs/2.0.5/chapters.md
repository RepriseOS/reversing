# Chapters

"Seen" results come from a hand-built library in the emulator: audiobooks, songs, an M4B with chapters of its own and a movie.

## Where chapters come from

The iTunesDB is the only source found. Each track can have one MHOD 17 record with all its chapters. `ITunesDB_ImportTrackDataset` reads it when the library loads and keeps it in memory with the track.

Chapters inside a media file are ignored. Seen: an M4B with a chapter text track and a chapter list has no chapters until the iTunesDB has them too. The MP4 reader marks a text track, the kind that holds chapters, and no code uses the mark. The MP3 tag reader looks for lyrics only.

| Part | In MHOD 17 |
|---|---|
| Start | id of the `ChapterAtom_Chapter` atom, in milliseconds. A chapter at the start of the track has 1 |
| Title | its `ChapterAtom_Name` child: big-endian character count, then big-endian UTF-16 |
| Flags | `ChapterAtom_Header`: big-endian version, then `ChapterDataFlags_*`. Without `ChapterDataFlags_Names` the track has no chapters |
| Pictures | not here. They are thumbs of the track in the ArtworkDB with the chapter start in `ArtworkThumb_time`. `ChapterDataFlags_Pictures` turns them on. Seen with a hand-built ArtworkDB only |

| Limit | Value |
|---|---|
| Size of the record | 256 KiB. A larger one ends the import with an error |
| Number of chapters | none found. 1000 chapters work (seen) |
| Title | `ChapterTitle_MaxLength` characters show in full |
| Title that overruns the stack | more than `ChapterTitle_MaxSafeLength` characters. From 264 characters the iPod restarts (seen) |
| Pictures in Now Playing | 128 x 128 and 200 x 200, `ArtworkFormat_Cover128` and `ArtworkFormat_Cover200` |

The chapter atoms stand together in time order.

A chapter without a `ChapterAtom_Name` child is not counted. One with an empty name counts, and Now Playing shows "Chapter" and its number.

A program that writes the iTunesDB must cut titles to `ChapterTitle_MaxLength`.

## Read chapters

These calls work for any `MediaItem` of the library, playing or not. The caller needs no file access.

1. `MediaItem_GetChapterCount`. 0 means no chapters.
2. `MediaItem_GetChapterStartMs` for each index from 0.
3. `NativeString_InitEmpty`, then `MediaItem_GetChapterTitleAt` with that start. It takes a position, not an index. `NativeString_Destroy` frees the text.
4. `MediaItem_GetChapterIndexAt` for the chapter at a position.

All times count from the start of the track. A chapter includes its start and ends before the start of the next one.

| Position | Index | Title |
|---|---|---|
| Before the first chapter | -1 | random text, in Now Playing too (seen). Test the index first |
| In a chapter | its index | its title |
| Past the end | the last index | the last title |
| Track without chapters | -1 | empty |

For the playing track take the item from `MediaPlayer_CopyCurrentItem` and the position from `MediaPlayer_GetPosition`. The item can be null. Free it with `MediaItem_Destroy` and `Runtime_OperatorDelete`.

The calls take no lock, and the first one for a track builds an index. Call them on the UI task. Apple also calls them on the iAP task. What happens when both make the first call together is unverified.

`MediaItem_HasChapterArtwork` tells whether the chapters have pictures. The player moves its artwork session to the picture of the chapter, so `ArtworkSession_GetImage` on `MediaPlayer_artwork_session` follows the chapters.

## Move between chapters

| Need | Call |
|---|---|
| Next or previous chapter only | `MediaPlayer_SkipForward`, `MediaPlayer_SkipBackward` with mode 2. 0 means it did not move |
| Next or previous chapter, else track | the same with mode 1 |
| A given chapter | `MediaPlayer_Seek` with its start |
| Start a track at a chapter | set `NowPlayingStartTime`, then play the row, as `AudiobookChapters_SelectRow` does |

- Back goes to the start of the current chapter when more than 3 seconds have played, else to the previous chapter (seen).
- Back in the first 3 seconds of the first chapter returns 0 with mode 2 (seen).
- Back before the first chapter goes to the start of the track and returns 1 (seen). Mode 1 does not reach the previous track from there.
- In a video, a step forward passes over a chapter that starts within 5 seconds. If that is the last chapter, the step does not move (seen).
- Skips work while paused, and playback stays paused (seen).
- Repeat One does not change the steps. At the end of the last chapter the track starts again (seen).
- `MediaPlayer_GetPosition` can answer the old position for a moment after a seek or a skip (seen in a video). A second skip in that moment starts from the old chapter.

The Next and Previous buttons in Now Playing use mode 2 first and then the track step. The chapter keys of a remote (`UIKey_AudioNextChapter`, `UIKey_VideoNextChapter`, `UIKey_RemoteNextChapter` and their previous keys) use mode 1. The audio keys work while an audio track plays, the video keys while a video plays.

## Notice a new chapter

| Cause | `MediaPlayer_listeners` | Observer of `NowPlayingModel` |
|---|---|---|
| Next or previous chapter | `MediaPlayerEvent_ChapterChanged` | `NowPlayingEvent_ChapterChanged` |
| Playback crosses the boundary | none for the chapter. `MediaPlayerEvent_ArtworkChanged` if the picture changes | none |
| `MediaPlayer_Seek` | as above | none |

All rows are seen. A seek and a crossing both send `MediaPlayerEvent_PositionChanged` within about a second.

To follow every change:

1. On the UI task, make an event recipient with `EventRecipient_Construct` and 0. Its `EventRecipient_event_method` does the work of step 4.
2. Make a listener object. Its vtable +4 gets the listener, the event and an argument. Add it with `ListenerList_Add` on `MediaPlayer_listeners`.
3. In the listener only post. For `MediaPlayerEvent_PositionChanged`, `MediaPlayerEvent_ChapterChanged` and `MediaPlayerEvent_ItemChanged`, make an event with `Event_Construct` in memory from `Runtime_OperatorNew`. Send it with `EventRecipient_PostEvent` and `no_wait` 1. The firmware deletes the event, also when the call returns 0.
4. In the recipient, on the UI task, forget the last chapter after `MediaPlayerEvent_ItemChanged`. After every event, read the playing item and compare its `MediaItem_record` and its chapter index with the last ones. Without an item or without chapters the index is -1.
5. To stop, call `ListenerList_Remove`. Keep the recipient in memory, because events can still be on their way.

The listener runs on the task that sent the event, with the list locked and sometimes with `MediaPlayer_mutex` held. A call to the player or to a chapter function there can block two tasks against each other.

After a skip the new index can come with the next position event, up to a second later.

Seen with this recipe: a natural boundary, a skip while playing and while paused, a seek back, and a track change from the first chapter to the first chapter of the next track.

A hook on `MediaPlayer_PostEvent` needs the same comparison. After a move to an earlier chapter, Apple's `MediaPlayer_UpdateChapter` can post `MediaPlayerEvent_ChapterChanged` about ten times a second. It stops when playback reaches the last chapter or a track starts (seen). `MediaPlayer_Seek` and the step back both cause it.

## Give a track chapters at runtime

An extension can add chapters to a track that has none. Do all steps on the UI task, in one go.

1. Read `MediaRecord_extension` of the track's record. If bit 0 of its `SongRecordExtension_flags` is set and `SongRecordExtension_chapter_data` is not null, stop. The track has chapters, and their readers hold no reference, so they cannot be replaced safely.
2. Build the container in memory: 12 zero bytes, then the root atom. Its children are the chapter atoms, together and in time order, and then the header atom with `ChapterDataFlags_Names`. The atom layout is above `AtomContainer_Create` in `media/chapters.toml`. Cut titles to `ChapterTitle_MaxLength`.
3. Call `ChapterData_CreateFromBlob`. It copies the memory. Stop if it returns an error. If `ChapterData_chapter_count` is 0, call `ChapterData_Release` and stop.
4. Save `MediaRecord_extension`, then call `SongRecord_EnsurePrivateExtension` on the record. When it returns 0 the field can be null, and the next chapter call would read through it. Put the saved pointer back, call `ChapterData_Release` and stop.
5. Read `MediaRecord_extension` again and store the chapter data in its `SongRecordExtension_chapter_data`.

`TrackData_DestroyStorage` frees the chapter data with the library. `SongRecord_Destroy` does not, so deleting that one track leaks it.

Seen on a playing song: the count, titles and steps worked at once. With the allocation of step 4 forced to fail, the restored pointer kept the track usable. When a USB connection unloaded the library, the data was released once. After the eject the library loaded again without the added chapters.

Pictures also need `MediaRecordFlags1C_HasChapterArtwork` and `MediaRecordFlags1C_HasArtwork` on the record, thumbs in the ArtworkDB, and `MediaPlayer_RebuildArtwork` for a playing track.

TODO: test pictures for chapters added at runtime.

## Screens

| Screen | Behaviour |
|---|---|
| Audiobooks list | a book with chapters opens its chapter list, also with a single chapter (seen). A book without chapters plays |
| Chapter list | `AudiobookChaptersController`, for audiobooks only |
| Now Playing, third line | the chapter title for audiobooks, podcasts and videos, the album for music |
| Now Playing, bar | a mark at each chapter except the first, see [ui.md](ui.md) |
| Now Playing, centre button | adds a page with the chapter picture (`RES_NowPlaying_Screen_ChapterArt`) when the track has chapters, a cover and chapter pictures |

`Property_NowPlayingChapterTitle` gives the chapter title for every kind of track. For a track without chapters it gives the track title.

## Accessories

Car stereos and remotes with a display can ask for the chapter count, index, title, length and time played, and can choose a chapter. Lingo 4 uses `IAPExtendedInterface_SendChapterInfo`, `IAPExtendedInterface_SendChapterPlayStatus`, `IAPExtendedInterface_SendChapterName` and `IAPExtendedInterface_SetChapter`. Lingo 3 has the same functions. The answers come from the calls above.

TODO: test the accessory commands with a car or a dock.
