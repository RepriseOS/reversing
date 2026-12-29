# Text formatting

Dates, times, sizes and counts as text in the interface language. The names are in `format.toml`, the language data in `resources.toml`.

`UI_GetResourceService` returns the service that holds the language. Call the functions with a `service` argument on the UI task. A change of the language or of the 24-hour clock rewrites the date strings, and the functions read them without a lock.

## Where the format comes from

Two settings change the text: the interface language and the 24-hour clock. No separate region setting was found.

Each language has a `LocaleDateTimeResource` with the names of months and weekdays, AM and PM, and 13 date and time patterns. `LocaleDateTime_Load` copies them when the language is selected. `LocaleDateTime_English` is the fallback.

The 24-hour clock changes only `LocaleDateTime_short_time`, to "%H:%M" in every language. The kinds of the next section that use this pattern follow the setting. Swedish shows "15:05" there and "15.05.07" in the time with seconds. Czech and Turkish use 24 hours with both settings.

## Dates and times

1. Fill a `DateTime`. `DateTime_GetCurrent` gives the time of the clock, `DateTime_FromHfs` the time of a library record.
2. Call `LanguageResourceService_FormatDate` with a buffer of 128 bytes and a `DateFormatKind`.
3. Test the result. 0 means an empty text.

| Kind | English | German |
|---|---|---|
| `DateFormatKind_LongDate` | March 3, 2009 | 03. März 2009 |
| `DateFormatKind_MediumDate` | Mar 3 2009 | 3. Mär 2009 |
| `DateFormatKind_NumericDate` | 3/3/09 | 3.3.09 |
| `DateFormatKind_MonthDay` | 3/3 | 3.3 |
| `DateFormatKind_ShortTime` | 3:05 PM | 3:05PM |
| `DateFormatKind_ShortTime`, 24-hour clock | 15:05 | 15:05 |
| `DateFormatKind_DayMonthTime` | 3 Mar 3:05 PM | 3.3. 3:05PM |

`format.toml` shows a text for every kind.

These kinds need care:
- `DateFormatKind_DateTime` keeps the 12-hour clock in most languages when the 24-hour clock is on. In Danish, Finnish and Norwegian it has no AM or PM. For a full date and time, join `DateFormatKind_LongDate` and `DateFormatKind_ShortTime`.
- `DateFormatKind_ShortTimeNoAmPm` keeps the 12-hour clock in most languages too.
- `DateFormatKind_Weekday` and `DateFormatKind_ShortWeekday` read `DateTime_weekday`. `DateTime_ToDayNumber` writes it.
- `DateFormatKind_Recent` gives broken UTF-8 for a weekday in Japanese.

### Own patterns

`LanguageResourceService_FormatPattern` takes a pattern such as "%A %-d %B" and fills in the names of the language. The order of the parts is then the same in every language. The comment of `LocaleDateTime_Format` lists the conversions.

Give every number with "-" enough room. The function writes such a number past the end of a buffer that is too small. The same happens with a width smaller than the number. Keep a pattern with `%T` below 240 bytes.

### Clock texts

`ResourceService_GetResource` with `UI_GetSelectionModel()`, `Property_String` and a `SelectionModelProperty` returns the current date or time as text. The next read overwrites the text, so copy it.

## Durations

`Duration_Format` gives "m:ss" or "h:mm:ss" in every language. Hours have no limit. Style 1 writes a time below one minute as "%d Seconds" in the interface language, also for 1.

## Sizes

`Settings_FormatByteCount` writes a size into a `NativeString`. The unit and the decimal separator come from the language: "1.0 KB", "1,0 KB" in German, "Ko" in French.

- Units are 1024. The largest unit is GB.
- A size below 1024 bytes gives "0 KB".
- Below 100 of a unit it adds one decimal, cut and not rounded.
- A size just below a full unit gets the decimal 10, for example "1.10 KB" for 2047 bytes.

For other rounding, compute the number and the decimal digit. Then pass both to `NativeString_Format` with an `AboutScreen_Fractional` string from `ResourceService_GetString`.

## Counts

A count has a string for one and a string for every other number.

1. Read `MediaLists_OneSong_String` for 1, else `MediaLists_SongCount_String`, with `ResourceService_GetString`.
2. Format the second one with `NativeString_Format`.

Albums, artists, podcasts, playlists, videos, episodes, seasons and photos have the same pair. `NowPlaying_TrackCount_String` is "%d of %d". Stock lists show "Unknown" for an album, artist or season count of 0. A language has no third form: Russian writes "песни(ен)".

## Numbers

The firmware has two formatters.

| | `NativeString_Format`, `Runtime_Sprintf`, `SmallFormat_Snprintf` | `Runtime_Snprintf` |
|---|---|---|
| Integers of 64 bits | no | yes |
| Floats | no | yes, always with "." |
| Pointer, "#", h and z | no | yes |
| Zero padding of a negative number | wrong, "00-42" | "-0042" |
| Left-aligned text | wrong, pads too much | not tested |
| NULL for %s | reads address 0 | not tested |

`%q`, `%Q` and `%z` belong to `Sqlite_Mprintf` and `Sqlite_Snprintf`.

What the firmware lacks:
- Grouping of thousands. A list shows "1234567 Songs".
- A decimal separator for own numbers. Only the size strings contain one.
- A percent format of the language.

## Seen in the emulator

These calls ran on the UI task of stock 2.0.5: all kinds, sizes, durations, clock texts and the counts of songs and albums in English, German, French, Swedish, Danish, Russian and Japanese, and the 24-hour clock in six languages. Own patterns and both formatters ran in English. The About screen in German showed "154 MB benutzt". Date & Time showed "29.12.26".
