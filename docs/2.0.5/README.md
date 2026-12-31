# Apple firmware 2.0.5

iPod Classic (7th generation) running Apple OSOS 2.0.5. Names refer to `symbols/osos-2.0.5/`; NOR names refer to the analysis in `ghidra/analysis/2.0.5/NOR`. "Seen" means observed at runtime in the emulator; anything else is read from the code.

| File | Subsystem |
|---|---|
| [memory.md](memory.md) | CPU, DRAM, IRAM, MMU section map, OSOS image layout, heap, interrupts |
| [soc.md](soc.md) | Clocks, GPIO pins, timers, DMA, waits and caches |
| [services.md](services.md) | Tasks, semaphores, queues, timers, events to subscribe to, wake alarms |
| [nor.md](nor.md) | NOR image types and keys, loader: EFI volume, PreEfi, DXE |
| [startup.md](startup.md) | OSOS startup: relocation, SysInfo, task start |
| [storage.md](storage.md) | File API and when the data volume becomes readable |
| [disk.md](disk.md) | Drive limits, start and errors, partitions |
| [power.md](power.md) | Sleep, state saving, disk power |
| [ui.md](ui.md) | Screens, menu rows, resource blocks, events, timers |
| [text.md](text.md) | Text drawing, fonts and characters, line breaks, right-to-left |
| [organizer.md](organizer.md) | Contacts, calendars, To Do's, world clocks, stopwatch, notes |
| [input.md](input.md) | Click wheel buttons, touch and input injection |
| [usb.md](usb.md) | USB control endpoint, disk mode |
| [display.md](display.md) | Display pipe layers |
| [audio.md](audio.md) | Effects chain, EQ, post-effects gain |
| [voice-prompts.md](voice-prompts.md) | Spoken phrases over the music, Apple's English voices |
| [chapters.md](chapters.md) | Chapters of audiobooks, podcasts, songs and videos: source, reading, skipping, events |
| [accessories.md](accessories.md) | Accessory types, iAP lingoes, speakers, song tags, Remote UI, Nike+ |
| [iap-auth.md](iap-auth.md) | iAP accessory authentication |
| [games.md](games.md) | eApp host: import modules, files, sound effects, music control |
| [genius.md](genius.md) | Genius data: iTunesDB fields, Extras.itdb tables, playlist building |
| [library.md](library.md) | The music library in RAM: import, what each screen and playback read |
| [search.md](search.md) | Search: setting a query, reading and opening its rows |
| [formatting.md](formatting.md) | Dates, times, numbers, sizes and counts as text in the interface language |
| [libraries.md](libraries.md) | SQLite, zlib, plist files, digests, base64 |
| [diagnostics.md](diagnostics.md) | Marker files, usage log, debug text, kernel console |
