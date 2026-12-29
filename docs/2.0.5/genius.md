# Genius

Genius reads one SQLite file and three iTunesDB fields. "Seen" results come from a hand-built library in the emulator: Genius playlists from a chosen song, a Genius Mix that plays, saved Genius playlists.

## iTunesDB

| Field | Use |
|---|---|
| mhit +0x1e4, u64 | `MediaRecord_genius_id`, the key of the genius rows. 0 means no Genius for the song. The mhit header must reach +0x1ec |
| mhbd +0xa4, u16 | `TrackData_genius_playlist_size`: tracks per Genius playlist |
| mhbd +0xa6, u16 | `TrackData_genius_playlist_min`: fewest tracks a Genius playlist needs |
| mhyp byte +0x52 | 0x20 marks a Genius Mix (`MediaListKindFlags_GeniusMix`); its tracks are the mix seeds |

The algorithm also reads play count, last played, skip count and last skipped (mhit +0x50, +0x58, +0x98, +0xa0).

## Extras.itdb

`iPod_Control/iTunes/Extras.itdb` (`ExtrasDatabase_GetPath`) holds three tables:

```sql
SELECT version, data FROM genius_config;
SELECT genius_id, version, data FROM genius_metadata WHERE genius_id = ?1;
SELECT genius_id, data FROM genius_similarities WHERE genius_id = ?1;
```

`Genius_Load` runs after the library loads. A genius_config row with non-empty data sets `Genius_enabled`; without it Start Genius shows "Connect to iTunes to activate Genius." The metadata version column is read by no code. `Genius_GetVersionLimits` reports 1 to 20 for all three tables.

Blobs are little-endian.

genius_config.data:

| Field | Meaning |
|---|---|
| u32 count | constraint count; 0 skips everything below |
| count × constraint | u32 type, then its words; type 0 or an unknown type ends the list |
| u64 (optional) | bit 0 set: generation ends when either relaxing a constraint or finding new candidates fails; clear: when both fail |
| u32 (optional) | mix page size, default 50 |

| Type | Name | Words |
|---|---|---|
| 1 | already_added | 4 × u32 when the config version is 2 or more, else none (defaults 10, 50, 10, 10) |
| 2 | compatible_genre | u32 metadata slot, u32 n, n × {u64 key, u32 m, m × u64 compatible key} |
| 3 | distance | 4 × u32, the first a metadata slot |
| 4 | skip_count | w0..w3; rejects a track when skips > w0, now − last skipped < w1, (w2 = 0 or last played − last skipped < w2) and skips × 100 > w3 × (skips + plays), all unsigned. {0, 0, 0, 0} accepts every track |
| 5 | random_jitter | 2 × u32 |

genius_metadata.data: u64 values, one per slot. Constraints read a slot by index; a missing slot reads 0. A song needs a row with non-empty data, or the generator skips it. Its similarities are read only while its metadata row exists (`GeniusQueries_ReadSimilarities` tests the metadata statement).

genius_similarities.data:

| Offset | Field |
|---|---|
| 0 | u32 compressed |
| 4 | u32 zlib length (compressed blobs) |
| 8 | uncompressed: u32 n, then n × u64 genius_id |
| 8 | compressed: a zlib stream; inflated it holds u32 n, n × u64 genius_id |

## Playlist building

`Genius_StartForItem` seeds `GeniusLib_CreatePlaylist` with the song's genius id. `GeniusLib_NextTrack` returns the seed, then the seed's similar ids in blob order, then the similar ids of each added track. Each id passes the config constraints and needs a metadata row. A generator queues each genius id once. `GeniusPlaylistBuilder_AddNext` adds the song with that genius id (`TrackData_FindRecordByGeniusId`). Building stops at `TrackData_genius_playlist_size` tracks or when the ids run out; after 1000 ticks it continues behind the Genius loading screen. Fewer than `TrackData_genius_playlist_min` tracks shows "Genius is unavailable for the selected song."

A Genius Mix seeds `GeniusLib_CreateMixPlaylist` with the genius ids of its tracks, at most 100 picked at random; the first pick is the seed and needs a metadata row. A mix builds `TrackData_genius_playlist_min` tracks. Seen: skipping past the last track ends the mix; on uninterrupted playback the last track repeated with Repeat off, and the mix builder ran no more.

To start a mix from another screen:

1. `GeniusMix_Load` with a `LibraryModelRef`.
2. `GeniusMix_SelectNext` or `GeniusMix_SelectPrevious` until `GeniusMix_selected_index` is right.
3. `GeniusMix_IsSelectedPlaying` answers 1 when this mix plays already.
4. `GeniusMix_Start`, then `GeniusPlaylistBuilder_Fill` with `GeniusMix_builder` until it returns nonzero.
5. `GeniusPlaylistBuilder_HasMinimum` tells whether the mix has enough tracks.
6. `GeniusMixes_HandlePlaylistReady` shows how the finished playlist goes to the player.
7. `GeniusMix_Unload` when the screen closes.

`LibraryBrowser_genius_mix_count_method` and `LibraryBrowser_genius_mix_method` list the mixes without this object. The Genius Mix object uses the first 12.

Seen: the Now Playing context menu offers Start Genius only for songs with a genius id; the song list offers it for every song.

## Saved playlists

Save Playlist writes `iPod_Control/iTunes/GeniusPlaylist_<n>.plist` (seen):

| Key | Value |
|---|---|
| savedIndex | n |
| seedTrackPersistentID | seed dbid |
| version | 0 |
| name | seed title |
| DBTimestampMacOSDate | the iTunesDB file time below, at save |
| trackMasterIndexes | track indexes in the mhlt |
| trackPersistentIDs | track dbids |
| playlistPersistentID | the list's dbid, written when non-zero; a list loaded with one keeps it |

At boot every `GeniusPlaylist_<n>.plist` in `iPod_Control/iTunes` becomes a playlist under Playlists, with Refresh, when DBTimestampMacOSDate equals the current iTunesDB file time (seen: a saved playlist came back after a reboot and was gone once the iTunesDB was rewritten). Loading adds the seedTrackPersistentID track, then the tracks at trackMasterIndexes, skipping missing indexes and the seed, and keeps the playlist only when it holds a track; trackPersistentIDs are read by no code. When playlistPersistentID names an iTunesDB playlist, that playlist is replaced. The firmware leaves stale plists on the disk (seen).

The file time is `ITunesDB_GetFileTime`, the iTunesDB modification time as `DateTime_ToUnixSeconds` counts it (broken-down fields read as UTC seconds since 1970). The writer and the reader both subtract 3600 × m from it on an HFS+ volume, m being zone plus DST minutes, when `RTC_GetZoneOffsets` returns 1 (a zone is set). The comparison is exact (seen: a plist two seconds off was dropped, one computed with this rule loaded).

| Volume | Value |
|---|---|
| FAT32 | the directory entry's write date and time fields, seconds = 2 × (time & 0x1f), no time zone (seen) |
| HFS+ | contentModDate − 2082844800 + 60 × m − 3600 × m; m = 0 while no zone is set (read from the code) |

## Open

- What iTunes stores in each metadata slot, and the meaning of the constraint words.
- How Genius Mix artwork is chosen.
