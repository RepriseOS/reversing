# Contacts, calendars, clocks, stopwatch and notes

`AppDataLoader_StartAll` loads contacts, calendars and notes into memory. Their names are in `symbols/osos-2.0.5/ui/organizer.toml`. The names of the clocks and the stopwatch are in `symbols/osos-2.0.5/ui/core.toml`. Everything here is read from the code unless marked "seen".

## Reading rules

- Read on the UI task. A load runs on its own task and frees the old data. A pointer is good only until the next load.
- Check for a load first. Contacts: the byte `ContactsModel_Loading`. Calendars: `CalendarService_IsLoading`.
- Copy each text before the next read. The texts of one getter share one static string.

## Files and encodings

| Start of the file | Read as |
|---|---|
| FE FF, FF FE or 00 | UTF-16 |
| EF BB BF | UTF-8 |
| anything else | Shift-JIS, EUC-KR, EUC-CN or Big5 in Japanese, Korean and Chinese. Else Latin-1, or MacRoman on an HFS+ iPod for a file without type and creator |

Write UTF-8 files with a byte order mark. In a vCard, `CHARSET` knows only `macintosh` and `x-mac-japanese`. A note can name its encoding in an XML tag: `<?XML ENCODING="utf-8"?>`. Characters above U+FFFF are not supported.

The firmware loads `ContactsLoader_MaxContacts` contacts and `NotesLoader_MaxNotes` notes. It cuts a note at `Note_MaxFileBytes`.

Notes have four more tags. `<ROT13>` decodes the text up to `</ROT13>`. `<ERRORS>` and `<INSTRUCTIONS>` replace the text of the note with the error list or an instructions text. `<SHOWPREFERENCES>` puts the settings in place of the tag.

## Contacts

`ContactsModel_Get` gives the model. `ContactArray_Get(model + ContactsModel_contacts, index)` gives a contact for index 0 to `ContactsModel_contact_count` minus 1. `Contact_GetProperty` and `Contact_GetIndexedProperty` read its texts without a change to the current contact.

| Text | Call | Properties |
|---|---|---|
| Name, title, company | `Contact_GetProperty` | `ContactsProperty_FormattedName`, `_Title`, `_Company` |
| Nickname | `NativeString_GetUtf8` on `Contact_nickname` | |
| Phones, mails, web pages, addresses | `Contact_GetIndexedProperty` | `_PhoneLabel` and `_Phone`, and the same pairs for `_Email`, `_WebPage` and `_Address` |
| Note | `Contact_GetIndexedProperty`, index 0 | `_NoteLabel`, `_NoteText` |

Do not read `ContactsProperty_Nickname`. It needs a format text that the firmware does not contain, and the formatter then reads from address 0.

Without a formatted name in the vCard, the contact is listed under its nickname, company, first mail address or first phone number, in this order. `Contact_name_source` says which one.

The picture stays in the vCard file. `ContactsModel_LoadPicture` reads the disk and decodes the JPEG on every call. `Contact_picture_length` is 0 without a picture.

To read the picture yourself:
1. Construct a string with `NativeString_InitEmpty` and call `Contact_GetPictureLocation`. The path is UTF-8, such as `Contacts/name.vcf`. `FileHandle_OpenString` takes the string. For `File_OpenLegacyPath`, pass its text through `LegacyPath_InitUtf8` with `FileVolume_Disk`.
2. Start at the offset. The first characters can be a line break and a space.
3. Keep letters, digits, `+` and `/`, and skip everything else. Stop when you have as many as the length says. The skipped characters are extra, so the text takes more bytes in the file than the length says.
4. Decode the kept text with `Base64_DecodeInPlace`.

The loader finds a picture with these vCard parameters: `BASE64` or `ENCODING=BASE64`, and `JPEG` or `TYPE=JPEG`, in upper or lower case. It ignores a picture with `ENCODING=b`. It keeps `ContactsLoader_MaxValueCharacters` characters of the text, so a JPEG above about 21 KB is cut at its end.

## Calendars

`CalendarService_store` holds the calendars. `CalendarStore_GetCalendar` gives one, and `CalendarEventArray_Get` and `CalendarToDoArray_Get` give its events and To Do's. An event and a To Do have the same record, `CalendarEvent`.

A date is a day number and a second of that day. Day 1 is January 1 of year 1. `DateTime_ToDayNumber` and `DateTime_FromDayNumber` convert it. A range is four words: start day, start second, end day, end second.

An event has no flag for a whole day. Such an event starts and ends at second 0, and its end day is after its start day.

### Events of a day

There are two ways:
- `CalendarService_SelectDay`, then the indexed `CalendarProperty_RowTitle` and `_RowTime`. `CalendarService_SelectEvent` picks a row for the texts from `CalendarProperty_Summary` to `_Notes`. This writes the day, the event list and the selection that the stock calendar screens show.
- Walk the events of each calendar with `CalendarEvent_FindOccurrence` and the range of the day. This writes nothing in the service. Run `CalendarZone_RefreshLocalOffset` once before.

`CalendarProperty_DayHasEvent` with a day number as index says whether a day has an event.

### Repeats and time zones

`CalendarEvent_FindOccurrence` has three traps:
- The occurrence of a repeat comes back in the time zone of the event. A single event comes back in local time.
- When no repeat is in the range, it tests the first date of the event again. This test skips the excluded dates, so a deleted first occurrence is found.
- For a repeating event of several days, every day of the first occurrence counts as a start. A weekly event from December 4 to 6 is also found on December 7 and 8 (seen in the emulator).

To get the first two right, call the parts:
1. `CalendarEvent_ToEventZone` on the range.
2. For an event with `CalendarEvent_Repeats`, `CalendarEvent_FindRepeat` with the converted range. For another event, `CalendarRange_Overlaps` with the range at `CalendarEvent_start_day`.
3. `CalendarEvent_ToLocal` on the result.

The third trap is in `CalendarEvent_OccursOn`, so `CalendarEvent_FindRepeat` has it too. A wrong result starts after the first day of the event and before its end day, both in the time zone of the event. An event that repeats within its own length can have a real occurrence there.

`CalendarEvent_FindRepeat` returns the first occurrence only. Ask for one day at a time to get them all. It tests every start day from the length of the event before the range to the same length after it, for each day of the range.

### Triggered alarms

The alarms service keeps the alarm that rings. `AlarmsProperty_TriggeredText` and `AlarmsProperty_TriggeredTime` read it for a calendar alarm and for an alarm clock. With no alarm ringing both give no text.

The alarm clock screen has the buttons Dismiss and Snooze. `AlarmTriggered_HandleLeaveAlarm` reads the selected button. Dismiss runs `AlarmsService_RearmTriggered` and Snooze runs `AlarmsService_SnoozeTriggered`. The buttons come from the `SORC` id at `OptionBarViewDescriptor_source`.

Every three seconds `SelectionModel_ShowTriggeredAlarm` opens the alarm clock screen while an alarm rings and `RES_Alarms_Alarm_Clock_Triggered_Screen` is missing from the stack. A replacement for that screen has to keep this screen id or stop `SelectionModel_alarm_timer`. An alarm that is due while `AlarmsService_IsBlocked` is nonzero waits until it is 0.

## World clocks

`WorldClockService_Get` gives the service. `WorldClockService_clocks` is the list and `WorldClockService_clock_count` its length. `WorldClockArray_Get` gives one clock. The file is `iPod_Control/Device/clock`.

| To | Call |
|---|---|
| add a clock | `WorldClockService_Add` with a `TimeZone_zone_id` |
| change a clock | `WorldClockService_Select`, then `WorldClockService_SetSelectedZone` |
| remove a clock | `WorldClockService_Remove` |

- Add, change and remove write the file before they return. The caller waits for the disk.
- They then notify `Property_Count`, so the Clocks screen updates.
- `WorldClockService_SetSelectedZone` trusts the index. It is -1 until a screen or `WorldClockService_Select` sets it.
- `WorldClockService_Remove` frees the clock. Read the list again afterwards.
- `WorldClockService_Remove` also removes the last clock. Apple's screen calls it only with two or more clocks. An empty list gets a California clock at the next start.
- No limit on the number of clocks was found in the service, the file reader or the screens.

`WorldClock_offset_minutes` is standard time. Add 60 minutes while `WorldClock_IsDSTActive` returns 1.

`TimeZones` has two names for each city. `TimeZone_FindByCity` takes the id in `TimeZone_city` and gives the zone id.

## Stopwatch

`StopwatchService_Get` gives the service. One session at a time is the current one. `StopwatchService_HasCurrent` tells whether there is one, and `StopwatchService_running` whether its time runs.

| To | Call |
|---|---|
| start a new session | `StopwatchService_EndCurrent` with 1, then `StopwatchService_StartNew` |
| pause and go on | `StopwatchService_Stop`, `StopwatchService_Resume` |
| end a lap | `StopwatchService_Lap`, only while there is a current session |
| end the session and keep it | `StopwatchService_EndCurrent` with 1 |
| delete a session | `StopwatchService_SelectSession`, then `StopwatchService_DeleteSelected` |
| delete all | `StopwatchService_ClearAll` |

- Times are in milliseconds. `StopwatchSession_total` grows every 120 ms. Call `StopwatchSession_Update` for the exact time while it runs.
- A session stops at 24 hours. A lap has the same limit.
- A session keeps its last 199 laps.
- The code has a limit of five sessions that has no effect. It tests the index of the new session, and that is always 0.
- Sleep pauses the stopwatch. It stays paused after the wake (seen). The iPod goes to sleep from the main menu after the usual two minutes, and the stopwatch screen keeps it awake (seen in the emulator).
- Disk mode pauses it too.
- The sessions reach the file `iPod_Control/Device/timer` in `System_SaveAll`. The file reader adds each session at the front, so the order turns around with each load.

## Notes

`NotesService_GetCurrentNote` gives the open note. `NotesProperty_Text` is its text, and `NotesProperty_Name` is the name of the note or folder. `Note_links` lists the links with their first and last character.

`NotesService_FollowLink` follows the link with `NoteLinkFlags_Highlighted`. `NoteLinks_HighlightNext` and `NoteLinks_HighlightPrevious` move the highlight between the links on the screen.

| Link in the note | Type |
|---|---|
| a note, folder or picture | `NoteLinkType_Note` |
| `song=`, `ipod:music?` | `NoteLinkType_Music` |
| `video=`, `ipod:video?` | `NoteLinkType_Video` |

The attribute `nopush` keeps the target out of the history. `popall` closes the open notes screens above the first one and opens the target folder. A link to a named anchor stores the anchor's position in `Note_anchor_character`, and the note opens there.

A link from one note to another flips `NotesService_contents_alternate`, and `RES_Notes_Contents_Screen` and `RES_Notes_Contents_Screen_Alt` take turns.

Half a second after a note opens, `NotesService_anchor_timer` runs `NotesService_ScrollToAnchor`. It looks for the text view of the stock screen and uses it without a test for NULL. A screen that replaces the stock note page has to stop this timer or keep that view.
