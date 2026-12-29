# UI: screens, menu rows and events

## Screens

`ControllerRegistry_InvokeScreenFactory` creates a pushed screen from a controller class name, a screen id and a layout id. Some Settings screens:

| Screen | Controller | Screen id | Layout id |
|---|---|---|---|
| Settings list | `TSilverSettingsMenuListCntlr` | `RES_SettingsMenu_Main_Screen` | `RES_SettingsMenu_Main_Layout` |
| Settings > Main Menu | `TCSettings_MainMenu` | `RES_Settings_MainMenu_Screen` | `RES_Settings_MainMenu_Layout` |
| Settings > Legal | `TSilverCntlr` | `RES_Settings_Legal_Screen` | `RES_Settings_Legal_Layout` |

Each controller factory builds its screen definition with `UI_ConstructScreenDefinition`, which runs `UI_LoadScreenLayouts`: every block of the screen's `SLst` becomes a prepared layout in `ScreenDefinition_layout_cache`, keyed by layout id. Showing a layout goes through `ScreenController_switch_layout_method`, which calls `ResourceScreenController_show_layout_method` (`ResourceScreen_ShowLayout` in `ResourceScreenController_vtable`; each addon class has its own copy). That looks the layout up with `ScreenDefinition_GetOrInsertLayout` and aborts on NULL. The lookup inserts NULL for an unknown id, so the layout must be in the screen's `SLst` when the controller is created. Resources are read from the resource bank at that moment, with no boot-time registry, so screens and layouts added later with `ResourceBank_SetResource` work if they are in place before the push.

## Menu rows

A list's rows are blocks in an `ITEM` resource (`RES_SettingsMenu_Items` for Settings). Row fields: `MenuRow_id`, `MenuRow_style`, `MenuRow_visible`, `MenuRow_title` (a `SORC` id or property source) and `MenuRow_title_from_model`. Styles in stock tables:
- `MenuRowStyle_Text`: text without an arrow.
- `MenuRowStyle_Submenu`: text with an arrow.
- `MenuRowStyle_InlineValue`: a title plus a second `SORC` binding with destination `SourceDestination_InlineValue`, drawn as the blue value beside the title (Shuffle, and Sound Check's `RES_SettingsMenu_SoundCheck_Item`).
- `MenuRowStyle_ModelLayout`: the model picks a style for each expanded row (see below).

`MenuItems_RegisterAll` builds the menu registry once at UI start, before `UI_InitResourceProviders`. It maps each row id to its row data by loading every ROM `ITEM` table through `ResourceBlockList_Load`, so an `AppendBorrowedBlock` hook runs during this load too. `MenuItem_SetVisible` looks the id up there and writes `MenuRow_visible`. If the value changed, it calls `Model_notify_method` on `UI_GetResourceService()` twice with the item id as property: once with type `Property_ItemChanged`, once with `Notify_None`. `MenuList_HandleNotification` rebuilds an open list (`MenuList_RebuildVisibleItems`) when a `Property_ItemChanged` names one of its items; a closed list reads `MenuRow_visible` when next built. Only registered rows are reached: rows appended after the registry is built, or `ITEM` tables that exist only as overrides, return 0. Row ids are not unique: 47 stock rows have `MenuRow_id` 0, mostly the only row of a one-row `ITEM` table, and cannot be addressed by id.

`MenuList_RebuildVisibleItems` drops rows whose `MenuRow_visible` is 0 and subscribes to the Settings-style sources of rows with `MenuRow_title_from_model` set. The last such row is the list's dynamic row: `MenuList_QueryProperty` reports the row count as visible rows minus one plus that row provider's `Property_Count` answer. A model-backed last row must answer `Property_Count` with 1 or it disappears; N expands it into N rows.

Expanded rows are read with `ResourceService_GetIndexedResource(service, type, property, index)`, `index` from 0 to N-1. It calls the provider's indexed slot (`Settings_IndexedProperty_slot` for Settings) with `*out` cleared, then parent services, then falls back to the plain property. `MenuList_GetRowProperty` maps a list position to the `ITEM` row and the index within it. `Property_ItemId` returns `MenuRow_id`.

For a `MenuRowStyle_ModelLayout` row the list asks `Property_Layout` per index and uses the answer as that row's style; no answer means `MenuRowStyle_Text`. It also asks the plain slot for `Property_LayoutSet`, a pointer to a zero-terminated list of styles to build (`{3, 4, 0}` for the Main and Music Menu lists). `MenuRowStyle_Check` (flush left) and `MenuRowStyle_CheckIndented` ask `Property_Drawable`, `Property_Bitmap` and `Property_String` per index. A non-NULL `Property_Bitmap` answer is a `BMap` resource pointer, drawn as the checkmark; without one a check row looks like a flush-left text row. `MenuRowStyle_Text` rows without image bindings ask only `Property_String`.

Each row style is an object that maps its cells to `SORC` destinations. The text style maps two cells to destinations 8 and 9, and the check styles add a bitmap cell for `SourceDestination_RowBitmap`. A check row was seen asking for drawable and bitmap only when its `SORC` has a binding with that destination, as `RES_Settings_MainMenu_Item` does. TODO: find the function that reads the map. `MenuRowStyle_TwoLine` draws the `SourceDestination_InlineValue` source as a grey second line. Music > Songs (`TSilverMediaListCntlr_Songs`) has three layouts:
- `ITEM` 0x1e: `MenuRowStyle_Text`.
- `ITEM` 0x1f: `MenuRowStyle_TwoLine`, title at destination 1 and artist at destination 0xa.
- `ITEM` 0x20: style 13.

The two-line Songs list was seen asking only for the title, the inline value and a drawable/bitmap at `SourceDestination_RowStatusSelectedBitmap`, never for its destination-8 binding.

Text rows bind their normal status image through `SourceDestination_RowStatusBitmap` and their selected image through `SourceDestination_RowStatusSelectedBitmap`. When the row is the current item and playback is playing or paused, the stock media source returns a `Bitmap` loaded from `RES_Menu_Playing_Bitmap` or `RES_Menu_PlayingSelected_Bitmap`; both states use the same pair. These destinations also carry other status images, such as the Shuffle row icon, and are separate from the artwork destination `SourceDestination_RowBitmap`.

Settings > Main Menu is `TCSettings_MainMenu` on `RES_Settings_MainMenu_Screen`. The screen's `Resource_VSlt` binds `RES_SettingsList_View` to `RES_Settings_MainMenu_Items`, one `MenuRowStyle_ModelLayout` row (`RES_Settings_MainMenu_Item`) with source `Service_Settings` property 0x8909 (0x890a and `RES_Settings_MusicMenu_Item` for Music). The property comes from the `ITEM` row, not the class. `SettingsModel_GetProperty` answers `Property_Count` for 0x8909 and 0x890a with fixed counts (34 and 13, including Reset) and `Property_LayoutSet` with the style list. `SettingsModel_GetIndexedProperty` answers from `MainMenuSettingsRows` and `MusicMenuSettingsRows` (`MenuSettingsRow_*`):
- `Property_Layout`: `MenuSettingsRow_layout_kind`.
- `Property_String`: the title.
- `Property_Bitmap`: `RES_Menu_Checked_Bitmap` for a visible row, `RES_Menu_CheckedSelected_Bitmap` when it is the selection model's current row, nothing for a hidden row. The Reset row (index 33 and 12) shows its own icon when selected.

Index bounds and the Reset index are fixed. `ResourceService_GetBitmap(UI_GetResourceService(), id)` returns such a `BMap` resource pointer.

The `chosen` binding of `RES_Settings_MainMenu_Item` runs `HandleMainMenu`, which `SettingsMainMenu_HandleAction` passes to `MainMenuSettings_HandleSelection`. That reads the index from `SelectionModel_current_index_method`, the selection model's current-row slot (see `UI_GetSelectionModel`). Index 33 calls `ScreenController_emit_event_method` (`UI_EmitControllerEvent`) with `GotoScreen_ConfirmCancelResetMenu`, posting `controller.GotoScreen_ConfirmCancelResetMenu`, which the layout's `SEVT` turns into a `navigator.PushScreen` of the Reset confirmation. Any other index goes unchecked to `SettingsModel_ToggleMainMenuItem` through `MainMenu_Toggle_call`.

`SettingsMainMenu_HandleAction` sits in `SettingsMainMenu_Action_slot` and `SettingsMainMenu_SecondaryAction_slot`; Music's `SettingsMusicMenu_HandleAction` (`HandleMusicMenu`, Reset at index 12) in the two `SettingsMusicMenu_*Action_slot`s. Both return 1 for their action, including the `ActionSupportQuery` probe (answered without acting), and 0 otherwise. Only `SettingsModel_GetIndexedProperty`, `SettingsModel_GetProperty` and these handlers treat the list position as a row index. The toggle screens bind no `selected` or `delayedselected` events, and the checkmark highlight compares the list position with the selection model's current row.

The toggle flips `MenuSettingsRow_visible` and continues only if the list view is on screen. It then calls `MenuItem_SetVisible` for the row's `RES_MainMenu_*_Item`, notifies `Notify_All` for `RES_Settings_MainMenu_Item` (Music notifies `RES_Settings_MusicMenu_Item` and redraws the list), mirrors one special row into a second table and stores the visibility bit in the preference record. When preferences load, `SettingsModel_LoadPreferences` calls `SettingsModel_ApplyMainMenuPreferences` and `SettingsModel_ApplyMusicMenuPreferences` (site `MusicMenu_Apply_call`). They rebuild the row tables, read each stock row's preference bit and call `MenuItem_SetVisible` for 33 and 12 rows, never beyond.

Settings > EQ is `TCSettings_EQ` on `RES_Settings_EQ_Screen`. Its `VSlt` binds the same list view to `RES_Settings_EQ_Items`, one `MenuRowStyle_Text` row (`RES_Settings_EQ_Item`) with source `Service_Settings` 0x890f (23 presets). The `CEVT` binds the row's `chosen` to `HandleEQ` and `selected` to `ShowSetting_EQ`, once for all expanded rows. `SettingsEQ_HandleAction` dispatches both:
- `SettingsEQ_ApplySelection` reads the current index, calls `SettingsModel_SelectEQMenuIndex` and pops with `ScreenController_pop_self_method` (`ScreenController_PopSelf(controller, 0x10)`, which calls `Navigator_PopTop`).
- `SettingsEQ_ShowPreview` passes the index to `SettingsModel_SetPreviewIndex`, which stores it and notifies `Notify_All` for preview property 0x891a. The index is not checked. `SelectionModel_GetCurrentIndex` returns -1 when it finds no list. For -1 or a row past the presets, `SettingsModel_GetEQPresetPreview` returns a text pointer where a bitmap resource is expected, and `Bitmap_LoadResource` faults on it (seen above a screen without a list). A hook at `SettingsEQ_ShowPreview_SetPreviewIndex_call` can drop such an index.

Settings > Backlight (`TCSettings_BacklightTimer`) has the same preview. `SettingsBacklight_ShowPreview` passes the selection model's current row to `SettingsModel_SetBacklightPreviewIndex`, which stores it and notifies `Notify_All` for property 0x891b. The index is not checked. `SettingsBacklightRows` has `SettingsBacklight_row_count` (7) rows. For any other index, -1 included, the bitmap property answers with a text pointer and `Bitmap_LoadResource` faults on it (seen above a screen without a list). A hook at `SettingsBacklight_ShowPreview_SetBacklightPreviewIndex_call` can drop such an index.

The Backlight row of the Settings list shows the stored timer through the same property. `Settings_ShowBacklightTimer` passes `PreferencesService_backlight_timer` as the index. A stored `BacklightTimer_15s` gives index 8, which has no row (read from the code, not run). The site is `Settings_ShowBacklightTimer_SetBacklightPreviewIndex_call`.

The language list after Reset All Settings runs `SettingsReset_HandleLanguage` when a row is chosen. It passes the current row to `SettingsModel_SetLanguage` without a check. With no list the index is -1, and the function then reads the three zero words before `Settings_LanguageTable` as a language (read from the code, not run). It sets no preview.

The current EQ preset is highlighted from the controller's event slot. After `UI_TransitionToLayout` shows the layout, the controller gets an `Event_Notification` whose `Notification_code` (at `Event_notification`) is `Notification_LayoutShown`; `UI_DisplayPreparedLayout` sends `Notification_LayoutChanged`. `SettingsEQ_HandleEvent` passes the screen's `ScreenDefinition_show_reason` to `SettingsEQ_SelectCurrentRow`. With `ShowReason_Push` that function finds the list with `SelectionModel_find_view_method(RES_SettingsList_View)`, takes its `Interface_List` with `Object_GetInterface` and calls `ListInterface_select_method(list, index)` with the current preset. `EQSetting_SelectCurrentRow` does the same for TCEQSetting. `ListInterface_select_method` is `MenuList_SelectRow`, which sets the row, redraws and restarts the `delayedselected` timer.

The layout display paths also call `MenuList_RestoreState`, which re-applies the list's saved row (the row whose `prID` matches the saved one, or the saved index), so a select made at the wrong moment is overwritten, with row 0 on a first visit. A clone of the Settings list controller has to select right after the stock `ScreenController_activate_method` returns, not on `Notification_LayoutShown` (seen). Right after the push the layout is not shown and the list view may not exist.

### Row style catalogue

The row-style table holds one object per style, 2 to 27 and 31. Every style draws the title (destination 1). Each style was seen in Settings > Main Menu; supported means it rendered like a stock row.

| Style | Height | Second line (destination 10) | Checkmark (destination 12) | Chevron when selected | Stock example |
|---|---|---|---|---|---|
| `MenuRowStyle_Text` (2) | one line | no | no | no | Settings > EQ |
| `MenuRowStyle_Check` (3) | one line | no | yes, right | no | Main Menu rows |
| `MenuRowStyle_CheckIndented` (4) | one line, indented | no | yes, right | no | Main Menu rows |
| `MenuRowStyle_Submenu` (5) | one line | no | no | yes | Extras, Artists |
| `MenuRowStyle_TwoLine` (6) | two lines | not drawn from a Settings source | no | no | Songs |
| `MenuRowStyle_TwoLineSubmenu` (7) | two lines | yes | no | yes | Genres |
| 8, 10 | two lines | yes | no | no | Podcast episodes (10) |
| 9, 11 | two lines | yes | no | yes | none |
| `MenuRowStyle_InlineValue` (12) | one line | value on the right | no | no | Settings > Shuffle |
| `MenuRowStyle_Artwork` (13) | tall | yes | broken: drawn in the empty artwork slot | no | Songs (artwork layout), Movies |
| `MenuRowStyle_ArtworkSubmenu` (14) | tall | yes | broken: drawn in the empty artwork slot | yes | Albums, TV Shows, Games |
| `MenuRowStyle_IconTitle` (15) | tall | no | no | no | none |
| `MenuRowStyle_IconTitleSubmenu` (16) | tall | no | no | yes | none |
| `MenuRowStyle_Icon` (17) | tall | yes | no | no | none |
| `MenuRowStyle_IconSubmenu` (18) | tall | yes | no | yes | none |
| `MenuRowStyle_Refresh` (19) | one line in a 44-pixel row | no | no | a fixed refresh icon on every row | Genius |
| `MenuRowStyle_TallSubmenu` (20) | one line in a 44-pixel row | no | no | yes | Genius |
| 21, 23 | tall | yes | broken: drawn in the empty left slot | no | none |
| 22, 24 | tall | yes | broken: drawn in the empty left slot | yes | Podcasts (24) |
| 25, 26, 27, 31 | — | — | — | — | crash the firmware when built this way |

Supported:
- One line: 2, 5 (chevron), 12 (value on the right), 15, 16 (chevron), 20 (chevron).
- Two lines: 7 (chevron), 8, 9 (chevron), 10, 11 (chevron).
- Tall two lines: 13, 14 (chevron), 17, 18 (chevron), 21 to 24 (22 and 24 chevron).

Styles 15 to 18 have a picture slot on the left. `SourceDestination_RowIconBitmap` fills it on a normal row and `SourceDestination_RowIconSelectedBitmap` on the selected one.

A row needs `MenuRow_title_from_model` set to 1 for a picture or a second line. Each cell then uses the `SORC` binding of its own destination. With 0 every cell uses the first binding, so the second line repeats the title and the picture slot stays empty (seen).

`MenuRowModels` holds the object of each style. The first menu list that is built creates all of them. `MenuRowModel_height` is the row height, and `MenuRowModel_create_cells_method` of the object's vtable builds the cell views of a row (read from the code).

Styles 2 to 26 and 31 have a fixed height in pixels. An immediate in the constructor sets it. Style 27 takes its height from its content.

| Styles | Height | Site of `mov r2, #height` |
|---|---|---|
| 2, 5 | 24 | `0x0820f2cc` |
| 3 | 24 | `0x0823189c` |
| 4 | 24 | `0x082575c8` |
| 12, 25 | 24 | `0x0821f5d0`, `0x082316ec` |
| 6, 7 | 44 | `0x0822b8c0` |
| 8, 9 | 44 | `0x08257a00` |
| 10, 11 | 44 | `0x08257edc` |
| 19, 20 | 44 | `0x0822b49c` |
| 13, 14 | 55 | `0x0822e958` |
| 15, 16 | 55 | `0x082544ec` |
| 17, 18 | 55 | `0x0825493c` |
| 21, 22 | 55 | `0x082615a0` |
| 23, 24 | 55 | `0x082619f0` |
| 26 | 20 | `0x0822e3f8` |
| 31 | 80 | `0x08218a4c` |

`ListView_DrawRows` divides the visible height of the list by the row height. A full list is 220 pixels high and shows nine, five or four rows. With 24-pixel rows the four remaining pixels go to the first four rows.

The cells take their edges from `MenuCellDescriptor` records in ROM. Titles start 5 pixels from the left in styles 2, 3, 5, 6, 7, 12, 19 and 20. The offset is 13 in style 4 and 25 in styles 8 to 11. In styles 13 and 14 the title starts 10 pixels right of the cover. In styles 21 to 24 it starts 26 pixels right of the artwork cell. The cover takes its size from its bitmap and is copied without scaling. The media lists and the games list ask for `ArtworkFormat_Cover55` and fall back to 55 by 55 stock pictures.

The media lists (songs, albums, artists, podcasts, movies, TV shows, audiobooks) use `RES_SettingsList_Template` with `RES_SettingsList_Template_FullWidth`. Its `VLyt` sets the top edge of the list to 20 and the other three to 0.

The chevron is not a `SORC` cell. When the row is drawn, its views ask the list model, through `ResourceService_GetIndexedResource`, for `Property_Bitmap` with property `RES_Menu_Chevron_Bitmap` (and `Property_Visible` for the style's own record), and `MenuList_GetRowProperty` passes the query to the row's provider. Stock providers do not answer, so the lookup falls back to the resource bank and finds the 10 × 15 chevron bitmap (seen). A provider that claims the query without answering hides the chevron. Single selection is the list highlight on the current row (see the EQ list) and works with any style. A checkmark (multiple selection) renders correctly only in 3 and 4, which have neither a second line nor a chevron; the tall styles draw destination 12 in their artwork slot. Style 6 drew its second line from the music library in Songs but not from a Settings source. TODO: trace why. Destinations 8, 9, 13 to 20 and 32 were not tested; Artists and Songs carry destination-8 bindings that are never asked for.

## Settings preview pane

Every row of `RES_SettingsMenu_Main_Screen` has its own layout. The row's `delayedselected` binding runs a `ShowSetting_*` handler and the action `navigator.SwitchLayout` with that row's layout name, so the pane follows the highlighted row. Each layout has four instances:
- the status bar (`RES_StatusBarWhite_Template`);
- the background (`RES_FullScreenImage_Template`);
- the pane, `RES_SettingsPreview_Template` for most rows;
- the list (`RES_SettingsList_Template`).

The pane has a caption (`RES_SettingsPreview_Caption_Text`), the dark rounded box behind the icon (`RES_SettingsPreview_Background_View`, bound in the template to `RES_SettingsPreview_Background_Image`), an icon (`RES_Settings_Icon_View`) and a detail line (`RES_Settings_InfoDetail_View`). The pane instance's `Resource_VLyt` (`SsinInstance_layout_events_id`) binds each for that row. Each row's `VLyt` only shows or hides the box with `ViewOption_Visible`; Legal hides it. About's caption is a `Service_String` string, its icon `Service_Settings` property 0x891d and its detail line property 0x8905. A clone binds its own caption and bitmap through its pane instance's `VLyt`.

A `VLyt`, `VSlt` or `VCvs` block's kind is a view id, and its data is a block list of options:
- `ViewOption_Visible`: a byte, 1 to show, 0 to hide.
- `ViewOption_TopEdge`, `ViewOption_LeftEdge`, `ViewOption_BottomEdge` and `ViewOption_RightEdge`: one edge constraint each, in the descriptor frame's triple format.
- `Resource_SORC`: a source id.

The 30 stock `VSlt` resources hold only `ViewBinding_ItemTable` blocks: `{view id, ITEM id}`. Template views keep whatever was last applied, so a view a `VLyt` leaves out keeps the previous screen's caption or icon. A clone has to bind every pane view.

An image view (`BitmapView_LoadBitmap`) asks its source for `Property_Bitmap`, or `Property_Drawable` when that is its type. A `Property_Bitmap` answer points to a `BMap` resource (`BMap_format`, `BMap_stride` in bytes, `BMap_depth`, `BMap_bounds` as `{top, left, bottom, right}`, `BMap_payload_bytes`, `BMap_payload`). Formats in stock bitmaps:
- `BMapFormat_BGRA8888`: depth 32, stride = width × 4, bytes B, G, R, A (little-endian `0xAARRGGBB`), not premultiplied.
- `BMapFormat_Indexed8`: depth 8. The payload is a 32-bit palette count, that many 4-byte B, G, R, A entries, then one byte per pixel at the stride.
- `BMapFormat_RGB565`: depth 16.
- `BMapFormat_Indexed16`: depth 16. A palette as for `BMapFormat_Indexed8`, then 16-bit indices at the stride (`RES_SettingsPreview_Background_Image`).
- `BMapFormat_Mask8` and `BMapFormat_Mask4`: depth 8 or 4, no palette, each pixel a coverage value. `BitmapView_Draw` draws formats 2, 4 and 8 in the view's tint colour with `GraphicsDrawMode_Text`. The Settings pane icons (`RES_Settings_Brightness_Image` and the other `Settings_*_Image` resources) are `BMapFormat_Mask8`, 78 × 121 at stride 80.

Format 0 picks one from the depth.

In `RES_SettingsMenu_Main_Screen`'s `CEVT`, About and the rows with values (Shuffle, Repeat, Sound Check, Clicker, Sort By) handle `chosen` in place with `ShowSetting_*` or `ToggleSetting_*`. Volume Limit (`GotoVolumeLimit_or_Lock_or_EU_Screen`) and Backlight (`HandleSetting_BacklightTimer`) also use handlers. Main Menu, Music Menu, Brightness, Audiobooks, Radio Regions, EQ, Date & Time, Language, Legal and Reset Settings push a screen with `navigator.PushScreen`. The handlers in `Settings_HandleAction` work on the controller's Settings model and the stored preferences, not on the screen id, `ITEM` table or selection index. `RES_SettingsMenu_VolumeLimit_Item` and `RES_SettingsMenu_RadioRegions_Item` change visibility with state through `MenuItem_SetVisible`. A stock Settings layout keeps its own status bar `VCvs` and shows the title "Settings". Its list instance is bound through the `VSlt` of whichever screen shows it.

Dropping a stock row while a list loads and binding its id in another screen's `CEVT` is safe for the bindings: events are named by row id and preview layouts by name, not position. Only the Settings list controller's action slot understands `ToggleSetting_*` and `ShowSetting_*`, so another screen needs that controller class or its own handler. `MenuItem_SetVisible` still writes the shared stock row data.

### Switching layouts

`navigator.SwitchLayout(name)` resolves the name with `ResourceName_GetId` and calls `ScreenController_switch_layout_method(controller, layout_id, 0, 1)`; `navigator.PushLayout` passes 1 as the third argument. Calling the slot directly with a layout id is equivalent. The layout must be in the screen's `SLst`, or `ResourceScreen_ShowLayout` aborts. To make a name resolve, write the id into the slot `ResourceNames_FindOrInsertSlot(ResourceNameMap, &name)` returns for a `CppString` key; the map copies the key. The Settings list controller is rebuilt on every push and its screen definition rereads the `SLst`, so an `SLst` override only has to be in place before the push. The `ShowSetting_*` handlers only notify the Settings model (Shuffle: `Notify_All` for pane properties 0x891d and 0x8905) so bound views re-read while the row is highlighted. A layout switch applies the new pane `VLyt` anyway, so a row without a handler leaves nothing stale if its `VLyt` binds every pane view.

## Main, Music and Extras menus

The main menu is `RES_MainMenu_Items` on `RES_MainMenus_Main_Screen`, the Music menu `RES_MusicMenu_Items` on `RES_MainMenus_Music_Screen`. Their rows are the `RES_MainMenu_*_Item` and `RES_MusicMenu_*_Item` ids, in the order of `MainMenuSettingsRows` and `MusicMenuSettingsRows`. Extras is `TCExtrasMenu` on `RES_ExtrasMenu_Screen`; its rows (`RES_ExtrasMenu_*_Item`) are bound in the screen's `CEVT`, and only `HandleLock` and `HandleAddressBook` reach `ExtrasMenu_DispatchAction` (site `Extras_Action_slot`). Its list is bound to `RES_ExtrasMenu_Items` through a `ViewBinding_ItemTable` block in the screen's `Resource_VSlt`.

Each `*_Action_slot` is the `ScreenController_action_method` entry of a controller vtable. Main, Music and Now Playing each have two such vtables, so a hook binds both the plain and the `Secondary` slot. TODO: trace which class each screen creates.

Sites `MainMenu_Index_call` and `MusicMenu_Index_call` are `BLX r1` through the selection model; a replacement must call the original through r1.

### Lists the menu rows open

The rows of the Main and the Music menu open their lists through `navigator.PushScreen` bindings in the menus' `SEVT` tables. Every layout of both menus has the same bindings.

| Row | Screen | Layout |
|---|---|---|
| Playlists | `RES_MediaLists_Playlists_Screen` | `RES_MediaLists_Playlists_Screen_Default` |
| Artists | `RES_MediaLists_Artists_Screen` | `RES_MediaLists_Artists_Screen_Default` |
| Albums, Compilations | `RES_MediaLists_Albums_Screen` | `RES_MediaLists_Albums_WithArtistName_Layout` |
| Songs | `RES_MediaLists_Songs_Screen` | `RES_MediaLists_Songs_WithArtist_Layout` |
| Genres | `RES_MediaLists_Genres_Screen` | `RES_MediaLists_Genres_Screen_Default` |
| Composers | `RES_MediaLists_Composers_Screen` | `RES_MediaLists_Composers_Screen_Default` |
| Audiobooks | `RES_MediaLists_Audiobooks_Screen` | `RES_MediaLists_Audiobooks_WithAuthorName_Layout` |
| Genius Mixes | `RES_MediaLists_GeniusMixes_Screen` | `RES_MediaLists_GeniusMixes_Screen_Default`, `RES_MediaLists_GeniusMixes_SingleMix_Layout` for one mix |

The Main menu can also show rows for Music Videos, Movies, TV Shows, Rentals, Video Playlists, Podcasts and iTunes U. Music Videos opens the Artists screen and layout. The others have screens of their own.

Some of these screens open from other places too:

| Screen | Also opened by |
|---|---|
| Artists | Music Videos (Main and Videos menu), a genre |
| Albums | an artist, a composer, Search |
| Songs | an album, an artist or composer with one album, Search |

The screen id is the same in all of these cases. The browser the list reads tells them apart:

- Compilations: `MediaBrowser_compilation_albums` is 1.
- Music Videos: `MediaBrowser_include_kinds` is `MediaKind_MusicVideo` alone. The Music menu rows store `MediaKind_Music | MediaKind_MusicVideo`.
- A genre, an artist or a composer: `MediaBrowser_selected_genre`, `MediaBrowser_selected_artist` or `MediaBrowser_selected_composer` holds its index. It is -1 for the menu rows.

A context menu's View Artist, View Album and View Compilation go through the Main menu, the Music menu and the Artists or Albums screen. `SelectArtist`, `SelectAlbum` or `SelectCompilation` is set in the navigator properties on that way, and the Artists or Albums screen takes it and opens the next list at once (`AlbumsController_ApplyRequestedAlbum`, `ArtistsController_ApplyRequestedArtist`).

A row of the Playlists screen opens one of these:

| Row | Opens |
|---|---|
| Playlist or folder | `RES_MediaLists_NestedPlaylists_Screen` |
| Saved Genius playlist | `RES_MediaLists_GeniusPlaylist_Screen` |
| Genius | `RES_MediaLists_Genius_Screen` or the Genius introduction |
| On-The-Go without songs | the On-The-Go instructions |

A playlist or folder inside a folder opens `RES_MediaLists_NestedPlaylists_Screen` again.

Three bindings run `navigator.PopToScreen` with `RES_MediaLists_Playlists_Screen`: saving the On-The-Go playlist, clearing it (`RES_MediaLists_NestedPlaylists_Screen_OTGDialog`) and saving a Genius playlist. The action pops every screen and the iPod panics when that id is missing from the stack (see [Navigation](#navigation)). A screen that replaces the Playlists screen above Apple's inner lists has to answer the same id.

### Reading the rows of a list

A media list controller has its `LibraryModelRef` at `MediaListController_model` as soon as it is set up. The rows can be read through that model.

The rows are built on first use. The build method returns the number of rows, and the All row is extra. It returns at once when the rows exist. Otherwise it goes once over the tracks of the current list. `MediaBrowser_genre_count` keeps its value when the genres are cleared, so use the returned number.

| List | Build | Name | Second line | Value for select | Select |
|---|---|---|---|---|---|
| Artists | `LibraryBrowser_build_artists_method` | `LibraryBrowser_artist_name_method` | `LibraryBrowser_artist_albums_method` | `LibraryBrowser_artist_value_method` | `LibraryBrowser_select_artist_method` |
| Albums | `LibraryBrowser_build_albums_method` | `LibraryBrowser_album_name_method` | `LibraryBrowser_album_subtitle_method`, `LibraryBrowser_album_tracks_method` | `LibraryBrowser_album_value_method` | `LibraryBrowser_select_value_method` |
| Genres | `LibraryBrowser_build_genres_method` | `LibraryBrowser_genre_name_method` | `LibraryBrowser_genre_artists_method`, `LibraryBrowser_genre_albums_method` | `LibraryBrowser_genre_value_method` | `LibraryBrowser_select_genre_method` |
| Composers | `LibraryBrowser_build_composers_method` | `LibraryBrowser_composer_name_method` | | `LibraryBrowser_composer_value_method` | `LibraryBrowser_select_composer_method` |
| Podcasts | `LibraryBrowser_build_podcasts_method` | `LibraryBrowser_podcast_name_method` | `LibraryBrowser_podcast_episode_count_method` | `LibraryBrowser_podcast_value_method` | `LibraryBrowser_select_podcast_method` |
| iTunes U | `LibraryBrowser_build_itunes_u_method` | `LibraryBrowser_itunes_u_name_method` | `LibraryBrowser_itunes_u_episode_count_method` | `LibraryBrowser_itunes_u_value_method` | `LibraryBrowser_select_itunes_u_method` |
| TV Shows | `LibraryBrowser_build_series_method` | text of `LibraryBrowser_series_value_method` | `LibraryBrowser_series_season_count_method`, `LibraryBrowser_series_episode_count_method` | `LibraryBrowser_series_value_method` | `LibraryBrowser_select_series_method` |
| TV Seasons | `LibraryBrowser_build_seasons_method` | `LibraryBrowser_season_number_method` | `LibraryBrowser_season_episode_count_method` | row index | `LibraryBrowser_select_season_method` |

The seasons are those of the selected show. `MediaBrowser_SelectSeriesIndex` and `MediaBrowser_SelectSeasonIndex` reject index -1. The select methods of Podcasts and iTunes U first make the list of podcasts or of iTunes U current. They do nothing on a model whose `LibraryBrowser_item_flags` is 2.

The name methods give an empty text for a row that is not built. Artists and albums without a name are shown as `RES_MediaLists_UnknownArtist_String` and `RES_MediaLists_UnknownAlbum_String`.

All models of `LibraryBrowserOwnership_Main` share `App_browser`. A selection made through one model changes the rows of all of them. `MediaListController_layout_shown_method` of Artists, Genres and Composers first clears the selection of its own group.

#### Titles

`RES_StatusBarWhite_Text` shows the title. The layouts of two media lists bind it to a fixed string:

| Layout | String |
|---|---|
| `RES_MediaLists_Podcasts_WithEpisodeCount_Layout` | `RES_MediaLists_Podcasts_String` |
| `RES_MediaLists_iTunesU_WithEpisodeCount_Layout` | `RES_MediaLists_iTunesU_String` |

The two Genius Mixes layouts have a template of their own without this view. Every other layout of the media lists binds it to `Property_MediaListTitle`, which answers `MediaListSelection_title`. The code that opens a list sets this title first, with `MediaListSelection_SetTitleResource` for a stock text or `MediaListSelection_SetTitle` for the name of a row. Movies, TV Shows, Music Videos, Rentals and Audiobooks get theirs in the handler of their menu row. Playlists and Video Playlists set theirs in `PlaylistsController_Activate` and `VideoPlaylistsController_Activate`, so the title is set again when the user returns to the screen.

#### Row texts

`MediaListSelection_GetIndexedProperty` gives the finished texts of the rows, with the counts and the unknown names filled in. It answers `Property_String` and reads the list the shared `MediaListSelection` holds, so `MediaListSelection_SetList` has to come first. Its `row` counts from 0 and includes the All and Genius rows. The action rows inside a playlist are items of their own and are left out.

| Layout | Title | Second line |
|---|---|---|
| `RES_MediaLists_Artists_Screen_Default` | `Property_ArtistName` | |
| `RES_MediaLists_Composers_Screen_Default` | `Property_ComposerName` | |
| `RES_MediaLists_Genres_Screen_Default` | `Property_GenreName` | `Property_GenreDetail` |
| `RES_MediaLists_Albums_WithArtistName_Layout` | `Property_AlbumName` | `Property_AlbumArtist` |
| `RES_MediaLists_Albums_WithTrackCount_Layout` | `Property_AlbumName` | `Property_AlbumSongCount` |
| `RES_MediaLists_Songs_Plain_Layout` | `Property_SongTitle` | |
| `RES_MediaLists_Songs_WithArtist_Layout` | `Property_SongTitle` | `Property_SongArtist` |
| `RES_MediaLists_Playlists_Screen_Default` | `Property_PlaylistName` | `Property_PlaylistDetail` |
| `RES_MediaLists_NestedPlaylists_Screen_Default`, `RES_MediaLists_GeniusPlaylist_Screen_Default` | `Property_NestedPlaylistRow` | `Property_NestedPlaylistDetail` |
| `RES_MediaLists_Genius_Screen_Default` | `Property_GeniusSongTitle` | `Property_GeniusSongArtist` |
| `RES_MediaLists_PodcastEpisodes_Plain_Layout`, `RES_MediaLists_iTunesUEpisodes_Plain_Layout`, `RES_MediaLists_TVEpisodes_Plain_Layout` | `Property_EpisodeTitle` | `Property_EpisodeDate` |
| `RES_MediaLists_Movies_WithTime_Layout` | `Property_MovieTitle` | `Property_MovieLength` |
| `RES_MediaLists_Rentals_Screen_Default` | `Property_RentalTitle` | `Property_RentalTimeLeft` |
| `RES_MediaLists_VideoPlaylists_Screen_Default` | `Property_VideoPlaylistName` | `Property_VideoPlaylistCount` |
| `RES_MediaLists_MixedVideoTracks_WithSubInfo_Layout` | `Property_NestedVideoPlaylistRow` | `Property_NestedVideoPlaylistDetail` |
| `RES_MediaLists_Audiobooks_WithAuthorName_Layout` | `Property_AudiobookTitle` | `Property_AudiobookAuthor` |
| `RES_MediaLists_AudiobookChapters_Plain_Layout` | `Property_ChapterTitle` | |
| `RES_MediaLists_Podcasts_WithEpisodeCount_Layout` | `Property_PodcastName` | `Property_PodcastEpisodeCount` |
| `RES_MediaLists_iTunesU_WithEpisodeCount_Layout` | `Property_ITunesUName` | `Property_ITunesUEpisodeCount` |
| `RES_MediaLists_TVShows_WithEpisodeCount_Layout` | `Property_TVShowName` | `Property_TVShowDetail` |
| `RES_MediaLists_TVSeasons_Screen_Default` | `Property_TVSeasonName` | `Property_TVSeasonEpisodeCount` |

The Playlists and NestedPlaylists screens use `MenuRowStyle_ModelLayout` for these rows, so `Property_Layout` gives the style of each row.

#### First row

`MediaListController_list_option` is nonzero for a list with an All row: Artists and Composers (All Albums), Genres (All Artists) and Albums (All Songs). Playlists starts with Genius and sets `MediaListController_genius_row` in its `ScreenController_activate_method`. Visible row 0 is then index -1 and row n is index n - 1.

`MediaListController_map_visible_row_method` reads the shared `MediaListSelection`, which `MediaListController_LayoutShown` fills. Until that ran, use `MediaListController_list_option` of the controller. For a Playlists controller, always count the Genius row.

#### Playlists

`LibraryBrowser_playlist_count_method` and `LibraryBrowser_playlist_value_method` give the top-level playlists in library order. The screen shows Genius playlists by name, then folders, smart playlists and the others. `MediaListSelection_BuildPlaylistOrder` makes that order, and `MediaListSelection_GetPlaylist` returns the view of a shown index. Both work on the model of the shared selection, so `MediaListSelection_SetList` has to come first.

The name is `MediaListView_GetName`, and `RES_MediaLists_OnTheGo_String` for the list `MediaListView_IsOnTheGo` accepts. The second line is `MediaListView_GetMusicCount`. A Genius playlist shows the artist of its seed song there.

#### Inside a playlist or folder

`LibraryBrowser_current_list_method` gives the list. `NestedPlaylistsController_LayoutShown` selects it, so before that the model has another list. `LibraryBrowser_select_list_method` selects one by its view.

- A folder has a nonzero `MediaListView_GetChildCount`. Every row is a list, read with `MediaListView_GetChild`. A row is a folder itself when it has children.
- Every row of any other list is a song. `LibraryBrowser_build_songs_method` gives their number and `LibraryBrowser_song_item_method` the item.

The On-The-Go list has two action rows above the songs and a Genius playlist has one.

| Row | Title | Chosen |
|---|---|---|
| `RES_MediaLists_NestedPlaylists_Save_Item` | `RES_MediaLists_SavePlaylist_String` | `HandleSaveOTGPlaylist`, then `navigator.PopToScreen` with `RES_MediaLists_Playlists_Screen` |
| `RES_MediaLists_NestedPlaylists_Clear_Item` | `RES_MediaLists_ClearPlaylist_String` | `navigator.SwitchLayout` to `RES_MediaLists_NestedPlaylists_Screen_OTGDialog`, whose Select runs `HandleClearOTGPlaylist` |
| `RES_MediaLists_GeniusPlaylist_Refresh_Item` | `RES_MediaLists_Refresh_String` | `HandleRefreshPlaylist` |

`HandleStartGenius` comes from the context menu. `NestedPlaylists_MapVisibleRow` returns negative indices for them. `NestedPlaylistsController_SelectRow` treats a negative index as a song to play.

On the On-The-Go list `MediaListController_AddBrowserToOnTheGo` removes the song of the row. It flashes the row first, and `MediaListController_RemoveFlashedRow` runs when the flash ends. A screen without a list view can do the same work directly, in this order:

1. Get the player with `MediaPlayer_GetItemInterface`. Skip step 2 when `MediaPlayerItemInterface_is_stopped_method` answers 1.
2. Take the current item with `MediaPlayerItemInterface_copy_current_item_method`, which can answer NULL. When its dbid is that of the song in the row, call `MediaPlayerItemInterface_stop_method`. Playback ends there and the next song stays silent. Apple's code compares the dbid alone, so it also stops the same song playing from another list. Free the copy.
3. Call `App_RemoveOnTheGoEntry(App, row)`. The row counts songs from 0, without the two action rows. It also removes the song from the playback list while that list came from On-The-Go.
4. Set `MediaList_kind_counts_dirty` on the On-The-Go list, as `MediaListView_InvalidateKindCounts` does.
5. Call `MediaListSelection_NotifyPlaylists` to refresh the playlist rows of Apple's screens.

`MediaPlayer_Stop` waits for the audio worker and clears `MediaPlayer_plays_on_the_go`, so step 3 leaves the playback list alone after a stop. This order is read from the code and is unverified on a running iPod.

#### Covers

- Album: `LibraryBrowser_album_artwork_method`, or the id from `LibraryBrowser_album_artwork_id_method`.
- Artist: `ArtistGroup_artwork` of the row in `MediaBrowser_artists` points to `ArtistGroup_artwork_count` ids. `ArtworkDatabase_FindById` finds the entry of an id.
- Playlist: `PlaybackList_GetEntryByIndex` on its view gives an entry without a selection. `MediaEntry_GetRecord` and `MediaBrowser_GetRecordArtworkId` lead to the id. A folder has not been checked.

The media lists get the covers of their rows from the `ListArtworkSession`. `MediaListSelection_SelectArtworkSource` gives it the source for the list's category. Songs lists have no source, except the Music Videos list (`MediaListCategory_MusicVideos`).

The source of the Music Videos list is a `SongArtworkProvider`. It takes a row as an index into the songs of the main library browser. A list that reads another browser needs its own lookup, for example `MediaItem_GetArtworkId`. Search turns the covers off with `MediaListSelection_SetRowArtworkEnabled`.

#### Select

`MediaListController_select_row_method` holds the select function of each class.

| List | Reads |
|---|---|
| `ArtistsController_SelectRow`, `AlbumsController_SelectRow`, `GenresController_SelectRow`, `ComposersController_SelectRow` | `MediaListController_model` |
| `PlaylistsController_SelectRow` | the model and playlist order of the shared `MediaListSelection` |
| `NestedPlaylistsController_SelectRow` | the current list of `MediaListController_model` |

Playlists needs `MediaListSelection_SetList` with its own model and `MediaListSelection_BuildPlaylistOrder` before the call when its layout was never shown. The functions emit their events through the controller. They were read in the code, and a call on a controller outside the navigator's stack is unverified.

#### Order of the calls

A list is set up in three steps.

1. `MediaListController_InitList` stores the model and the options.
2. `ScreenController_activate_method` runs when the navigator enters the controller. Playlists sets its title and its media kinds there.
3. `MediaListController_layout_shown_method` runs for `Notification_LayoutShown`. It fills the shared `MediaListSelection`.

#### Title

The select function of the parent list stores the title of the next one with `MediaListSelection_SetTitle`. It is the name of the row or the All text. `MediaListController_LayoutShown` copies it to `MediaListController_title`. Read `MediaListSelection_GetTitle` before that call and `MediaListController_title` after it.

The select function also stores its row with `MediaListSelection_SetCurrentRow`. The list of chapters reads its book from that row of the parent list.

## Resource blocks

UI resources are a 32-bit count followed by blocks of `{bytes, kind, data}`, each padded to 4 bytes. `ResourceBlockList_Load` passes the kind word to `ResourceBlockList_AppendBorrowedBlock` as metadata.

The ROM bank's resources live in `ResourceRomImage` (`ResourceRomImage_bytes`): a `ResourceRomHeader`, one `ResourceRomType` per type with the offset of its `ResourceRomEntry` table, and the payloads from `ResourceRomHeader_index_bytes` on. A payload is at `ResourceRomImage + ResourceRomHeader_index_bytes + ResourceRomEntry_offset`. The BMap payloads span `BMapPayloads_bytes` from `BMapPayloads_address`. At run time `ResourceBank_rom_index` points at a `RomResourceIndex` with the same pointers.

`ResourceBank_SetResource` copies the data into the heap. Replacing an override frees the previous copy, invalidating pointers into it.

## Resource lifetime

### Override storage

`UITask_Main` builds one ROM-backed bank per language plus the UI bank (`ResourceBank_kind` = `ResourceBankKind_Rom`), installs the UI bank with `UI_SetResourceBank`, then runs `MenuItems_RegisterAll`. `UI_SetResourceBank` destroys the bank it replaces, but nothing else calls it, so the UI bank and its overrides last until reset. `ResourceBank_GetResource` looks in `ResourceBank_overrides` first, then in the ROM index at `ResourceBank_rom_index`.

`ResourceBank_overrides` maps a type to a per-type map, which maps an id to an entry of `ResourceOverride_bytes` (`ResourceOverride_length`, `ResourceOverride_data`). Both are the firmware's sorted array map: 8-byte {key, value} slots searched by bisection, growing by 4 slots when full and shrinking by 4 when 4 are free. A heap block is the request rounded up to 4, plus an 8-byte header, rounded up to 8, at least 16 bytes. One override of n bytes costs:
- the copy: max(16, round8(round4(n) + 8)) bytes;
- the entry: 16 bytes;
- an 8-byte slot in the per-type map.

The first override of a type also allocates the per-type map (0x28 bytes, a 48-byte block), its slot array and a slot in the outer map.

### Removing an override

No function removes an override from a ROM-backed bank. A heap-only bank (`ResourceBankKind_Heap`) keeps the same kind of map at `ResourceBank_rom_index`, and `ResourceBank_RemoveHeapResource` removes from it: it finds the entry with `ResourceOverrides_Find`, removes the slot with `ResourceOverrides_EraseEntry` and frees the copy, but not the entry. `ResourceOverrides_EraseEntry(map, type, entry)` removes the slot whose value is `entry`, removes and frees the per-type map when it becomes empty, and returns 1 if a slot was removed. Both helpers take the map itself, so the same steps work on `ResourceBank_overrides`: find, erase, then `Heap_Free` the copy (`ResourceOverride_data`) and the entry. `Heap_Free` ends in the same free routine `ResourceBank_SetResource` uses. Afterwards `ResourceBank_GetResource` returns the ROM resource for a stock id and NULL for an override-only id. TODO: run this sequence in the emulator.

A `VLyt` override can be removed at the entry of `UI_ApplyInstanceResources`. The function looks the resource up by id after its entry and deletes its lists before it returns. Its callers pass the instance, which names the `VLyt` by id. The other `VLyt` reader, `Layout_PreloadGlyphs`, also frees its lists before it returns. The map helpers take no lock, so this must run on the UI task. An instance's `VLyt` is usually applied twice, with own_views 1 and then 0, and `UI_ApplyLinkedViewResources` can apply it once more later. A pass after the removal reads the ROM `VLyt`. This comes from the code; it was not run. TODO: check that no view method called while a `VLyt` is applied calls `UI_ApplyInstanceResources` again.

`ResourceBank_Destroy` on a ROM-backed bank frees the ROM index and the outer map object, but no per-type maps, entries or copies.

`ResourceBank_SetResource` with 0 bytes stores a 0-length override, still a 16-byte block. `ResourceBank_GetResource` then returns a non-NULL pointer and length 0. `ResourceBlockList_Load` reads length 0, or a count of 0, as an empty list. `UI_LoadLayoutInstances` aborts on an `SLyt` with no blocks. `UI_ConstructScreenDefinition` checks only that the `SCST` pointer is non-NULL. TODO: trace how `UIEventMap_ReadStream` handles an empty event table.

### Pointers into resources

| Holder | Points into | Released |
|---|---|---|
| Prepared layout in `ScreenDefinition_layout_cache` | the `SLst` block (`Layout_screen_list_record`) and every `SSin` block of its instances (`Layout_instances`) | when the screen definition is destroyed, which deletes every prepared layout |
| `Layout_events` | nothing; `TEVT`, `SEVT` and `CEVT` are copied into a string and parsed | not applicable |
| A `ResourceBlockList` | every block it loaded, including blocks lent through `ResourceBlockList_AppendBorrowedBlock` | when the list is destroyed; it frees block data only if it owns it |
| A list view's `MenuList_item_blocks` | its `ITEM` blocks and any rows lent into them | when another table id is bound, or the list is destroyed |
| The menu registry | the row data of every row loaded while `MenuItems_RegisterAll` ran | never |
| A text row model (`TextMenuRow_Initialize`) | the `SORC` blocks of the title source of the last row it answered, through a `Source_LoadDescriptors` list | when it answers another row, or the model is destroyed |
| The context-menu model (`ContextMenuModel_Get`) | the action strings | when the next context menu is shown |
| Views bound by `View_ApplyPropertyBindings` | `Ui32` (destination 0x15) and `BMap` (destinations 0x1a to 0x1e) resources fetched from the bound service | when the view is bound again |

`UI_ApplyInstanceResources` reads `VLyt`, `VSlt` and `VCvs` into temporary lists each time a layout is displayed. `UI_CreateTemplateFromResource` copies the `TMLT` block, and `View_Construct` copies the descriptor's options. TODO: check which type-specific view factories keep a descriptor pointer.

`UI_GetLayoutManager` creates the layout manager on its first call and needs the UI objects for it. Code that runs before the UI exists, such as the start of an extension, reads through NULL there. `LayoutManager_Instance` is 0 until then.

The layout manager (`UI_GetLayoutManager`) keeps the ids of the last displayed screen and layout in `LayoutManager_screen` and `LayoutManager_layout`. When the next layout is displayed, `UI_DisplayPreparedLayout` and `ResourceScreen_ShowLayout` rebuild a temporary layout from `LayoutManager_layout`, rereading its `SLyt` and `SSin` by id. `UI_ApplyLinkedViewResources` reapplies that layout's and screen's `VLyt`, `VSlt` and `VCvs` to the linked views when a list has slid out. A missing or empty `SLyt` makes `UI_LoadLayoutInstances` abort. A screen's `SLst`, `SLyt` and `SSin` overrides can therefore be replaced or removed only after its controllers are destroyed and another layout has been displayed.

### Lent menu rows

The menu registry maps a row id to its row data. `MenuItems_RegisterAll` fills it once, from `UITask_Main`, and `MenuItems_RegisterResourceType` is its only writer. Rows lent while it loads the ROM `ITEM` tables are registered by pointer, and no entry is ever removed. `MenuItem_SetVisible` writes `MenuRow_visible` through that pointer.

List views come from templates built once at UI start. A list view's `MenuList` loads its default table when the template is built. After that, `MenuList_SetItemTable` (called for a `ViewBinding_ItemTable` block in `UI_ApplyInstanceResources`) builds a new block list only if the table id differs from the one it holds. Opening Main, Music, Extras or Settings reloads the table, and reruns an `AppendBorrowedBlock` hook, only if that list view last showed a different table. Closing a screen releases nothing. TODO: trace which screens share a list template.

A freed lent row can still be read through:
- the menu registry, if the row was lent while `MenuItems_RegisterAll` ran: `MenuItem_SetVisible` for its id writes into it;
- every list view whose `MenuList_item_blocks` still holds the table: `MenuList_RebuildVisibleItems`, `MenuList_GetRowProperty` and `MenuList_QueryProperty` read it, and `MenuList_HandleNotification` rebuilds such a list on a `Property_ItemChanged` for one of its items, on screen or not.

Replacing or removing an `ITEM` override has the same effect: a list view holding that table id keeps pointers into the freed copy, and binding the same id again does not reload it.

The text row model (`TextMenuRow_Initialize`) that `MenuList_GetRowProperty` asks keeps, for the last row with `MenuRow_title_from_model` set that it answered, the row pointer and a block list from `Source_LoadDescriptors` over the row's `MenuRow_title` source, whose blocks point into the `SORC` resource's bytes. It reuses the list while the row pointer matches, and aborts in `Runtime_Abort` when the service id it reads there is unknown. `ResourceBank_SetResource` on an existing override frees the copy and allocates a new one, so replacing or removing a `SORC` override while its row stays in place leaves that list on freed memory.

### Context menu rows

`ContextMenuItems_Append` stores the action pointer without copying the string. The stock builders keep the item vector on the stack. `UI_ShowContextMenuItems` copies the 12-byte items, pointers included, into `ContextMenuModel_items` of the context-menu model, a singleton that is never destroyed. `ContextMenuController_DispatchAction` reads the action string from there when a row is chosen. The pointers stay until the next `UI_ShowContextMenuItems` replaces the vector.

The menu is `RES_ContextMenu_Screen` with `RES_ContextMenu_Layout`. Its list shows `RES_ContextMenu_Items`, one `MenuRowStyle_Text` row (`RES_ContextMenu_Item`) with source `Service_ContextMenu`, the context-menu model. `ContextMenuModel_GetProperty` (site `ContextMenuModel_Property_slot`) answers `Property_Count` with the item count, and `ContextMenuModel_GetIndexedProperty` (site `ContextMenuModel_IndexedProperty_slot`) answers `Property_String` per row with the text of the `Str ` resource whose id is `ContextMenuItem_item`. The list was seen asking for nothing else (no `Property_Layout`, `Property_LayoutSet` or `Property_Bitmap`), so no row can show a chevron, checkmark or other style. Every context menu shares this row.

`ContextMenuItem_flags` is not drawn. When a row with nonzero flags is chosen, `ContextMenuController_DispatchAction` stores its item id in `ContextMenuModel_remembered_item`. `UI_ShowContextMenuItems` looks that id up in the next item vector to choose the starting row. TODO: check the effect on screen. `NowPlaying_BuildAndShowContextualMenu` writes `ContextMenuModel_remembered_item` itself for the current audiobook speed. Cancel passes 0.

`ContextMenuModel_SetItems` replaces the item vector and restores a remembered item when the vector has no explicit selection. `ContextMenuModel_GetRememberedIndex` finds the remembered item in that vector, or returns zero. Before creating the controller, `UI_ShowContextMenuItems` calls `UI_SetScreenState(manager, screen, 0, 0, remembered_index, 0)`, which stores four words under the screen id and copies them into the layout manager's current state. TODO: establish the other three words.

The context layout binds `RES_StatusBarWhite_Text` to the media-list title, independent of the context-menu model, so `UI_ShowContextMenuItems` from another controller still shows the media-list title. A custom layout can bind that view to its own title source. Its `SEVT` must keep the stock `HandleMenuSelection` binding and the Menu and `controller.PopContextualMenu` pop actions.

### Item a context menu was opened on

Every media list controller opens its menu through `MediaListController_HandleShowContextualMenu`, reached from `MediaListController_DispatchAction` and `NestedPlaylists_DispatchAction` for `HandleShowContextualMenu`. It reads the highlighted visible row from `SelectionModel_current_index_method`, maps it to a model row with `MediaListController_map_visible_row_method` and calls `MediaListController_show_context_menu_method(controller, model_row)`. A visible row of -1 opens nothing. A model row of -1 is a leading row such as All Albums or All Songs; Artists and Albums still open their menu for it.

`MediaListController_HandleShowContextualMenu` is the only caller of `MediaListController_show_context_menu_method` on list controllers; the builders are referenced only from vtables. A hook on every list menu goes at site `MediaListController_HandleShowContextualMenu_entry`, whose first two instructions are `stmdb sp!,{r4,lr}` and `mov r4,r0`. Songs, Artists and Albums menus were seen passing through it on the UI task. The mapping skips leading non-item rows: `MediaListController_MapVisibleRow` subtracts one when either of two flags of the shared list selection is set, and `NestedPlaylists_MapVisibleRow` maps through the list selection, then subtracts one or two depending on the playlist kind.

The builders read the row before `UI_ShowContextMenuItems` pushes the menu, and the menu's actions use what was saved then:

| Controller | Builder | Saved | Item |
|---|---|---|---|
| Songs | `SongList_BuildAndShowContextualMenu` | visible row in `SongListController_context_row` | `SongModel_get_item_method(item, model, model_row)` |
| Nested and video playlists | `NestedPlaylists_BuildAndShowContextualMenu` | visible row in `NestedPlaylistsController_context_row` | same, only when the row is a track |
| Genius | `Genius_BuildAndShowContextualMenu` | visible row in `GeniusController_context_row` | `Genius_GetItem(genius, Genius_MapVisibleRow(genius, model_row), item)` |
| Artists, Albums | `ArtistsController_ShowContextMenu`, `AlbumsController_ShowContextMenu` | nothing | the model row of the browser model |
| Now Playing | `NowPlaying_BuildAndShowContextualMenu` | nothing | `MediaPlayer_current_item_method(player, item)` |

The model is `LibraryModelRef_Get(controller + MediaListController_model)`. Stock code copies the reference with `LibraryModelRef_InitCopy` and releases it after use; a plain `LibraryModelRef_Get` does not change the count. A saved visible row is not a model row: the Genius Browse Artist handler maps it again, the Songs one uses it unmapped.

A `MediaItem` is `MediaItem_bytes` long. Initialise one with `MediaItem_InitFromRecord(item, NULL, 0)` before a getter fills it. `MediaItem_Destroy` is empty and the item holds no reference on its record, so a stack item needs no release. `MediaItem_record` is null for an empty item.

`MediaPlayer_current_item_method` is `MediaPlayer_GetCurrentItem`, which calls `MediaPlayer_item_at_index_method` (`MediaPlayer_GetItemAtIndex`) with `MediaPlayer_current_index`. It returns 0 and leaves the item unchanged without a playback list. Neither takes `MediaPlayer_mutex`, and the stock Now Playing menu reads the current item without it. `MediaPlayer_mutex` is set up with `Mutex_Init` and guards the player's own state changes.

### Leaving a context menu for a screen

`ContextMenuController_DispatchAction` takes the chosen action from the context-menu model. For `HandleViewAlbum`, `HandleViewArtist`, `HandleViewCompilation` or `HandleStartGenius` it sets `LayoutManager_saved_transition` to `Transition_Hidden`. The four tests are `String_CompareCString` calls; the last, `HandleStartGenius`, is site `ContextMenu_ScreenActionCompare_call`, and a 0 from it also selects the hidden transition. The menu then pops itself (`ScreenController_pop_self_method` with 0x10) and forwards the action to the controller underneath. With the hidden transition the pop displays nothing, so the list does not flash between the menu and the pushed screen. An action that pushes nothing has to show the list's layout again itself.

A list or Now Playing controller keeps the id of its current layout and an embedded screen definition, whose `ScreenDefinition_layout_cache` holds its prepared layouts:

| Controller | Layout id | Screen definition |
|---|---|---|
| Songs | `SongListScreenController_layout` | `SongListScreenController_screen_definition` |
| Genius | `GeniusScreenController_layout` | `GeniusScreenController_screen_definition` |
| Nested and video playlists | `NestedPlaylistsScreenController_layout` | `NestedPlaylistsScreenController_screen_definition` |
| Artists | `ArtistsScreenController_layout` | `ArtistsScreenController_screen_definition` |
| Albums | `AlbumsScreenController_layout` | `AlbumsScreenController_screen_definition` |
| Now Playing | `MusicNowPlayingScreenController_layout` | `MusicNowPlayingScreenController_screen_definition` |

Their `ScreenController_switch_layout_method` looks the id up with `ScreenDefinition_GetOrInsertLayout(definition, id)` and stores the id after the transition. `ScreenDefinition_GetOrInsertLayout(definition, layout)` followed by `UI_DisplayPreparedLayout(UI_GetLayoutManager(), layout)` shows the current layout again. `ScreenController_SwitchLayoutDefault` (a bare return) is the slot of controllers without layouts. The layout fields of Songs, Artists and Now Playing were seen holding `0x0dad....` resource ids.

### Keeping a MediaItem

A `MediaItem` holds plain pointers: `MediaItem_entry`, `MediaItem_record`, the browser in `MediaItem_browser`, and the browser's track-data generation at copy time in `MediaItem_generation`. Nothing is reference counted; `MediaItem_Assign` copies the fields after the vtable word. `MediaItem_IsValid` accepts an item that has an entry without further checks. Otherwise it reads the record's header and compares `MediaItem_generation` with the browser's current one, so a record freed by a library reload is read before the generation test. The library reloads only after disk mode, and `App_ExitDiskMode` then pops to the main menu (see usb.md), so a pushed screen does not survive a reload.

### Reusing ids

State keyed by id that outlives an override:
- `ResourceNameMap`: a name keeps its id. Only `ResourceName_GetId` and the start-up code that fills the map use it, and nothing removes a name.
- The menu registry: entries keyed by row id, never removed.
- List views: `MenuList_SetItemTable` compares only the table id.
- Templates: one per `View` id, built once at UI start.
- `LayoutManager_screen` and `LayoutManager_layout`: the last displayed screen and layout.

Layout event tables belong to the prepared layout and go away with its screen definition. TODO: examine id-keyed state in the Settings model.

## Screen resources

| Type | Keyed by | Content |
|---|---|---|
| `Resource_SCST` | screen id | controller class name, NUL-terminated |
| `Resource_SLst` | screen id | blocks; word 0 of each is a layout id (the first is the default layout) |
| `Resource_SLyt` | layout id | blocks; word 0 of each is an `SSin` id |
| `Resource_SSin` | instance list id | blocks: `SsinInstance_view_bindings` (a `VCvs` id), `SsinInstance_template`, `SsinInstance_layout_events_id` (the id of the instance's `VLyt` and `TEVT`), `SsinInstance_flags` |
| `Resource_VCvs` | instance id | blocks whose kind is a view id, each holding option blocks; a `Resource_SORC` option is a 32-bit source id. Kind `ViewBinding_ItemTable` binds a list to an `ITEM` table at `ItemTableBinding_item_table` |
| `Resource_VCrv` | instance id (the `VCvs` id) | one block of four edge constraints (`ViewDescriptor` frame layout) that `UI_ApplyInstanceResources` applies to the template's container in the `VCvs` pass; a block of another size aborts. Without it the template keeps its own frame |
| `Resource_View` | template id | view descriptors, one block per view, kind = view type |
| `Resource_TMLT` | template id | template parameters, copied unchanged when a template is cloned |
| `Resource_VLyt` | view layout id | `ViewLayout_title` is the title source |
| `Resource_SORC` | source id | one `SORC` block of `SourceBinding_service`, `SourceBinding_property` and `SourceBinding_destination` |

A literal-string source is a `Resource_String` resource (UTF-8, NUL-terminated) bound with service `Service_String`, property = string id, destination `SourceDestination_Title`. Settings model rows use service `Service_Settings` with the property id.

A view descriptor starts with a 12-word frame, then `ViewDescriptor_id` and `ViewDescriptor_type`. Type-specific fields start at `ViewDescriptor_options_bytes`. A text view (`TextView_CreateFromDescriptor`) holds a `SORC` id at `TextViewDescriptor_source`, a `FONT` id at `TextViewDescriptor_font` and a `COLR` id at `TextViewDescriptor_color`. `TextViewDescriptor_align` places the text horizontally and `TextViewDescriptor_vertical_align` vertically. Wrapped text (`TextViewDescriptorFlags_Wrapped`) is measured whole before every draw unless its vertical value is `TextVerticalAlign_Top`. A long text that starts at the top is cheaper to draw with that value. The view binds the source entry with destination 1 to whatever service it names, once, when the template is built; afterwards it changes only when its model notifies it or a `VCvs` binding is reapplied.

The frame holds four edge constraints of three words each (offset, reference view id, mode byte), in the order left, top, bottom, right (`View_InitOptionsFromDescriptor`, resolved by `View_ResolveBounds`). The top edge's words are `ViewDescriptor_top_offset`, `ViewDescriptor_top_reference_view` and `ViewDescriptor_top_anchor_mode`. A mode from `AnchorMode_Top` to `AnchorMode_Right` places the edge at that edge of the reference view plus the offset, so a Legal paragraph with `AnchorMode_Bottom` sits below the previous one. `View_DecodeEdgeConstraint` turns each edge into the runtime triple in `View_constraints`. `AnchorMode_Parent` uses the same edge of the parent; `AnchorMode_Width` and `AnchorMode_Height` place a right or bottom edge at the opposite edge plus the offset, and a left or top edge at the opposite edge minus the offset. `AnchorMode_ContentWidth` and `AnchorMode_ContentHeight` set `ViewFlags_SizeToContent`, so a bitmap view takes its bitmap's size (`BitmapView_SizeToBitmap`). `AnchorMode_CenterX` and `AnchorMode_CenterY` set `ViewFlags_CenterInParent` (`View_CenterInParent`). The fast-scroll box `RES_QuickScroll_Background` uses those four, so it is as large as its bitmap and centred; `RES_QuickScroll_123` and `RES_QuickScroll_Text` anchor to its edges. The `VCvs` pass of `UI_ApplyInstanceResources` reads bits 16 to 23 of `SsinInstance_flags`: nonzero (the stock Legal page) makes the template's bottom edge follow its content, so the page can be taller than the screen; zero (the status bar) makes it follow the parent.

Navigator action names resolve through `ResourceName_GetId`, which looks the C++ string up in the global name map (`ResourceNames_FindOrInsertSlot`); an unknown name maps to 0.

## Events

Event tables are resources of type `Resource_TEVT` (template), `Resource_SEVT` (layout) and `Resource_CEVT` (screen controller): a count followed by events. An event is the name, the byte `'1'`, the handler, a 32-bit has-action flag and, if set, the action and its arguments. Strings are a 32-bit length followed by UTF-8. Words are unaligned, so a writer stores them bytewise.

The stock Settings rows bind `list.pid.<row id>.chosen` and `delayedselected` in the `CEVT` of `RES_SettingsMenu_Main_Screen`; the layout's `SEVT` carries only named controller events. For a binding without an action, the screen controller's action slot receives the handler string: first with `ActionSupportQuery` (nonzero means supported), then with an object pointer as argument.

`UI_LoadLayoutEventTables` reads a `Resource_TEVT` for every instance, keyed by `SsinInstance_layout_events_id`, then the layout's `SEVT`, then the controller's `CEVT`. A missing table calls `Runtime_Abort`, so a cloned instance with a new id needs a `TEVT` stored under it (a stock one can be copied). `UI_GetLayoutEventTable` loads a layout's tables once through site `UI_LoadLayoutEvents_call`. A hook there can call the original, then read more event streams into `Layout_events` with `UIEventMap_ReadStream` to add bindings at run time. The stream is a `StringInputStream_bytes` object, initialised with `StringInputStream_Init` from a `CppString_bytes` string in `StringInputStream_ResourceMode` and destroyed with `StringInputStream_Destroy(stream, StringInputStream_DestroyComplete, NULL)`, which does not free the storage. `UI_LoadLayoutEventTables` reads its own tables the same way.

An event table is a `UIEventMap` that owns its rows. `UI_LoadLayoutEventTables` reads each table into a map on its stack, copies it into `Layout_events` with `UIEventMap_Merge` and destroys the first map. A controller gets its own copy through `UIEventMap_Assign`. All 126 places that take a table from `UI_GetLayoutEventTable` then call `UI_ClearLayoutEventTables`, so no stock code reads `Layout_events` after the copy. A replacement of either function can take the rows out of the source. Whole maps are swapped by exchanging everything from `UIEventMap_blocks` to `UIEventMap_count`, because the nodes belong to the blocks. Between two filled maps only the bindings can move.

## Views

`UI_RegisterViewFactory` maps a view type (`ViewDescriptor_type`) to `create(owner, parent, event_target, descriptor)`. A custom view fills `View_options_bytes` of options with `View_InitOptionsFromDescriptor`, allocates `View_bytes`, calls `View_Construct` and installs its own vtable: a copy of `View_vtable` (`View_vtable_bytes`, the last four slots null) with `View_draw_method` replaced. `View_destroy_method` is the deleting destructor. Stock factories allocate with `Runtime_OperatorNew` and return the new view. The factory map is keyed by view type with no fixed size. The first registration for a type wins, so built-in types cannot be replaced. `UITask_Main` registers the built-in types (`UI_RegisterBuiltinViewFactories`) before `UI_InitResourceProviders`. A type used by a template must be registered before `UI_InitializeViewTemplates` builds it.

### Drawing

`View_DrawClipped` calls `View_draw_method` as `draw(view, draw_argument, clip)`, `clip` being the part to redraw. The base method, `View_Draw`, draws the frame of the view (`View_DrawFrame`), then `View_DrawBackgroundAndBorder(view)`. No graphics context is passed in. A draw method initialises `GraphicsContext_bytes` with `GraphicsContext_ConstructDefault`, then `View_BindGraphicsContext` attaches the window bitmap, puts the origin at the view's top-left and clips to the visible part. `View_GetLocalContentRect` gives the drawable area in those local coordinates. Rects are `{top, left, bottom, right}`. `View_bounds` is in screen coordinates for every view, not parent-relative; the window origin is subtracted only when drawing. The context needs no release (its destructor does nothing). A replacement draw method can call `View_Draw` first to keep the stock background.

A text view draws through `TextView_DrawString`, which takes the view's graphics context (`TextView_context`) and UTF-8 text (`TextView_text` for plain text views). [text.md](text.md) lists the texts that do not pass it, and says how characters, line breaks and right-to-left text work. It calls `TextView_DrawTextWithColor` (site `TextView_DrawTextWithColor_call`) or, for wrapped text, `TextView_DrawTextLayout` (site `TextView_DrawTextLayout_call`). Both callees take later arguments on the stack, so hook site `TextView_DrawString_entry` instead. The context carries `GraphicsContext_color` and the clip `GraphicsContext_clip_top`, `GraphicsContext_clip_left`, `GraphicsContext_clip_bottom` and `GraphicsContext_clip_right` in screen coordinates. A view's children are at `View_children` (`View_child_count`, `View_child_items`). `Navigator_Get` returns the navigator, with the top controller at `Navigator_top_controller`.

`FONT` resources are three words: `FontResource_family` (an `FSTR` id naming the family), `FontResource_size` in firmware units and `FontResource_style` (1 for bold). `Font_Construct(font, family, size, style)` turns them into a two-word handle that `GraphicsContext_SetFont` copies to `GraphicsContext_font`. Stock text uses Helvetica: status-bar titles and the preview detail line use `RES_Font_BoldSmall`, the preview caption and the Brightness value `RES_Font_Bold`, and the Legal paragraphs `RES_Font_RegularSmall`. A live text view's handle is at `TextView_context` plus `GraphicsContext_font`. TODO: trace which font list rows use.

To draw a string: set a font with `Font_Construct` (the family is a C string such as "Helvetica"; an unknown family gives a zero handle) and `GraphicsContext_SetFont`, set the colour, call `GraphicsContext_SetDrawMode(context, GraphicsDrawMode_Text)` as `TextView_DrawTextWithColor` does, then `GraphicsContext_SetTextPen(context, x, baseline)` and `GraphicsContext_DrawUtf8(context, text)`. The pen y is the baseline; `GraphicsContext_DrawUtf8` subtracts the ascent itself. A fresh context's mode draws no text; drawing with `GraphicsDrawMode_Text` was seen.

`GraphicsContext_CopyRect(context, source, source_rect, rect, alpha, flags)` copies from a context with a bitmap attached into `rect`, offset by both contexts' origins (`GraphicsContext_origin_x`, `GraphicsContext_origin_y`) and clipped to the destination clip (`GraphicsContext_clip_top` to `GraphicsContext_clip_right`). To draw a `BMap`, build the source with `GraphicsContext_InitFromBitmapResource(context, bitmap, resource)`, `bitmap` being `Bitmap_bytes` of storage set up by `Bitmap_Construct`. `BitmapView_Draw` uses alpha 0xff and flags 0. Both can live on the stack. Afterwards call `Bitmap_Destroy`, the non-deleting destructor, which frees pixels only when `Bitmap_owns_pixels` is set (never for a resource-backed bitmap) and tears down an embedded member. `GraphicsContext_Destroy` does nothing.

A selected row or title that is too long scrolls in a `MarqueeTextView`. `MarqueeTextView_Draw` calls `GraphicsContext_SetColor(view + TextView_context, rgba)` (site `MarqueeTextView_DrawColor_call`, view in r4), then copies a pre-rendered bitmap with `GraphicsContext_CopyRect`, so no text passes through these calls. The text is the UTF-8 string at `TextView_text`, which on Now Playing holds the full song title (seen).

Stock views set colours with `GraphicsContext_SetColor(context, rgba)` at these sites, view in r4:

| Site | Colour |
|---|---|
| `BitmapView_DrawColor_call` | paletted bitmaps (`BitmapView_color`) |
| `OptionBarView_DrawColor_call` | segment labels (`OptionBarView_label_color`, `OptionBarView_selected_label_color`) |
| `CalendarView_DrawColor_call` | weekday header (`CalendarView_header_color`) |
| `CalendarDayCell_DrawColor_call` | day number (`CalendarDayCell_day_color`) |

`KeyboardView_DrawColor_call` has the view in r5 and picks `KeyboardView_letter_color` or `KeyboardView_selected_letter_color`. Highlighted text views pass `Palette_White`; a view is highlighted when `ViewFlags_Highlighted` is set in `View_flags`. Bitmap copies go through `GraphicsContext_CopyRect` with the bitmap context in r1: `BitmapView_Blit_call` and `BitmapView_TileBlit_call`, the row icon's `MenuRowBitmapView_Blit_call` and `MenuRowBitmapView_TileBlit_call`, and the day cell's `CalendarDayCell_TopMarkerBlit_call` and `CalendarDayCell_BottomMarkerBlit_call`.

The list selection bar is rendered once into `SelectionGradient_Bitmap` and copied on every row draw. `View_DrawBackgroundAndBorder` re-renders it when the bar bounds differ from the bitmap's `Bitmap_bounds`. `SelectionBar_StyleBranch_word` is a `beq` on a byte set at run time; stock falls through and renders from immediates: a `SelectionBarColor_TopLine` line, a gradient from `SelectionBarColor_GradientStart` to `SelectionBarColor_GradientEnd` and a `SelectionBarColor_BottomLine` line. The branch target blends `SelectionBar_RamGradientStart` to `SelectionBar_RamGradientEnd` from top to bottom. It reaches both words through `SelectionBar_Gradient_literal`. It draws the top line in the colour `SelectionBar_TopLine_literal` points at. In stock that is `SelectionBar_RamGradientEnd`. A theme that wants RAM colours forces the branch and patches those literals.

The controls at the bottom of Now Playing are one template per mode, and the layout of the mode shows its template:

| Mode | Template | Views |
|---|---|---|
| playing | `RES_NowPlaying_White_Progress_Template` | `RES_NowPlaying_White_Progress_View`, `RES_NowPlaying_White_Progress_TimeElapsed_View`, `RES_NowPlaying_White_Progress_TimeRemaining_View` |
| scrubbing | `RES_NowPlaying_White_Scrub_Template` | `RES_NowPlaying_White_Scrub_View`, `RES_NowPlaying_White_Scrub_TimeElapsed_View`, `RES_NowPlaying_White_Scrub_TimeRemaining_View` |
| volume | `RES_NowPlaying_White_Volume_Template` | `RES_NowPlaying_White_Volume_ProgressView`, `RES_NowPlaying_White_VolumeLeft_ImageView`, `RES_NowPlaying_White_VolumeRight_ImageView` |
| rating | `RES_NowPlaying_Rating_Template` | `RES_NowPlaying_Rating_Star_View` |
| Genius | `RES_NowPlaying_Genius_Template` | `RES_GeniusSlider_Text`, `RES_GeniusSlider_Slider_View` |
| shuffle | `RES_NowPlaying_ShuffleSelector_Template` | `RES_ShuffleSlider_Option_View`, `RES_ShuffleSlider_Icon_View` |

A template is shown and hidden through `TemplateView_SetShown_slot`. The slot serves each `TemplateView` of every screen, so a hook compares `View_id` first. In an option bar, `OptionBarView_Draw_Well_call` draws the well and `OptionBarView_Draw_Thumb_call` the thumb of the selected segment.

Select steps through the modes: playing, scrubbing, Genius, rating (seen), then shuffle. `NowPlaying_HandleSelectScrub` shows Genius for a song with a nonzero `MediaRecord_genius_id` while `Genius_enabled` is set. The other songs go straight to rating. Both can be set in RAM on a library without Genius data: `Genius_enabled` in `Genius_Instance`, and the id in the record of `NowPlayingModel_current_item` (seen).

`GeniusSliderView_Draw` draws the slider in five calls: `GeniusSliderView_Draw_Well_call`, the label, `GeniusSliderView_Draw_Fill_call`, `GeniusSliderView_Draw_Icon_call` and `GeniusSliderView_Draw_Knob_call`.

The rating view is a `StarView`. Its bounds are 130 × 26 pixels at 95,200. Both pictures are 22 × 26, so the row of five fills the height and leaves 10 pixels on each side. A star covers all 26 rows. A dot covers rows 9 to 14 of its picture. `StarView_Draw` stands the pictures on the bottom edge, so in taller bounds the row sits at the bottom.

The templates are built at UI start and keep their addresses while Now Playing opens and closes (seen). `UI_FindTemplateView(owner, RES_NowPlaying_White_Progress_Template)` finds one at any time, with `owner` from `LayoutManager_template_owner`. `View_FindViewById` finds a view in it. The navigator's `Navigator_has_screen_method` with `RES_NowPlaying_Screen` answers whether Now Playing is on the stack. `LayoutManager_screen` is the screen that is shown.

Each view in these templates exists twice with the same id: the view and a hidden one that shows the old content during a slide. Each is the `View_linked_view_method` view of the other (seen in memory). Code that moves a view moves its linked view too.

The GL album art view draws through `GLAlbumArtView_Draw_slot`. With an animation it calls `GLAlbumArtAnimation_RenderCover`, which is `ArtworkRenderer_Draw` (`AlbumArt_RendererDraw_call`) followed by `CoverFlowEdges_SmoothCenter` (`AlbumArt_EdgeLines_call`) over the pixel buffer from `GameGraphics_GetCurrentPixelBuffer`. The cover stays on display layer 1 while the controls below it change.

Each control that slides has a window of its own (`UI_SlideChildrenIn`, `UI_SlideChildrenOut`). `Window_SetOrigin` invalidates the old place of that window in its parent window, and `Window_Present` the new one. The cover view draws into the parent window and covers the whole screen, so `GLAlbumArtView_Draw` runs on every tick of the slide (seen for the song position, rating and shuffle controls). It ignores its clip and renders the whole cover. The windows already have their place for that tick. `View_window` of a control is its sliding window, with the place in `Window_origin_x` and `Window_origin_y`. At the end the window is deleted, a control that left is hidden, and the cover is drawn in that tick too. A picture that `AlbumArt_EdgeLines_call` adds to the cover can follow the controls this way.

A settled screen draws the cover again only when something in that window changes. `View_InvalidateRect` on the album art view gives one new drawing in the next compositing.

`UI_GL` holds the surface and the context of the album art view and Cover Flow. They are made once at start. The surface has two pictures. `eglSwapBuffers` hands over the drawn one and changes `GameSurface_pixels` to the other, which holds the picture before. So the pointer from `GameGraphics_GetCurrentPixelBuffer` is valid until the end of the draw. A game makes its own context current while it runs.

While Now Playing slides in, the cover is copied into its window with `GLAlbumArtView_composite_copy`. After the slide `GLAlbumArtView_UseOwnLayer` runs, and the cover is drawn and handed over in the same tick (seen).

The Now Playing model serves the status bar's play-state icon as `Property_Bitmap` properties `Property_PlayStateWhite`, `Property_PlayStateBlack` and `Property_PlayStateTVOut`. `Model_Notify` with type `Property_Drawable` redraws them. See [Title bar](#title-bar).

Cover Flow draws a frame in `CoverFlowView_RenderFrame` while `CoverFlowView_redraw` is set. It clears the picture and the depth buffer, calls `CoverFlowList_Draw` (`CoverFlowView_DrawList_call`) and presents with `eglSwapBuffers`. A replacement of that call can draw before the covers. Whether the covers use the depth test is unverified. Covers at rest get no new frames. `CoverFlowView_Draw` calls `CoverFlowView_RenderFrame` once per draw of the view and renders the whole picture for any clip. Drawing two changed areas of the view one by one therefore renders two pictures while the covers move. `CoverFlowView_vtable` identifies the view. The list draws the middle cover first, then the left side and the right side, each from the middle outwards. `CoverFlowCover_place` is 0 for the middle cover and negative on the left, and `CoverFlowCover_next` leads to the right.

The wheel reaches Cover Flow as the action `HandleFlowWheel`, which runs `CoverFlowController_HandleWheel`. It passes speed 0, so one cover takes 4 of the 96 wheel positions at any speed. `CoverFlowController_Scroll` takes any number of rows and stops at the first and the last album. A replacement of `CoverFlowController_HandleWheel_ConsumeMotion_call` returns the number of covers to move and has the event in r4 and the controller in r5.

The rows come from `MediaBrowser_BuildMergedAlbums`: the albums by artist, then the compilations by album, then one row for songs without an album. `MediaBrowser_ReadAlbumJumpLabel` answers for the compilations alone after that call. The text of `AlbumGroup_display_artist` through `QuickScroll_ClassifyLabel` gives the first letter of the artist's name, T for "The Beatles".

The firmware's own sort compares the whole artist name, "The" included. A sort order in the iTunesDB (MHOD 52) replaces that sort, and its letters (MHOD 53) become `MediaBrowser_artist_jump`. "The Beatles" stands under B when the computer sorted it there. `MediaBrowser_ReadArtistJumpLabel` gives the computer's letter for an artist row of `MediaBrowser_BuildArtists`. `SongText_CompareUtf16` finds the artist row for an album: compare the text of `ArtistGroup_display_token` with that of `AlbumGroup_display_artist`. This lookup is unverified on a running iPod.

The reflection is a picture made with each cover picture by `ArtworkReflection_GenerateRGB565`. It fades to white, because both GL views set `ArtworkReflection_FadeToWhite`. On a coloured background the reflection ends in white.

`ArtworkRenderer_Draw` draws the tilted cover (`ArtworkRenderer_Draw_Cover_call`) and its reflection (`ArtworkRenderer_Draw_Reflection_call`) with `GLQuadMesh_Draw`. The mesh is a `GLQuadMesh`, and its point, colour and texture coordinate lists are `GLVertexArray` records. A replacement can draw a cover of several quads with one mesh, because `GL_Quads` takes four points per quad. The mesh then needs its own texture coordinate list with one entry per point. Both meshes of every renderer share `ArtworkRenderer_TextureCoordinates`, so a replacement has to leave that record alone and put the mesh's own pointer back after the draw.

The position and the angles of a cover are `AnimationNode` pointers in its renderer: `ArtworkRenderer_x`, `ArtworkRenderer_y`, `ArtworkRenderer_z`, `ArtworkRenderer_angle_x`, `ArtworkRenderer_angle_y` and `ArtworkRenderer_angle_z`. `AnimationNode_value` holds the current value in 16.16, also while the cover moves. In Cover Flow each node is an `AnimationBlend`, and `AnimationManager_Update` computes it once per tick.

In Now Playing the cover stays in one place. `GLAlbumArtAnimation_Start` binds its position and angle to blends that end after 1 ms. The first drawn frame has the end values (seen): x -43, y -10, z 72.5 and `angle_y` 171 degrees. They are the same in every screen with a `GLAlbumArtView`, so the fixed lines of `CoverFlowEdges_SmoothCenter` fit each of them. The textures use `GL_LINEAR`. In Cover Flow only covers in state 6 or 7 use it.

A Cover Flow cover moves with an ease-out node (`AnimationEaseOut_Update`):

| Movement | Function | Time | Exponent |
|---|---|---|---|
| Cover Flow opens | `CoverFlowCover_InitializeAnimation` | 1000 ms, later by 100 ms per place | `CoverFlow_EaseExponent`, 5.0 |
| scroll step | `CoverFlowCover_Retarget` | 1000 ms | `CoverFlow_EaseExponent` |
| cover added at an end of the list | `CoverFlowCover_InitializeBeside` | 1000 ms from the start of its neighbour | `CoverFlow_EaseExponent` |
| turn to the back | `CoverFlowCover_TurnToBack` | 500 ms | `CoverFlow_EaseExponent` |
| turn to the front | `CoverFlowCover_TurnToFront` | 1000 ms | `CoverFlow_EaseExponent` |
| middle cover to Now Playing | `CoverFlowCover_MoveBackToNowPlaying`, `CoverFlowCover_MoveToNowPlaying` | 500 ms | `CoverFlow_CenterEaseExponent`, 2.0 |

A cover holds three sets of six nodes: `CoverFlowCover_start_nodes`, `CoverFlowCover_end_nodes` and `CoverFlowCover_blends`. `CoverFlowList_Scroll` calls `CoverFlowCover_Retarget` for every cover (`CoverFlowList_Scroll_Retarget_call`). It copies the current values to the start nodes, sets the end nodes for the new place and starts the timer again. The cover stays where it is at that moment and starts a new ease-out curve, which is fastest at its beginning.

In a scroll step the three angles follow `CoverFlowCover_angle_progress`. Its factor is 1.33 for the middle cover, so that cover has turned fully once the ease-out value reaches about 0.75. The position follows `CoverFlowCover_ease_out`. `CoverFlowCover_InitializeBeside` leaves the angles of a new cover on `CoverFlowCover_ease_out`. Its timer runs 1000 ms, whatever `AnimationTimer_duration_ms` of the neighbour is. A replacement that changes the time or the curve of a scroll step has to set both for new covers too. `CoverFlowCover_InitializeBeside_entry` and `CoverFlowList_Scroll_Retarget_call` are the two places.

Screen slides and photo transitions use the same node type and pass `AnimationEaseOut_Update_Power_call` too. A photo slideshow node also has the exponent 5.0. A replacement recognises Cover Flow by the address in `AnimationEase_exponent`. A replacement of `AnimationEaseOut_Update_slot` gets the node in r0.

A turned cover shows its back when `ArtworkRenderer_back_texture` is set and equals the `GLQuadMesh_texture` of the cover mesh. `ArtworkRenderer_Draw` stores the front or back texture there before it draws. The comparison is valid at both draw calls. For the reflection it also uses the cover mesh, because `ArtworkRenderer_back_reflection_texture` can be 0.

A replacement can also change single pixels. `GLContext_BeginDraw` starts a draw, and `GLTile_SelectFunctions` stores the draw's functions in the `GLTile`. After `GLContext_BeginDraw_SelectFunctions_call` a replacement can put its own function into `GLTile_draw_function` and call the stock one from there. The call runs for every triangle and quad draw, so the replacement needs its own check for the draw it wants. It has to save the stock address at each of these draws. The firmware selects the functions again at the next draw. The draw function gets the texture coordinates of the tile's edges as `GLTileVaryings`. `GLTile_DrawNearest` and `GLTile_DrawBilinear` change those values, so a replacement reads them before it calls the stock function. Clearing coverage bits before that call removes pixels. The cover functions write the coverage bytes and can store depth. Pixels that a replacement removes in the draw function keep the new depth.

A replacement can also take over the loop over a row of tiles. `GLTile_FillPolygon` enters it at `GLTile_FillPolygon_Tiles_branch` and continues at `GLTile_FillPolygon_TilesDone`. `GLTile_FillTriangle` has the same three sites. For each tile the stock loop calls a cover function, works out 1/w at the corners with `GLFixed_Invert`, fills `GLTileVaryings` and calls the draw function. With `GLTile_mipmaps` set it also chooses the texture level. A replacement can leave such a row to the stock loop by jumping to `GLTile_FillPolygon_Tiles` or `GLTile_FillTriangle_Tiles`.

Point 0 of the cover has texture coordinate (1, 0), point 1 (0, 0), point 2 (1, 1) and point 3 (0, 1). A point at `p0 + u * (p1 - p0) + v * (p2 - p0)` has (1 - u, v). Points 0, 1 and 2 of a quad decide which way it faces, so every quad keeps their winding. The cover textures are RGB565 without alpha. Soft edges need a mesh with colours that have alpha, and `GLQuadMesh_blend`.

The renderer has two users:

- Cover Flow (`CoverFlow_Template`), for the front of a cover and for its back when it turns over.
- `GLAlbumArtView`, in the first seven layouts of `NowPlaying_Screen`, the first six of `NowPlaying_Screen_Video_TVOut` and all six of `RentalInfo_Screen`.

Menu previews and other templates have neither view. `GLAlbumArtView_Draw` uses the same calls while a layout change composites the view.

`View_InvalidateRect` draws nothing. It takes a rect in `View_bounds` coordinates, clips it to the view and its parent and queues a window invalidation, only when the view is visible and drawing is enabled. It takes no lock, so call it from the UI task (an action handler or UI timer). A full redraw is `View_InvalidateRect(UI_GetRootView(), root + View_bounds)`.

A view bound to a model (`View_model`, `View_property`) is refreshed through `View_refresh_method` when `View_HandleModelNotification` gets an `Event_ModelChange` for its property with the view's own type or `Notify_All`. Descriptor words +0x34 and +0x38 bind a second service and property of type `Property_Visible`, which shows or hides the view. A view whose service is not registered when the template is built stays unbound until a `VCvs` binding sets a source. The Settings service appears to be registered in time: no resource rebinds `RES_Settings_Brightness_Bar`, yet it follows the Settings model (inferred, not traced).

### Layout requests

`View_RequestLayout` marks a view for a new layout. It sets `ViewFlags_LayoutPending`, invalidates `View_bounds` and calls `CompositeView_HandleChildLayoutRequest` on the parent. The parent sets the same flag and invalidates its own bounds. Every container above it gets `ViewFlags_ChildLayoutPending`, and so does the root view.

`RootView_RunLayout` does the layout. `RootView_Composite` calls it on every tick before it looks for dirty windows. The flags alone start the layout.

The invalidation covers the pixels a layout changes:

- `View_SetBounds` invalidates only when `View_CenterInParent` moved the view. Any other move or change of size invalidates nothing.
- `View_InvalidateRect` clips to the current `View_bounds`. After a view shrinks or moves, the area it left lies outside that clip.
- A layout can move siblings whose edges refer to the changed view. Only the invalidation of the container covers them.

The bounds of the container cover all of this when the children lie inside it. This applies to a container without a background or frame too, because its children draw into the same window.

The container needs the invalidation only when a layout changes bounds. A hook that skips it has to invalidate the old and the new rect of every view whose bounds change, through the parent. The layout changes bounds through `View_SetBounds`. `CompositeView_LayoutChildren` passes `invalidate` 0 to it inside a container that got new bounds. `View_OffsetBounds` and vtable +0x6c move views on other paths.

`Window_InvalidateRect` adds the rect to `Window_dirty_rect`. `Window_TakeDirtyRect` hands it to `RootView_Composite`, which redraws that part with `Window_Redraw` and presents the frame. A tick without a dirty rect or `Window_force_present` in any window passes 0 as `present` to `Compositor_PresentLayers`.

### Coordinates, order and windows

All views of a tree share one coordinate system. `View_bounds` of a nested view counts from the same origin as that of its parent. `View_GetWindowBounds` gives the rect inside the view's window.

`CompositeView_DrawClipped` draws a container first and then its children in the order of `View_child_items`. A later child covers an earlier one.

A view draws into the window of its nearest ancestor. `View_CreateWindow` gives it a window of its own. The container then skips the view, and `Window_Present` copies the window at its origin. `View_DeleteWindow` returns the view to the window of its ancestor and invalidates its bounds.

Sliding lists use this. `UI_AnimateSharedInstance` draws both list windows once with `Window_RedrawAndHold` and clears `Window_transparent`. During the slide only the origins of the windows change. The windows are deleted when the slide ends.

### Edges and scaling

Outside the GL covers, stock views draw pictures, filled rects and straight lines.

- `GraphicsContext_CopyRect` copies pixels one to one. It cannot scale or rotate.
- `GraphicsContext_DrawLine` draws without anti-aliasing. `View_DrawBackgroundAndBorder` uses it for horizontal and vertical borders.
- `ListView_DrawRow` draws a small triangle at the right end of the highlighted row when `View_flags` of the list has 0x40000000. It is made of horizontal lines, so its sloped edges have steps of one pixel. No stock list sets the flag, so no stock screen draws the triangle. `ListView_CreateFromDescriptor` gives a list 0x24000001 and the common bits of `View_InitOptionsFromDescriptor`, up to 0xa01. It sets 0x1000000 and clears 0x5 when the descriptor byte at +0x60 is 0. The view classes registered at `0x0813de1c` can also build a list from an option block of type 0x1700, 0x1800, 0x3a00 or 0x6300, and the image contains no such block. `BitmapView_CreateFromDescriptor` sets the same bit on bitmap views, where it selects how the picture is scaled.
- The hands of the analog clock are pictures with smooth edges, one per 3 degrees (`AnalogClockView_DrawHand`). Quarter turns and flips give the other angles.
- The moving pictures beside the menus (`TBitmapShowcaseView`) are windows. They move by whole pixels with `Window_SetOrigin` and fade with the window alpha. `BitmapShowcaseView_BeforeFrame` counts UI ticks and reads no clock. A picture moves one pixel every 4 ticks, fades from tick 180 and gives way to the next at tick 200. At 33 ms per tick that is 6.6 seconds. A longer tick slows the movement down. The pictures stand still in `PowerState_BacklightOff` (`PowerController_showcase_enabled`).
- Each moving picture has two copies, made by `BitmapShowcaseView_CreateStep`. Both are mixed with the neighbouring pixels along the line of movement. One takes a quarter of the neighbour, the other three quarters. The view shows them in turn, and the picture appears to move by half a pixel. `BitmapShowcaseView_LoadNext` picks the angle (`BitmapShowcaseView_angle`).

Photos are scaled by the display controller. The transition converts the picture to YUV 4:2:0, shows it on layer 5 and changes the size with `DisplayLayer_SetRects`. The [video window](display.md#video-window) filters it. `SlideshowLCD_ShowPhoto` starts a slideshow transition on the LCD:

| Transition | Effect | Draw |
|---|---|---|
| 1, 15 | wipe across the screen, with a soft edge of 32 pixels | `0x08113890` |
| 3 | wipe from the centre to both sides, with the same edge | `0x0814df04` |
| 5, 23 | fade through a colour | `0x08103f60` |
| 16 to 19 | slide | `0x081398bc` |
| 20 | a growing rect, unscaled, with a fade | `0x08105334` |
| 21, 22, 24 | zoom with a fade | `0x08125868`, `0x08102d5c`, `0x081d5488` |
| 0 | the old photo stays, then a cut to the new one | `0x08163760` |
| others | cross-fade | `0x08163760` |

The settings screen offers 0, 1, 3, 5, 14, 24 and Random. 15 is the wipe for a step back. 15 to 23 have code for the LCD and no row. `SettingsModel_SetSlideshowTransition(SettingsModel_GetInstance(), kind)` stores any kind. TV out has no code for 16 to 20.

### Transitions between two pictures

The slideshow effects also work for other pictures. All steps run on the UI task.

1. Hide the UI window with `Window_SetHidden(UI_GetCompositorLayer(compositor, 0), 1)`. `compositor` is the pointer at `RootView_compositor` of `UI_GetRootView`. Then call `DisplayLayer_Disable` on layer 0, because its last picture stays in front of layers 1 and 5.
2. Make two surfaces with `DisplaySurface_Create(DisplayLayerFormat_ARGB8888, 240, 320, 320, 2, 0, 0, 0, 0)`. Write the pixels to `DisplaySurface_GetPlane(surface, DisplaySurfacePlane_ARGB8888)`.
3. Build an `AnimationTimer`, two `AnimationConstant_Construct` nodes for the end values, and an `AnimationBlend_Construct` node over them.
4. Build the transition, for example with `CrossFadeTransition_Construct`. Its memory comes from `Runtime_OperatorNew`.
5. Keep its `Animation_id` and pass the transition to `AnimationScheduler_Add`.
6. When the time is over, call `AnimationScheduler_Finish` with the id. This call deletes the transition. It blocks for about 20 ms.
7. Drop both surfaces through their vtable +4. Layer 1 keeps its own reference to the new one.
8. Delete each node before the nodes it reads: the blend first, then the constants and the timer.
9. To return to the UI, call `DisplayLayer_Disable` on layer 1 and `GraniteLayerManager_SetLayerOrder(NULL, 0, 3, 1, 2, 4)`. Show the UI window again and call `GraniteLayerManager_Update`. The next redraw of the UI switches layer 0 on.

A cross fade between two own pictures ran this way on stock 2.0.5 in the emulator. Its opacity reached the display register. The emulator draws layer 5 without that opacity. TODO: see one on an iPod.

Opening a photo from its thumbnail zooms in the same way (`0x081fbbb0`). All transitions keep the picture upright.

### Templates

`UI_InitializeViewTemplates` runs once per template owner at UI start. It enumerates every `Resource_View` with `ResourceBank_FirstResource` and `ResourceBank_NextResource`. For each, `UI_CreateTemplateFromResource` builds a live view tree from its `Resource_TMLT` and stores `TemplateKind_Standard` or `TemplateKind_List` in `TemplateView_kind`. Stock builds nothing later, but `UI_CreateTemplateFromResource` can be called at any time with the owner's `TemplateOwner_context`, a zeroed `ViewOptions` block whose edge offsets copy the `View_bounds` of the owner's `View_parent` (or the owner), and the id of a View resource in place. The result lands in `TemplateOwner_templates`.

On a ROM-backed bank the enumeration walks only the ROM index, so an override-only View gets no template. To add one, hook site `ResourceBank_NextTemplate_call`: call the original and, when it returns NULL, yield the extra View resources one at a time; the hook is called again with the last id it returned. The template builds its child views from the View resource it reloads by id, so each yielded View must also be stored with `ResourceBank_SetResource`, or the template has no children.

`UI_DisplayPreparedLayout` finds each `SSin` instance's template with `UI_ResolveTemplateView`, which tries `UI_FindTemplateView` on the manager's template owner, then searches the root view tree. A new-layout instance without a template is skipped silently. When leaving a layout, it rebuilds the old layout from its resources by id and calls slot 0x130 of the template view for every old instance the new layout does not share, without a NULL check. A layout whose template cannot be resolved then crashes with a data abort at address 0, for example when the idle timeout switches to the Charging screen. An `SSin` instance with template 0 is skipped on display but crashes on leaving, so a clone removes an unwanted instance rather than zeroing its template.

Otherwise `UI_ApplyInstanceResources` applies the instance's `Resource_VLyt`, then the screen's `Resource_VSlt` (keyed by `ScreenDefinition_screen`), then the instance's `Resource_VCvs`. Each block finds a view in the template tree with `View_FindViewById` (`View_find_view_method`; the id is in `View_id`) and passes its options to `View_ApplyPropertyBindings`. Apart from item-table blocks nothing checks the lookup, so a block whose kind is not a view id in the template crashes on NULL. All screens using a template share its views, so bindings set for one screen stay until another rebinds them.

The stock Legal page binds only its title this way; its paragraph text comes from the template's view descriptors.

Settings > Brightness is the slider prototype. Its controller class is `TCSettings_Brightness`, and its template has five image views, a `ViewType_Progress` bar (`RES_Settings_Brightness_Bar`) and a `ViewType_Text` value (`RES_Settings_Brightness_Value_Text`). A progress descriptor holds `ProgressDescriptor_maximum` (100 for Brightness), `ProgressDescriptor_minimum` (also the initial value), a `SORC` id at `ProgressDescriptor_source` and `ProgressDescriptor_style`; `ProgressBar_CreateFromResource` decodes it. `ProgressBar_RefreshFromModel` asks the bound service for `Property_Control`. The provider stores a pointer to a `ControlRange_bytes` record (`ControlRange_value`, `ControlRange_minimum`, `ControlRange_maximum`) in `*out`, and the bar copies the three words. The text asks for `Property_String`. The wheel reaches `BrightnessController_HandleEvent`, which calls `BrightnessController_HandleWheel`. That converts motion to steps with `WheelInput_QuantizeMotion(motion, 16)` and passes them to `SettingsModel_AdjustBrightness`, which clamps the value to 0 to 100 and notifies `Property_Control` for the bar and `Notify_All` for the text.

`ProgressBar_InitOptionsFromDescriptor` picks the bitmaps of a bar from its style. Each cell lists the left cap, the right cap and the middle, or the one bitmap used for all three:

| Style | Empty track | Fill | Thumb |
|---|---|---|---|
| 0 | `RES_NowPlaying_ProgressBar_LeftEndcap_Image`, `_RightEndcap_Image`, `_Growth_Image` | `RES_NowPlaying_ProgressFill_LeftEndcap_Image`, `_RightEndcap_Image`, `_Growth_Image` | none |
| 1 | as 0 | as 0 | `RES_NowPlaying_Scrub_Image` |
| 2 | `RES_NowPlaying_ProgressBar_Inactive_Background_Image` | `RES_NowPlaying_ProgressBar_Inactive_Fill_Image` | none |
| 3 | `RES_NowPlaying_ProgressBar_Active_Background_Image` | `RES_NowPlaying_ProgressBar_Active_Fill_Image` | none |
| 4 | `RES_NowPlaying_ProgressBar_Active_Background_Image` | `RES_NowPlaying_ProgressBar_Active_Background_Image` | `RES_NowPlaying_ProgressBar_Scrub_Image` |
| 5 | `RES_ChargingMode_Image_Empty_CapLeft`, `_CapRight`, `_Middle` | `RES_ChargingMode_Image_Green_CapLeft`, `_CapRight`, `_Middle` | `RES_ChargingMode_Image_Green_Middle_Cap` |
| 7 | `RES_TVOut_Charge_Image_Left`, `_Right`, `_Clear_Middle` | `RES_TVOut_Charge_Image_Left`, `_Right`, `_Set_Middle` | none |
| 8 | no left cap, `RES_TVOut_Duration_RightCap_Image`, `RES_TVOut_Duration_Center_Image` | `RES_TVOut_Duration_White_LeftCap_Image`, `_RightCap_Image`, `_Center_Image` | none |
| 9 | as 8 | as 8 | `RES_TVOut_Duration_Scrub_Image` |
| 10 | `RES_DiskModeImage_Progress_Empty_LeftCap`, `_RightCap`, `_Fill` | `RES_DiskModeImage_Progress_Full_LeftCap`, `_RightCap`, `_Fill` | none |

Style 3 alone has alternate bitmaps, all three `RES_NowPlaying_ProgressBar_Active_Fill_Orange_Image`. Style 6 is a spinner with twelve petals, a view of its own (`DaisyView`, the firmware's `TSilverDaisyView`). `DaisyView_BeforeFrame` moves it on every fifth UI tick, so a turn takes 60 ticks. Styles 8 and 9 are drawn by `ProgressBarStyle8_Draw`, the others by `ProgressBar_Draw`. The thumb is drawn at `ProgressBar_Draw_Thumb_call` and `ProgressBarStyle8_Draw_Thumb_call`, before the markers.

A bar whose style picks a marker bitmap (`ProgressBar_marker_resource`, the chapter mark for styles 2 to 4) also draws markers. The chapters are described in [chapters.md](chapters.md). `ProgressBar_RefreshFromModel` stores the `VMax` count of the bar's property in `ProgressBar_marker_count`, and both draw methods end by calling `ProgressBar_draw_markers_method` (`ProgressBar_DrawMarkers_slot`, `ProgressBarStyle8_DrawMarkers_slot`). `ProgressBar_DrawMarkers` asks the model for `Interface_ResourceService`, then for each index from 1 to count − 1 reads a `Ui32` with `ResourceService_GetIndexedResource`, converts it to a horizontal offset with `ProgressBar_FillWidthForValue` and blits the marker bitmap with its left edge at that offset, cached in a `BitmapCache` at `ProgressBar_marker_cache`, through `BitmapCache_Draw` at `ProgressBar_MarkerBlit_call`, clipped to the bar.

The disk usage bar is a `ViewType_Capacity` view (`RES_Capacity_View`), in `RES_SettingsPreview_Capacity_Template` with style 0 (used and free) and in `RES_About_Capacity_Template` with style 1 (Audio, Video, Photos, Other and free). The style is the descriptor byte at `ViewDescriptor_options_bytes`. It has no source: `CapacityView_Draw` reads `Disk_GetTotalBytes`, `Disk_GetCachedFreeBytes` and the sums of `Library_GetAudioBytes`, `Library_GetVideoBytes`, `Library_GetMusicVideoBytes` and `Library_GetPhotoBytes` in code, then draws each segment from bitmaps `CapacityView_LoadSegments` loads (left cap, one-pixel fill stretched to width, right cap). Style 0 pieces are 13 px high with 9-px caps, style 1 pieces 30 px with 16-px caps; the colours are in the bitmaps. Style 1 has five sets of three consecutive bitmaps (left cap, fill, right cap) starting at `RES_Capacity_Free_Segment` (grey #d2d5d8), `RES_Capacity_Audio_Segment` (blue #5b93d0), `RES_Capacity_Video_Segment` (purple #6e76d2), `RES_Capacity_Photos_Segment` (yellow #e0b038) and `RES_Capacity_Other_Segment` (orange #de894e). The Video segment leaves out music videos, so Other includes them. The fills are `BMapFormat_BGRA8888` with a faint dark edge top and bottom. The About legend is separate: four groups of a swatch image (views 0x0dad0b50, 0x0dad0b53, 0x0dad0b56 and 0x0dad0b58, showing the 12 × 12 `BMapFormat_Indexed8` bitmaps `RES_Capacity_Audio_Swatch_Bitmap` to `RES_Capacity_Other_Swatch_Bitmap` through `Service_String` sources) and two text views, each with its own `SORC`. Free has no swatch. To show other numbers in this style, draw the same pieces on a canvas with `GraphicsContext_CopyRect`.

## Input events

`InputEvent_kind` is `InputEvent_ButtonDown`, `InputEvent_ButtonPressAndHold`, `InputEvent_ButtonLongPressAndHold`, `InputEvent_ButtonDoubleClick`, `InputEvent_ButtonDoubleClickAndHold`, `InputEvent_ButtonTripleClick`, `InputEvent_ButtonUp` or `InputEvent_Wheel`. A held button raises `InputEvent_ButtonDown`, then `InputEvent_ButtonPressAndHold` after half a second (`KeyRepeat_hold_time`) and `InputEvent_ButtonLongPressAndHold` one second later. Its release raises no `InputEvent_ButtonUp`. `KeyRepeatTask_Run` times the hold.

`InputEvent_BuildName`, behind `ScreenController_DispatchNamedEvent`, names the event `<source>.<key>.<kind>`. It finds the key code (bits 16 to 23 of `InputEvent_key`) in a `UIKeyName` table: `UIKeyNames_Button` for the physical keys, and `UIKeyNames_Remote`, `UIKeyNames_Video`, `UIKeyNames_Image`, `UIKeyNames_Audio` and `UIKeyNames_Mikey` for accessory and headset keys (one code space, the `UIKey_` constants). The kind becomes the suffix (`down`, `pressandhold`, `longpressandhold`, `doubleclick`, `doubleclickandhold`, `tripleclick`); kind 7 and every other kind are `up`. For a wheel event, `WheelEvent_DecodeMotion` fills `InputEvent_wheel_delta`. For a button, `ButtonEvent_GetUIKeyCode` returns the key from `InputEvent_key`: `UIKey_Menu`, `UIKey_Center`, `UIKey_Next`, `UIKey_Previous` or `UIKey_Play`.

A screen controller receives events in `ScreenController_event_method` as `handle(controller, event)`; nonzero means handled. The base handlers (`ScreenController_HandleEvent`, and `ResourceScreen_HandleEvent` for resource screens) pass every event except `Notification_ControllerEvent` to `ScreenController_named_event_method` (`ScreenController_DispatchNamedEvent`), which names it (such as `button.menu.up`) and runs the matching `SEVT` and `CEVT` bindings. A timer event for the controller's own timer then goes to the timer slot. A subclass handles its own kinds first and falls back to the base code, which is how `BrightnessController_HandleEvent` takes wheel events on a screen without a list. A hook on the event slot that calls the original for unhandled keys keeps all layout and controller bindings. On a list screen the list view consumes the wheel, and the controller sees only the list's notifications: kind 0x1f, carrying `LstS` and then `LstD` (the `selected` and `delayedselected` events, seen on Settings > EQ). On a screen whose views take no input, as on Brightness, the wheel reaches the controller's event slot.

`UI_EmitControllerEvent` posts `controller.<name>` to a controller's queue. `ScreenController_HandleEvent` hands it to `ScreenController_controller_event_method` (`Controller_DispatchNamedEvent`). That handler drops the event when the controller is not `Navigator_top_controller` at delivery. Its bindings then do not run (seen with Photos under another screen). `Controller_DispatchNamedEvent_TopController_word` is the call that fetches the top controller. r4 holds the controller there. A hook that returns r4 lets it handle the event. The navigator actions of the binding then run too, and they act on the screen that is on top: a pop removes it, a push lands above it, and `navigator.SwitchLayout` shows a layout of the covered controller. Events the context menu forwards as `contextualMenu.<name>` take the same path.

`WheelAccumulator_Init(state, threshold, accelerate, interval)` needs `WheelAccumulator_bytes` of storage that stays valid until unregistered. `WheelAccumulator_ConsumeMotion(state, motion, speed)` returns signed steps. `motion` is `InputEvent_wheel_delta` and `speed` is `WheelEvent_GetSpeed(event)` (`InputEvent_wheel_speed`), smaller for faster turns.

The stock menu screens are `TListView` (`ListView_vtable`, the class of `ListView_DrawRow`). On first use, its wheel method (`0x0827ce14`) calls `WheelAccumulator_Init(state, 5, 1, 350)`, then `WheelAccumulator_SetMaxMultiplier(state, 32)` and `WheelAccumulator_SetThreshold(state, 6)` for rows taller than 30 px, else 4, so the 5 never applies. Its wheel handler passes the real speed, and its scroll slot reduces the steps to their sign while `WheelAccumulator_IsSlowTurn(state, speed)` is 1, so one detent moves one row. While the list scrolls by letter, `QuickScrollList_PrepareWheel` switches the acceleration off and sets the threshold to 4. `QuickScrollList_ScrollByWheel` then moves one letter group at most per event. `MenuListView` (`MenuListView_HandleInput`) uses 5, 1, 350 and passes speed 0 to `ConsumeMotion`; speed 0 pins the multiplier at 1, so `accelerate` and `interval` have no effect. `WheelAccumulator_Reset` zeroes `WheelAccumulator_last_event_time`, and `ConsumeMotion` returns 0 without accumulating while it is zero, so the first event after a reset is swallowed. Lock-screen code entry uses 8, 0, 350. `WheelInput_QuantizeMotion(motion, threshold)` uses one shared accumulator and needs no state; Brightness uses threshold 16.

## Navigation

At boot the main menu is the first layout shown: with no previous layout, `UI_TransitionToLayout` displays `MainMenus_Main_Layout` directly through `UI_DisplayPreparedLayout` (site `UI_DisplayPreparedLayout_call`). On a first boot the Language screen is pushed afterwards. That site also runs for every later transition without animation, so a first-show hook checks `LayoutManager_layout` and runs once (seen).

`MainMenu_Activate` opens three other screens by itself. The first match wins:

| Condition | Event | Opens |
|---|---|---|
| no language chosen yet | `GotoFirstBoot` | the Language screen |
| the `NotesOnly` preference is set | `GotoNotesApp` | `TCNotesDispatcher`, which pushes a Notes screen |
| `DebugOptions_locked` is set and byte +0xcc of the power controller is 0 (meaning unverified) | `GotoLockApp` | `TCLockChosenDispatcher`, which pushes a lock screen |

The event waits in the queue of the UI task, and `MainMenuController_opens_other_screen` is 1 from then on. `Controller_DispatchNamedEvent` drops the event when another controller is on top by then. The byte keeps its 1 in that case. The next activation of the main menu checks the conditions again. `UI_WaitingControllerEvents` is above 0 until the event is handled, so the byte and the count together mean that a screen is about to open.

`Navigator_Get` returns the navigator. Its stack is a list: `Navigator_top_controller` is the top, and each controller's `ScreenController_below` is the one under it. `Navigator_Push` links a controller on top and activates it. `ScreenController_push_method` on any controller reaches the same navigator through the shared `ScreenController_selection_model`, so the new controller always lands on top (seen); the pushing controller only lends its result slot.

### Which screen is on top

`ScreenController_screen_id_method` of `Navigator_top_controller` answers the screen id. `LayoutManager_screen` holds the same id once the layout shows.

| On top | Screen id | Also check |
|---|---|---|
| Video on the display | `RES_NowPlaying_Screen` | `MusicNowPlayingScreenController_item_is_video`, or `LayoutManager_layout` is a `RES_NowPlaying_Screen_Video_*` layout |
| Video on TV out | `RES_NowPlaying_Screen_Video_TVOut` | |
| TV questions before a video | `RES_NowPlaying_Screen_TVOutAsk`, `RES_NowPlaying_Screen_TVOut_ConnectCable` | |
| Game or app | `RES_Game_Screen` | `GamesService_IsGameActive`; it is 0 while the game loads and on the error layouts |
| Setting a lock combination | `RES_Lock_Screen` | |
| Lock or Reset | `RES_LockConfirmation_Screen` | |
| Locked, and entering the combination | `RES_LockediPod_Screen` | |
| Combination for Volume Limit | `RES_VolumeLimitLock_Screen` | |

The Screen Lock and game rows were seen in the emulator. TODO: check the video and Volume Limit rows there.

`GameScreenController_vtable` stays on top from the choice in the list to the end of the game or app (seen). `Navigator_Push` over it covers it, and `GameScreen_Deactivate` then stops the game.

`App_ShowDiskModeScreen` opens the disk mode screen. With a disk mode screen open it only switches its layout. Otherwise `Navigator_PopToMainScreenOnly` pops every controller above the main menu, one at a time from the top. Each one gets `ScreenController_Leave` and is deleted. Each controller below becomes the top for a moment and gets `ScreenController_Enter` before its own `ScreenController_Leave`. The main menu stays, and `RES_DiskMode_Screen` is pushed above it. A running game is stopped by the first pop (seen with the function called by hand). `App_ExitDiskMode` calls `Navigator_PopToMainScreen`, which removes the disk mode screen.

`ControllerRegistry_InvokeControllerFactory(registry, class_name, controller_name)` looks up the ordinary factory and calls it with `controller_name`, returning null when the class is absent. The stock `navigator.PushController` action passes the same name for both, then invokes the owner's `ScreenController_push_method`. `TMediaNowPlayingCntlr` selects the stock Now Playing controller, distinct from the music-specific class on `RES_NowPlaying_Screen`.

`Controller_ExecuteNavigatorAction` runs the action of an event binding on the screen controller:

| Action | Arguments | Effect |
|---|---|---|
| `navigator.PushScreen` | screen name, layout name, transition | `UI_CreateScreenController`, then the controller's `ScreenController_push_method` |
| `navigator.PushController` | controller name | registered controller, then `ScreenController_push_method` |
| `navigator.PopTopScreen` | | the top controller's `ScreenController_pop_method`, else `Navigator_PopTop` |
| `navigator.PopToScreen` | screen name | `ResourceName_GetId`, then `Navigator_PopToScreen(id, 1, 0)` (site `NavigatorAction_PopToScreen_call`); the Volume Limit and lock-screen layouts pop to `SettingsMenus_Main_Screen` this way |
| `navigator.PopToMainScreen` | | `Navigator_PopToMainScreen` |
| `navigator.PopToPixoMainScreen` | | `Navigator_PopToPixoMainScreen` |
| `navigator.SwitchLayout` | layout name | `ScreenController_switch_layout_method` |
| `navigator.PushLayout` | layout name | `ScreenController_switch_layout_method` with push set |

`NavigatorProperties` carries values to the next screen. It has a current set, a next set and a lasting set. `NavigatorProperties_SetInteger` and `NavigatorProperties_SetString` write the next set. The readers look in the current set and then in the lasting set. `Controller_CommitNavigatorProperties` makes the next set current and empties the next set. It runs at every push through the base `ScreenController_push_method` and after the actions of an event binding. The first of these calls after a set makes the value readable, and the second one removes it. An extra push between the setter and the reader loses the value (seen with `AlarmToneAt`). `NavigatorProperties_Keep` before the second call carries a key over, or all keys when the key is empty. All keys are also kept while `UI_WaitingControllerEvents` is above 0. `NavigatorProperties_SetPointer` writes the lasting set, and `NavigatorProperties_RemoveLasting` removes a key from it.

`Navigator_PopToScreen` does not check that the screen is open. When it is not, it pops every controller, the main menu included, and the iPod panics (seen). `Navigator_has_screen_method` answers whether a screen is on the stack. These are the direct callers:

| Caller | Screen | Is it open? |
|---|---|---|
| `NavigatorAction_PopToScreen_call` | named by the event binding | not checked |
| `LockConfirmation_HandleMenu_PopToScreen_call` (Menu on Lock or Reset) | `RES_ExtrasMenu_Screen` | not checked; missing when Screen Lock was opened from the Main menu |
| 0x081521d8 (stopwatch) | `RES_Stopwatch_Menu_Screen` | checked first |
| 0x081999d0 (microphone removed) | 0x0dad0db8, the Voice Memos menu | runs only while that menu is open or a recording runs |
| 0x081aa694 (disk full alert of Voice Memos) | 0x0dad0db8 | not checked; only a recording's timer opens the alert, and recordings start in that menu |
| `Navigator_PopToMainScreen`, `Navigator_PopToMainScreenOnly` | `RES_MainMenus_Main_Screen` | always at the bottom |

The two Voice Memos rows come from the code, not from a run.

Transitions are `Transition_Standard` (`standard`), `Transition_ForegroundPush` (`foregroundpush`) and `Transition_ScreenPush` (`screenpush`). `navigator.PushScreen` looks its third argument up by name; missing or unknown gives `Transition_Standard`. The factories store the value in `ScreenDefinition_transition`. When `UI_DisplayPreparedLayout` replaces a layout, instances whose `SsinInstance_template` is in both layouts stay, and only the others leave and enter. A half-screen Settings push animates only the list because the status bar, background and pane templates are shared.

Each `SLst` block also gives the layout a kind (`ScreenLayoutEntry_kind`, kept as `Layout_kind`, read through `Layout_GetKind`). Kinds in stock layouts:

| Kind | Layouts |
|---|---|
| 1 | Now Playing |
| 2 | Cover Flow |
| 3 | Main, Music, Videos and Photos menus |
| 4 | lists with a pane: Settings, Extras, the Settings sub-lists, the Stopwatch menu |
| 5 | full-width lists (`RES_Notes_List_Screen_Alt`, songs, contacts, context menus) |
| 6 | the main menu with the Extras pane |
| 7 | Clocks |
| 8 | full screens: Brightness, About, Stopwatch, date pickers |
| 9 | text and detail pages: Legal, contact details, calendar month |
| 10 | Disk Mode, Charging, Remote UI |

`UI_TransitionToLayout(manager, old, new, entering, transition)` picks the animation; `entering` is 1 for a push or `navigator.PushLayout`, 0 for a pop or `navigator.SwitchLayout`.
- A transition saved in `LayoutManager_saved_transition` replaces the requested one and is cleared.
- `Transition_Hidden` displays nothing. The layout manager keeps the old layout, and the next transition starts from it.
- `Transition_Instant`, or either layout of kind 10, displays the new layout at once.
- Some kind pairs override the request: 4 with 1, 5 or 9, and 3 with 5 (either order), become `Transition_ForegroundPush`; 1, 5 or 9 with 9, and 1 with 5, become `Transition_ListSlide`, where every instance except the status bars (unverified) uses style 28 (`InstanceStyle_ListSlide`); 1 with 8 becomes `Transition_Standard`. Other pairs keep the request.
- `Transition_ForegroundPush` and `Transition_ScreenPush` copy the whole old screen into layer 3. Leaving and entering instances are only hidden or shown; instance styles are not used. `Transition_ScreenPush` was seen sliding layer 3 and layer 1 (the leaving list) out in step with the new window, and `Transition_ForegroundPush` starting to move layer 3 four frames after the new window.
- `Transition_ControlSlide` moves the controls of Now Playing sideways: the new one comes in from the right, the old one leaves to the left. `NowPlaying_EmitLayoutEvent` stores it in `LayoutManager_saved_transition` before each layout event. With `Transition_Standard` the same controls move from and to below.
- `Transition_Standard` takes no whole-screen copy. Each unshared instance runs its enter or leave style, each shared one its shared style.

So Settings (4) to Legal (9) always uses `Transition_ForegroundPush`, while Settings (4) to Brightness (8) keeps `Transition_Standard` and animates through the instance styles.

A binding may carry both a handler and an action. Pops reach a screen through several paths, so a screen learns it left from its controller's `ScreenController_deactivate_method`, whose second argument is 0 when another screen is pushed on top and nonzero when the screen is popped (seen on Settings and About). Each class's deactivate function is in exactly one vtable: `ResourceScreen_Deactivate_slot` holds `ResourceScreen_Deactivate`, and `SettingsMenuListScreenController_Deactivate_slot` holds `SettingsMenuListScreenController_Deactivate`. Vtables are in writable DRAM, so a slot can be patched in place, but the patch runs for every controller of that class (Settings lists include About) and must call the original for controllers it does not own.

`UI_CreateScreenController` reads the class name from the screen's `SCST` and calls the registered factory. `ScreenController_CreateNamed` builds the resource screen (`TSilverCntlrTransitionAddon<TSilverCntlr>`, `ResourceScreenController_bytes`, vtable `ResourceScreenController_vtable`) and stores the controller name. The Settings list controller is `SettingsMenuListScreenController_bytes` with vtable `SettingsMenuListScreenController_vtable`. Both vtables are `ResourceScreenController_vtable_bytes` long, preceded by `CxxVtable_prefix_bytes` of offset-to-top and type info.

### Jump to Now Playing

While music plays, `NowPlayingModel_idle_timer` opens Now Playing after 10 seconds without input. `NowPlayingModel_HandleIdleTimer` returns at once while one of two flags is set:

- `NowPlayingModel_screen_opening`: set when `TMediaNowPlayingCntlr` is pushed. This controller opens the one for the current item.
- `NowPlayingModel_screen_open`: set by `NowPlayingModel_BlockIdleJump` when that second controller is pushed.

`NowPlayingModel_AllowIdleJump` clears both when the second controller is popped, and it starts the timer again while music plays. It is the only code that clears `NowPlayingModel_screen_opening`. A screen that replaces the second controller has to call it on closing, or the jump stays off.

With both flags clear and music playing, it asks the top controller through `ScreenController_allows_idle_jump_method`. A nonzero answer opens Now Playing. 0 starts the 10 seconds again. The method of `ResourceScreenController_vtable` returns 1. These answers are read from code:

- 0 on the idle clock, games, search, slideshows, photo browsing, Voice Memos, the context menu, the calendar alarm, the triggered alarm clock (`TCAlarmTriggered`), the lock screen, the Remote UI and "accessory not supported" screens, the Genius loading screen, demo mode and the TV out messages.
- Notes (`TCNotesBase`) and the stopwatch (`TCSportTimer`, `TCSportTimerMenu`) return a value that depends on a state byte. Its meaning is unverified.

`NowPlayingModel_AllowIdleJump` also releases the loaded cover and the lyrics text. `NowPlayingModel_lyrics_loaded` stays set, so the lyrics stay empty until the item changes. A screen that shows lyrics can clear that flag after the call.

### Instance styles

`UI_AnimateInstanceIn` runs for each new-layout instance the old one lacks, `UI_AnimateInstanceOut` for each old instance the new one lacks, and `UI_AnimateSharedInstance` for each shared instance. The style comes from, in order:
1. The `SSin` block: `SsinInstance_enter_style`, `SsinInstance_leave_style` or `SsinInstance_shared_style` (int16; the shared style is the low half of `SsinInstance_flags`). -1 means none.
2. The template's table for the other layout's kind (the old layout's when entering, the new one's when leaving). Entry 0 is the fallback when that kind's entry is -1.
3. Style 0.

`UI_InstanceEnterStyle` and `UI_InstanceLeaveStyle` implement this. Under `Transition_ControlSlide`, `TemplateResource_control_enter` and `TemplateResource_control_leave` replace step 2. Eleven stock templates set them, all to 4 and 3: the Now Playing controls and `RES_Slideshow_Info_Template`. Other templates have -1 there and show or hide in place.

A `TMLT` block holds a colour id at +0, a nonzero byte at `TemplateResource_has_styles` when the tables are present, and 11 records of `TemplateStyle_bytes` from `TemplateResource_styles`, one per kind. A record's int16s at `TemplateStyle_enter`, `TemplateStyle_leave` and `TemplateStyle_shared` are that kind's styles. `UI_CreateTemplateFromResource` copies them into `TemplateView_enter_styles`, `TemplateView_leave_styles` and `TemplateView_shared_styles` (int8 each), so a template built from a copied `TMLT` animates like its source.

The styles move compositor layers (`UI_GetCompositorLayer(layers, index)`, called with the root view's layer container). Layers 0 to 3 matched the hardware layers of the same index in the display trace; layer 4 was never enabled. Each layer moves at most once per transition. Known styles:

| Style | Function | Effect |
|---|---|---|
| 0, 11 | `UI_ShowInstanceView`, `UI_HideInstanceView` | shows or hides the instance in place at once |
| 1 | `UI_ShowInstanceView`, `UI_HideInstanceView` | shows or hides the instance in place when the slides end |
| 2 | `View_show_method` | shows or hides the instance in place at once |
| 3 | `UI_SlideChildrenIn`, `UI_SlideChildrenOut` | each visible child moves on a window of its own: in from 320 px left, out 320 px to the left |
| 4 | `UI_SlideChildrenIn`, `UI_SlideChildrenOut` | as 3, from and to 320 px right |
| 5 | `UI_SlideStatusBarChildren`, `UI_SlideStatusBarChildrenOut` | each visible child of the status bar moves on a window of its own: in from 240 px above, out 240 px up |
| 6 | `UI_SlideStatusBarChildren`, `UI_SlideStatusBarChildrenOut` | as 5, from and to 240 px below |
| 7, 20 | `UI_SlideLayerIn` / `UI_SlideLayerOut` (layer 0) | the window slides in from x = -320, or out to the left |
| 8 | `UI_SlideLayerIn` / `UI_SlideLayerOut` (layer 0) | the window slides in from x = 320, or out to the right |
| 9 | `UI_SlideLayerIn` / `UI_SlideLayerOut` (layer 1) | layer 1 slides in from the left, or out to the left |
| 10, 21 | `UI_SlideLayerIn` / `UI_SlideLayerOut` (layer 1) | layer 1 slides in from the right, or out to the right |
| 12 | `UI_MoveViewToLayer` (layer 2) | the instance holds still in layer 2 for 270 ms. Entering, it then returns to its own window. Leaving, it hides. |
| 13 | `UI_MoveViewToLayer` (layer 1) | as 12, on layer 1 |
| 14 | `UI_HoldViewInBackgroundLayer` (layer 4) | a shared background stays still |
| 15, 23 | `UI_MoveViewToLayer` and `UI_SlideLayerIn` / `UI_SlideLayerOut` (layer 1) | the instance is copied into layer 1, which slides out to the left, or in from the left on a pop |
| 16, 22 | `UI_SlideLayerIn` / `UI_SlideLayerOut` (layer 4) | layer 4 slides in from the right, or out to the right |
| 17 | `UI_MoveViewToLayer` and `UI_SlideLayerIn` (layer 2) | entering, the instance is copied into layer 2, which slides in from the right; leaving, as 0 |
| 18 | `UI_MoveViewToLayer` and `UI_SlideLayerOut` (layer 1) | leaving, the instance is copied into layer 1, which slides out to the left; entering, as 0 |
| 19 | `UI_MoveViewToLayer` and `UI_SlideLayerIn` / `UI_SlideLayerOut` (layer 2) | the instance is copied into layer 2, which slides in from the right, or out to the right (seen leaving a kind-8 screen for a kind-4 list) |
| 24 | `UI_SlideLayerFromPane` (layer 0) | entering, the new window slides from x = 160 to 0; leaving, from 0 to 160 |
| 25, 26 | `UI_SlideLayerFromPane` (layer 0) | as 24. Leaving, the window is also cleared after 150 ms, from x = 140 (25) or 130 (26) to its right edge, if it is 320 px wide. |
| 27 | `UI_SlideStatusBarChildren`, `UI_SlideStatusBarChildrenOut` | entering, each visible child drops in from above by the bottom edge of all visible children together; leaving, as 5 |
| 28 | `UI_MoveViewToLayer` and `UI_SlideLayerIn` / `UI_SlideLayerOut` (layers 1 and 2) | a list over a list: the entering instance is copied into layer 1 and the leaving one into layer 2. Both slide to the left on a push and to the right on a pop. |

Layer slides and styles 3 and 4 take 270 ms. Status bar children take 310 ms in styles 5 and 6, 90 ms entering with style 27, and 270 ms leaving. Entering slides ease out. Leaving layer slides ease out. Styles 20 to 23 ease in when leaving. Status bar children always ease in when leaving. Both curves are quadratic: ease-out is 1 - (1 - t)² and ease-in is t². Style 1's timer starts with the slides and runs 270 ms. After a slide that copied the instance into a layer with `UI_MoveViewToLayer`, the copy is released. After any other slide in, the layer returns to x = 0, except layer 1.

The effects of 0, 8, 15, 19 and 24 were also seen in the display trace. Style 12 was seen in the emulator: a layer-2 instance stays still while the menu slides on layer 0. The others come from the code. The Now Playing controls were seen moving as in styles 3 and 4.

Stock tables, by the other layout's kind (-1 entries left out):

| Template | Enter | Leave | Shared |
|---|---|---|---|
| `RES_StatusBarWhite_Template` | 0: 20, 8: 15 | 0: 20, 1: 23, 8: 15 | |
| `RES_SettingsList_Template` | 0: 20, 8: 15, 9: 28 | 0: 20, 1: 23, 8: 15, 9: 28 | 7: 0 |
| `RES_SettingsPreview_Template` | 0: 2, 8: 15 | 0: 2, 8: 15 | |
| `RES_SettingsPreview_Capacity_Template` (About's pane) | 3: 12, 8: 15 | 3: 12, 8: 15 | |
| `RES_StatusBar_Template` | 0: 5 | 0: 5 | |
| `RES_Settings_Brightness_Template`, `RES_About_Top_Template` | 4: 8 | 4: 19 | |
| `RES_About_Capacity_Template` and the other About cards | 8: 17 | 4: 19, 8: 18 | |
| `RES_FullScreenImage_Template` | | 8: 14 | 4: 14, 8: 14 |
| `RES_Background_Template` | 0: 12, 3: 12, 4: 0 | 0: 12, 3: 12 | 4: 14, 7: 0, 8: 14 |
| `RES_Stopwatch_Template` | 4: 24 | 4: 24 | |
| `RES_CoverFlow_Template` | | 3: 1 | |
| `RES_NowPlaying_StatusBarWhite_Template` (Cover Flow) | 0: 27 | 0: 27 | |
| `RES_Settings_Legal_Template`, `RES_CoverFlow_Backside_Template` | | | |

A kind-8 screen pushed with `Transition_Standard` from a kind-4 list animates fully. From a kind-3 or kind-5 list its content template has no entry, so it appears in place while the list slides out.

### Title bar

`RES_StatusBarWhite_Template` is the title bar of the menus. The table gives its views in screen pixels under `RES_StatusBarWhite_Template_FullWidth`. The right and bottom edges are exclusive.

| View | Left | Top | Right | Bottom | Anchored to |
|---|---|---|---|---|---|
| `RES_StatusBarWhite_Background_View` | 0 | 0 | 320 | 20 | the screen; the height is that of `RES_StatusBarWhite_Background_Image` |
| `RES_StatusBarWhite_Battery` | 289 | 3 | 315 | 16 | 5 left of the background's right edge |
| `RES_StatusBarWhite_PlayState_View` | 270 | 2 | 284 | 18 | 5 left of the battery |
| `RES_StatusBarWhite_Lock_View` | 252 | 2 | 265 | 18 | 5 left of the play state |
| `RES_StatusBarWhite_Text` | 6 | 2 | 246 | 20 | 6 left of the lock |

Under `RES_StatusBarWhite_Template_HalfWidth` every right edge is 160 less. The left edges of the battery, play state and lock are 160 less too. A view without a picture is 0 wide and keeps its gap. The title then ends at 259 with only the play state, at 260 with only the lock and at 273 with neither. The forward and rewind pictures are 15 wide. Play and pause are 14 wide.

The title uses `RES_Font_BoldSmall` and `RES_StatusBarWhite_Text_Color`. `TextViewDescriptor_align` is 1 (left) in this template and in `RES_NowPlaying_StatusBarWhite_Template`. It is 3 (centred) in `RES_StatusBar_Template`, the black bar, and in template 0x0dad0757. The black bar's title runs from x = 55 to 265 and starts at y = 4. Its colour is `RES_StatusBar_Title_Text_Color`, a light grey.

**Black bar background.** `RES_StatusBar_Template` has one background picture, `RES_NowPlaying_StatusBar_Image`. It is 320 × 24 and has alpha, about 90 % in the top 22 rows. The last two rows are a fading shadow. The screen content shows through, with no fill between. No template shows `RES_StatusBarBlack_Background_Image`.

**Title shadow.** The white bars draw the title twice. `TextView_DrawString` first draws the text in #dddddd one pixel lower. Then it draws the text in its own colour. `TextViewDescriptorFlags_Engraved` in `TextViewDescriptor_flags` turns this on. It is set in `RES_StatusBarWhite_Template` and `RES_NowPlaying_StatusBarWhite_Template`. The black bar's title has no shadow. The shadow colour is a constant in the code and is set at `SITE_TextView_EngravedColor_call`. `SITE_TextView_DrawColor_call` sees the second pass only. A view with `ViewFlags_Highlighted` draws no shadow.

**Time in Title.** A text view with `TextViewDescriptorFlags_TitleClock` gets a `TitleClock` as its `View_model`. The clock keeps the model of the title in `TitleClock_model`.
- After 2 seconds without input the clock sets `TitleClock_showing_time` and invalidates the view. With the setting on, the view then reads the time in place of the title.
- Every 10 seconds the clock invalidates the view again, for the current time.
- A key press, a touch of the wheel or its release brings the title back and starts the 2 seconds again.
- `View_SetModel` on such a view changes the title's model and keeps the clock.
- The clock only invalidates the view. A plain text view reads its model on every draw. A marquee text view (`SelectedRowTextView_vtable`), as in the black bar, draws from `TextView_cached_text`. It shows the time only after `TextView_Refresh` or a write of 0 to `TextView_cached_text_valid` (seen).

A text view that is built without this flag, or without `TextView_CreateFromDescriptor`, has no clock.

The layouts use the bars this often:

| Title bar | Layouts | Title |
|---|---|---|
| `RES_StatusBarWhite_Template_HalfWidth` | 126 | left |
| `RES_StatusBar_Template` | 83 | centred |
| `RES_StatusBarWhite_Template_FullWidth` | 74 | left |
| `RES_NowPlaying_StatusBarWhite_Template` | 39 | left |
| 0x0dad0757 | 2 | centred |

**Battery.** The battery view has 31 children of 26 × 13 pixels at the same place and shows two of them. `PowerStatusView_GetLevelChild` picks the battery. `PowerStatusView_GetStateChild` picks the bolt or plug on top of it.

| Child | Picture (`RES_StatusBarWhite_...`) | Shown |
|---|---|---|
| 0 to `PowerStatusChild_LevelMax` | `Battery_Image_0` to `Battery_Image_22` | the level from `App_GetBatteryLevel`; 22 with external power |
| `PowerStatusChild_Charge` | `Battery_Image_Charge` | external power, charge state below 3 |
| `PowerStatusChild_ChargeDisk`, `PowerStatusChild_ChargeDiskAlt` | `Battery_Image_Charge` | the same in disk mode |
| 0x1a | `Battery_Image_Charge` | no code found that picks it |
| `PowerStatusChild_ChargeGauge` | `Battery_Image_Charge` | external power and vtable +0xbc of `App_battery_gauge` answers nonzero (meaning unverified) |
| `PowerStatusChild_Plug` | `Battery_Image_Plug` | external power, charge state 3 |
| `PowerStatusChild_Voltage` | `Battery_Image_Charge` | `DebugOptions_show_voltage` is set, on battery |
| `PowerStatusChild_None` | none | no external power, or no level |

The black bar has the same children with the `RES_StatusBarBlack_...` pictures.

`App_GetBatteryLevel` returns 0 to `PowerStatusChild_LevelMax` for a level. It returns 23 while there is no first reading, and 257 for a failed read. A call reads the battery and stores the level, except in the calls that hold it (see `Battery_GetChargeFraction`). With `allow_drop` 0 the stored level falls by one step per call at most. Extra calls make the shown level fall sooner. `BatteryGauge_level` in `BatteryGauge_State` holds the stored level and can be read without a call.

The battery view refreshes on `Model_Notify` for the App with `Notify_None` and `AppProperty_PowerStatus`. An observer of the App gets the same notification as an `Event_ModelChange`. `App_NotifyPowerStatus` sends it for power events and from timers every 30 and 300 seconds. 0x0810a444 sends it around disk mode.

**Play state.** `NowPlayingModel_GetProperty` with `Property_Bitmap` and `Property_PlayStateWhite` returns 1 and the bitmap, or 0 for no picture. It works without a view. The first match wins:

| State | White | Black |
|---|---|---|
| seeking | `RES_NowPlaying_White_FF_Image`, `RES_NowPlaying_White_Rew_Image` | `RES_NowPlaying_Black_FF_Image`, `RES_NowPlaying_Black_Rew_Image` |
| playing | `RES_NowPlaying_White_Play_Image` | `RES_NowPlaying_Black_Play_Image` |
| paused | `RES_NowPlaying_White_Pause_Image` | `RES_NowPlaying_Black_Pause_Image` |
| stopped, UI service 0x8700 active (unverified: voice recording) | `RES_NowPlaying_Black_Record_Image`, or the pause picture when its vtable +0xe4 answers nonzero | the same choice |
| stopped, radio byte +0x2c is 0 | `RES_Radio_Signal_Indicator_Light_Image` | 0x0dad0aa1 |
| stopped, radio byte +0x2c is 1 | the pause picture | the pause picture |

`NowPlayingModel_HandlePlayState` and `NowPlayingModel_NotifyPlayStateImages` notify the model's `Property_PlayStateWhite`, `Property_PlayStateBlack` and `Property_PlayStateTVOut` with type `Property_Drawable`.

**Lock.** The lock shows the hold switch. `StatusBarLock_GetBitmapProperty` on `PowerController_model` answers `Property_Bitmap` for `PowerProperty_LockWhite` or `PowerProperty_LockBlack` while hold is on. `PowerController_HandleEvent` notifies both with type `Property_Drawable` for event 0x50006.

**Following all three.** The battery, play state and lock notifications all pass `SITE_Model_Notify_entry`. No sender in an interrupt was found. The task of each sender is not traced, so a hook there should only record the change.

### Split and full-width layouts

The white status bar and the menu list have one `Resource_VLyt` per width. `RES_StatusBarWhite_Template_FullWidth` and `RES_SettingsList_Template_FullWidth` span the screen. The `HalfWidth` pair ends at x = 160. The `HalfWidth` pair is always used together, in 126 of the 338 stock layouts:

| Screens | Split layouts | Kind | `RES_FullScreenImage_Template` instance |
|---|---|---|---|
| `RES_SettingsMenu_Main_Screen` | 19 | 4 | yes |
| Settings lists: Main Menu, Music Menu, Backlight, Radio Regions, Volume Limit (EU), EQ, Language, Reset | 8 | 4 | yes |
| `RES_Settings_DateTime_Screen` | 3 | 4 | no |
| `RES_FirstBoot_Screen` | 1 | 4 | yes |
| Main menu | 38 | 3 (4 layouts), 4 (33), 6 (1) | no |
| Music, Videos | 20 | 3 (2 layouts), 4 (18) | no |
| Extras | 12 | 4 | no |
| Photos, No Photos | 2 | 3, 4 | no |
| Alarms and their settings | 9 | 4 | no |
| World clock region and cities | 9 | 4 | no |
| Calendar, Stopwatch, Voice Memos | 5 | 4 | no |

The kind does not identify Settings. Among split layouts, the `RES_FullScreenImage_Template` instance marks Settings and the first boot screen. The three Date & Time layouts lack it.

`UI_ApplyInstanceResources` applies every `VLyt`. `Layout_PreloadGlyphs` also reads them, to preload glyphs. Pushes, pops and layout switches go through `UI_TransitionToLayout`. It hands instant changes, kind 10 and the first layout to `UI_DisplayPreparedLayout`. Cover Flow also calls `UI_DisplayPreparedLayout` directly to capture the backside. Both functions store the new ids in `LayoutManager_screen` and `LayoutManager_layout` before they apply anything.

A transition applies only the new layout's `VLyt`. The status bar and list templates are shared between menus, so `UI_AnimateSharedInstance` applies the new instance to them.

Stock lists of different widths normally change with `Transition_ForegroundPush`, because it is forced between kinds 3 or 4 and 5, and between 4 and 9. The old screen is then a copy in layer 3. The list and its linked view (`View_linked_view_method`) get the new width at once.

With `Transition_Standard`, a list whose rows change slides in. The old rows slide out in the linked view, which keeps the old width. When that slide ends, `UI_ApplyLinkedViewResources` gives the linked view the resources of `LayoutManager_layout`. If the width changes too, the right clip edge of both list windows moves from the old to the new position in 200 ms, beginning 135 ms after the slide starts. A list whose rows stay the same gets the new width at once. Other shared views that have a linked view and change width move their right edge through `UI_AnimateViewEdge`, except with shared style 11. The move has the same timing if this instance, or one handled before it, changed both width and rows. Otherwise it takes 270 ms from the start. `RES_SettingsList_Template` is handled first, then the other instances in the old layout's order.

The slides run for 270 ms and the animations from `UI_AnimateListClips` until 335 ms. An animation ends one pass of the UI loop after its time is up. Both list windows are deleted when their slides end. The clip animations hold pointers to these windows. They write `Window_clip` into the freed memory in that same pass and in every later pass until they end. This can corrupt the heap. When another transition interrupts the slide, `UI_FinishRunningAnimations` ends the clip animations without another write.

A shorter clip animation is safe only if its time runs out at least one pass before the slide's. `AnimationScheduler_ReapFinished` visits the slides first. If both run out in the same pass, for example after a late frame, the next pass deletes the windows and then writes the clip once more. `Transition_ForegroundPush` and `Transition_ScreenPush` do not run these animations. TODO: watch a stock `Transition_Standard` slide between two widths.

A transition that starts during another one first ends the running one. `UI_FinishRunningAnimations` does this before the new ids are stored, so `UI_ApplyLinkedViewResources` then reads the screen and layout about to leave.

### Settings > About

The About row's `chosen` runs `ShowSetting_About`. The controller emits `controller.GotoThreeCard_About`, or `controller.GotoFourCard_About` with an accessory attached. The `SEVT` of `RES_SettingsMenu_Main_Layout` (the About row's layout) turns it into `navigator.PushScreen` of `RES_About_Screen` or `RES_About_Accessory_Screen` with the Capacity layout and no transition argument, so `Transition_Standard`. This pushes a new `TSilverSettingsMenuListCntlr`. The About layouts (Capacity, Count, Basic and Accessory, `RES_SettingsMenu_About_Screen_Capacity_Layout` and the ones after it) are kind 8, and each one's `SEVT` binds `button.next.up` and `button.select.up` to `navigator.SwitchLayout` with the next layout, and `button.prev.up` to the same action with the previous one. Both directions wrap around.

Opening, 4 to 8:
- The status bar, list and pane leave with style 15.
- `RES_FullScreenImage_Template` is shared (style 14).
- `RES_StatusBar_Template` enters with style 5, and `RES_About_Top_Template` with style 8.

Between two cards, 8 to 8, the new card enters with style 17 and the old one leaves with style 18. The four cards are `RES_About_Capacity_Template`, `RES_About_Count_Template`, `RES_About_ID_Template` and `RES_About_AccessoryID_Template`. Both styles ignore the direction, so Previous slides to the left like Next. Style 28 reads it. `navigator.SwitchLayout` passes `entering` 0, and style 28 then slides to the right. `navigator.PushLayout` passes 1, and it slides to the left. A card that follows the direction needs style 28 in `TemplateStyle_enter` and `TemplateStyle_leave` for kind 8, and `navigator.PushLayout` on Next and Select (read from code).

In the display trace, layer 1 (the copied Settings screen) stays at x = 0 while its visible width shrinks, and layer 0 (About) slides in from x = 320. On close, layer 2 holds About and slides out to the right while layer 1 brings Settings back from the left. Settings > Brightness has the same tables and opens the same way.

### Extras > Stopwatch

The Stopwatch row's `chosen` runs `navigator.PushController TCSportTimerChosenDispatcher`. `SportTimerChosenDispatcher_Activate` decides from the stopwatch state:
- Running: it pushes `RES_Stopwatch_Menu_Screen` with `LayoutManager_saved_transition` set to `Transition_Hidden` (nothing displayed), then `RES_Stopwatch_Screen` (`TCSportTimer`) with its Running layout.
- No sessions: the same with the Stopped layout.
- Otherwise: only the Stopwatch menu.

All pushes use `Transition_Standard`. With the hidden push, the animation runs straight from `RES_ExtrasMenu_Stopwatch_Layout` (kind 4) to the Stopwatch screen (kind 8).

In `RES_ExtrasMenu_Stopwatch_Layout`, the status bar and list carry style 15 in their `SSin` blocks and `RES_Background_Template` is shared. `RES_Stopwatch_Template` enters with style 24, both from its `SSin` block on the Stopped layout and from the table entry for kind 4.

In the display trace:
- Layer 0, the whole Stopwatch window including the status bar, starts at x = 160, where the pane's picture is, and slides to 0 while layer 1 slides out to the left.
- On Menu, layer 1 brings Extras in from the left, above layer 0, while layer 0 slides back to x = 160 under it.

Layer positions come from the emulator's display trace (`DISPTRACE=1`); emulator screenshots of transitions are not reliable. The window buffer's transparency is in [display.md](display.md#stacking-and-blending).

## Timers

`UI_InitializeEventTimer` binds a timer (`EventTimer_bytes`) to a recipient and an event queue; NULL selects the calling task's queue. `Timer_SetPeriod` sets milliseconds and `Timer_Start` arms it once. The recipient's vtable slot `EventRecipient_event_method` receives events of kind `Event_Timer`; the timer pointer is `TimerEventPayload_timer` in the payload the event's `Event_payload_method` returns for `EventPayload_Timer`. Any object with that slot can receive timer events.

## UI loop timing

`UI_RunMessageLoop` runs one pass per tick of its own timer. The period is 33 ms and is set once, at `UI_RunMessageLoop_SetPeriod_call`. Each pass does the following:

1. Runs all queued messages (`UI_ProcessMessage`).
2. Runs one queued event of the power controller (`PowerController_RunNextEvent`).
3. Waits for the timer.
4. Arms the timer again (`UI_RunMessageLoop_StartTimer_call`).
5. Updates animations. Sliding windows move here.
6. Calls the frame clients (`UI_RunMessageLoop_BeforeComposite_call`).
7. Composites (`UI_CompositeRoots_call`).
8. Calls the frame clients again (`UI_RunMessageLoop_AfterComposite_call`).
9. Commits the displays (`UI_RunMessageLoop_CommitLcd_call`).

A frame client is an object with a table of two methods, `FrameClient_before_method` and `FrameClient_after_method`. `UI_AddFrameClient` adds one and `UI_RemoveFrameClient` removes it. An extension can get a call per tick this way without a hook.

The timer is armed before the frame work, so the period runs from start to start. Queued input waits for the next tick. Animations read a millisecond clock, so the tick does not set their speed.

The loop does not look at the backlight. While `Lcd_powered_off` is nonzero it skips the animation clock, the frame clients, compositing and the display commits, and keeps ticking.

`AnimationManager_Update` updates every linked `AnimationNode`. The first of `AnimationManager_lists` holds the running timers. Timers without a repeat mode leave it when they end. The nodes that depend on them are in the deeper lists and stay linked at rest. Views and layers that slide are in the scheduler `AnimationScheduler_Get` returns.

## Media-list status icons

`MediaListSelection_GetIndexedProperty` handles the per-item status properties for Podcasts and iTunes U. `MediaListSelection_all_row` marks a leading All row; subtract it before calling the source model's `SongModel_get_item_method`, which returns a MediaItem through an output pointer before `this`.

The bookmark, start, stop and duration getters use compatible playback-position units; a zero stop means the duration. `MediaPlayer_GetPosition` takes the recursive player mutex. Matching a live item needs both record address and database generation. Completion predicates can change playback history, so never call them while drawing.

`Bitmap_LoadResource` borrows the BMap payload in `Bitmap_pixels`. The model's normal and selected status bitmaps live until replaced or destroyed. Its non-deleting destructor is reached through `MediaListSelection_Destroy_slot` or the deleting destructor's `MediaListSelection_Destroy_call`; hook both when tracking borrowed pixels. Restore native resources on surviving models before freeing replacement storage, and drop destroyed models from tracking before native teardown.

## Transitions and what is on screen

A pop deletes the old controller before the slide starts. `UI_FinishTransition` ends every slide, one message pass after its last frame, and broadcasts `Notification_LayoutChanged` (`UI_FinishTransition_NotifyLayoutChanged_call`). A slide that another transition interrupts ends there too, while `LayoutManager_layout` is still its own layout. A layout shown without a slide, such as a pop to the main menu, broadcasts from `UI_DisplayPreparedLayout_NotifyLayoutChanged_call`. `LayoutManager_transition_serial` stays set then, so the next transition can broadcast a second time for that layout.

An accepted disk mode request deletes every controller above the main menu. `App_ShowDiskModeScreen` pops to the main menu and pushes `DiskMode_Screen`, unless a disk mode screen is already open. `App_HandleDiskModeRequest` sets `DiskModeState_Waiting` first, except while `App_library_load_started` is clear. A refused request leaves the stack as it is. `App_ExitDiskMode` returns to the main menu.

`LayoutManager_screen` tells what is on screen. `LayoutManager_kind` does not: videos and the slideshow share `LayoutKind_FullScreen`. A video on the LCD is `NowPlaying_Screen` with a `NowPlaying_Screen_Video_*` layout. A game or eApp is running while `GamesService_IsGameActive` answers nonzero.
