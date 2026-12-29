# Search

`SearchService_Instance` runs the queries of Music > Search. The service exists from boot to shutdown. It works without the Search screen (seen: a query set, published and sorted from the Music menu).

All calls below belong to the UI task.

## Query

1. `SearchService_ResetBrowser` clears an earlier selection. The Search screen runs it on every activation. The hits are numbered by the unfiltered artist, album and song groups of the browser. Call it from ARM code: a Thumb caller crashes on the return (seen).
2. `ResourceService_SetResource(service, Property_String, Property_SearchQuery, text, 0)` sets the UTF-8 text and starts the query. The service has no length limit.
3. The helper thread fills a `SearchResults` object. `SearchService_IsBusy` returns 0 at the end.

An empty text clears `SearchService_query_active`. The rows and the results of the query before stay. `SearchService_CancelQuery` stops the helper thread, waits for it and sets empty results; `SearchService_PublishResults` then empties the rows.

A hit contains each word of the query. Case and accents of the name are ignored. A query character above U+00FF finds nothing, so Hebrew, Cyrillic or Japanese queries have no hits.

| Hit of the first word | Score |
|---|---|
| Start of the name | 10000 |
| After a space or punctuation | 100 |
| Inside a word | 10 |

Each further word adds 1000, 100 or 10.

The service keeps the results of up to 10 earlier queries in `SearchService_cache`. A text that starts with one of them is searched only in the results of the last query. After "a" and "zzz", "album" finds nothing (seen). Two calls before each query make every search complete:

1. `SearchResultsList_Clear(service + SearchService_cache)` empties the list.
2. `SearchResultsList_PushFront(service + SearchService_cache, service + SearchService_empty_results)` puts one entry in.

Both need `SearchService_IsBusy` 0. The entry is required: a query that is interrupted falls back to the entry before it, and reads invalid memory in an empty list. An entry without a query matches no text.

The mode of `SearchService_ResetBrowser` (5) finds artists, albums and audio items. Mode 6 finds videos.

## Rows

1. `SearchService_PublishResults` takes the results into the rows. It works while the query runs and takes the hits found so far.
2. `SearchService_SortRows(service, 100)` adds later hits and sorts for 100 ms. Repeat it on a timer until it returns 1. The Search screen waits 500 ms or 1 ms between two calls. A query without hits always returns 0; stop when `SearchService_IsBusy` and `SearchService_CountResults` are both 0.
3. `SearchRows_GetCount(service + SearchService_rows)` is the number of rows. `SearchService_GetRow` returns one.

A `SearchRow` has the number, the kind and the score. Rows of all kinds are mixed: the higher score comes first, then the title. A row can move until the sort is complete.

| Kind | Title | Second line | Item |
|---|---|---|---|
| `SearchRowKind_Artist` | artist name | "1 Album" | artist group row |
| `SearchRowKind_Album` | album name | "8 Songs" | album group row |
| `SearchRowKind_Song` | song title | artist | `LibraryBrowser_ReadSongItem(item, browser, number)` |

`SearchService_CopyRowTitle` and `SearchService_CopyRowDetail` give the texts. The indexed properties `Property_SearchRowTitle` and `Property_SearchRowDetail` give the same through one shared buffer, valid until the next read.

Reading texts while a query runs is safe as long as the selection of the browser stays the same. The groups are built before the query and only read by both tasks; the Search screen reads them during a query too. `SearchService_SelectArtist`, `SearchService_SelectAlbum` and `SearchService_ResetBrowser` free groups. Run `SearchService_RequestStop` and wait for `SearchService_IsBusy` 0 before them.

## Opening a row

`SearchController_SelectRow` does this:

| Row | Steps | Screen |
|---|---|---|
| Artist, one album | `SearchService_SelectArtist`, `SearchService_SelectAlbum` row 0 | `MediaLists_Songs_Screen`, `MediaLists_Songs_Plain_Layout` (seen) |
| Artist, more albums | `SearchService_SelectArtist` | `MediaLists_Albums_Screen`, `MediaLists_Albums_WithTrackCount_Layout` |
| Album | `SearchService_SelectAlbum` | `MediaLists_Songs_Screen`, `MediaLists_Songs_Plain_Layout` (seen) |
| Song | `MediaListController_PlaySongRow` | `MusicNowPlaying` (seen) |

Before a list opens:

1. `MediaListSelection_SetTitle` sets its title: the album name, or the artist name for the album list.
2. The browser goes as a pointer text under `NavigatorKey_LibraryToUse` into `NavigatorProperties`.
3. `SearchService_CopyBrowserRef` and `LibraryModelRef_Assign` put a reference into `MediaListNavigatorModel`.

The next list works on the browser of the service with its selection. `SearchService_ResetBrowser` after the return clears it.

## Events

The service notifies its observers (`Observer_AddSubscription`) on the UI task:

| Property | When |
|---|---|
| `Property_SearchBusy` | query starts, query ends |
| `Property_SearchResults` | new results object, early in the query |
| `Property_SearchCountText` | every 200 ms during a query and once after |

The Search screen publishes on `Property_SearchResults` and sorts on its own timer. A poll of `SearchService_IsBusy` on a UI timer works too.

## Library reload

`SearchService_Prepare` runs after a library reload. It clears the query, waits for the helper thread, empties the results and the cache of earlier queries and builds the groups again. The rows keep the old numbers until `SearchService_PublishResults`. Set the query again after a reload.
