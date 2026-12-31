# Music library

`ITunesDB_ImportLibrary` reads `iPod_Control/iTunes/iTunesDB` into RAM at start and after disk mode. The lists and playback work on this copy. Every track and every string of a track stays in RAM until the next import.

"Seen" on this page means a trace of every read of the library in the emulator, with 420 tracks. The traces cover the import, all Music and Videos lists, Cover Flow, Search, playback, standby and a car that browses the library.

## What a track takes

| Data | Bytes | Holds |
|---|---|---|
| `MediaRecord` | 288 | The fields of the track, string tokens and the file path |
| `SongRecordExtension` | 48 | Podcast, TV show, rental and chapter data. A track without any shares `TrackData_default_extension` |
| `MediaEntry` | 48 | The track's place in one list. The library and every playlist have their own |
| Order | 4 per list and order mode | `MediaEntry` pointers in sorted order |
| Title | 8, and 2 per character | `TrackData_title_cache` stores each title, also equal ones |

`FixedPool` chunks and heap headers come on top. Artists, albums, genres and composers share equal strings.

## Import

1. `TrackData_InitializeStorage` creates the string caches. Eight of them get a hash index: artist, display artist, album, grouping, genre, kind, EQ and series name. Each index takes 384 KiB, used or not.
2. `ITunesDB_ImportTrackDataset` makes the records.
3. `ITunesDB_ImportPlaylistDataset` finds each playlist's tracks through `TrackData_FindRecordByTrackId`. It reads `track_id` and `date_added` of every track.
4. `TrackData_ClearImportIds` sets `track_id` and the group ids to 0.
5. `Library_BuildFilteredPlaylists` picks the playlists for the menu.
6. `StringCache_FinalizeAll` frees the hash indexes and the unused end of each cache.

A cache without the index flag finds equal strings by a search through its entries. Seen: with the flag off for grouping, kind, EQ and series name, Songs, Artists and TV Shows list the same rows.

## Lists

Opening a list walks one order and runs `MediaBrowser_EvaluateEntryFilters` on every track. The filter reads `media_kind` and `flags_1c` and stores its answer in `MediaEntry_flags`. The rows on screen read their own title and artist. Scrolling reads nothing else of the other tracks.

Fields read from all or most tracks (seen):

| Action | Order mode | Besides `media_kind` and `flags_1c` |
|---|---|---|
| Songs | Title | none |
| Artists | Artist | `display_artist`, `album`, `flags_14`, `flags_15` |
| Albums | Album | `album`, `artist` |
| Genres | Genre, Album | `genre`, `album`, `artist` |
| Composers | Composer, Album | `composer`, `album`, `artist` |
| Cover Flow | Artist, Album | `album`, `artist`, `flags_15` |
| TV Shows | Title, Album, Database | `title`, `flags_14`, `flags_15`, the extension |
| Search, opened | Artist, Album, Database | `album`, `artist`, `display_artist`, `flags_15` |
| Search, a query | none | `title` |

A car that asks for artists, albums or songs causes the same reads as the screen. Idle menus read no track.

`MediaBrowser_BuildGroupedValues` allocates 4 bytes for every track of the list and stores one token per artist, album, genre or composer in them. Only the composer tokens are read back. The other arrays mark the group as built. Seen: with the artist, album and genre tokens overwritten, the lists scroll and open as before.

`MediaBrowser_BuildSongs` allocates 4 bytes for every track of the list too, and stores the entries that pass the filter.

A browser keeps its arrays until another selection clears them. Search has a browser of its own, so its arrays stay while other lists build theirs.

## Playback

| Action | Reads |
|---|---|
| Play from a list | `entries`, `artwork_id` and `flags_1c` of every track in the list. Each gets a `MediaEntry` in the playing list |
| Read-ahead | `path`, `dbid`, `start_ms`, `stop_ms` and the gapless fields of the playing track and the tracks it loads after it |
| Now Playing | The playing track only |
| Shuffle turned on or off | `artwork_id` and `flags_1c` of every track in the playing list |
| Save of play counts | Counts, dates, `rating`, `flags_8f`, `bookmark_ms` and `length_ms` of every track (`PlayCounts_Write`) |

## Fields for few readers

| Field | Readers |
|---|---|
| `path` | `MediaItem_GetPath`, `TrackData_FindSongByPath` and copies of a record |
| `pregap`, `postgap`, `sample_count`, `gapless_data` | One `MediaItem` getter each and copies of a record |
| `genius_id` | `MediaItem_GetGeniusId` and `TrackData_FindRecordByGeniusId` |
| `comment`, `category`, `grouping`, `kind`, `eq` | `SongRecord_CompareField` for an order by that field, and `MediaItem` getters |
| `date_modified`, `file_size`, `sample_rate`, `bitrate`, `year` | The same |
| `MediaEntry_source_id` | None found |

No read of the last three rows was seen after the import.

TODO: the callers of the `MediaItem` getters that go through its vtable.
