# Voice prompts

The firmware can join WAV files to spoken phrases and play them over the music. It was made for the spoken feedback of Nike+. Apple's English voices are on the iPod classic. Names are in `voice-prompts.toml`.

Stock starts the prompt task with the media library and never sends it a request. No VoiceOver text and no spoken menu is in the firmware. Own code can send requests.

## Which way to play a sound

| Sound | Use |
|---|---|
| A short sound, or samples you already have in memory | `AudioService_PlaySound` ([audio.md](audio.md)) |
| Several own sounds one after the other, with quieter music | `AudioService_PlaySound` with a `GameSound_next` chain and `GameSound_duck_ms` |
| Apple's English voices | Voice prompts |
| Own phrases in several languages, with words in a different order | Voice prompts |

Voice prompts need more setup. They read the files and join numbers and words. The clips of a loaded voice stay in memory.

## Files

| Folder | Volume |
|---|---|
| `iPod_Control/Device/voices` | `FileVolume_Disk`, for own voices |
| `Resources/Voices` | `FileVolume_BuiltIn`, Apple's voices |

A voice is an XML file with a folder of WAV files beside it. Apple's names are type, name, language and `voi`: `sports_female_0000_voi.xml`. The firmware does not take a name apart. The caller gives the path of the XML file. The volume it is opened on decides where the clips are searched.

| Voice | Type | Content |
|---|---|---|
| `sports_female_0000_voi`, `sports_male_0000_voi` | `VoiceType_Sports` | Numbers, units and workout sentences |
| `attaboy_lance_0000_voi`, `attaboy_paula_0000_voi` | `VoiceType_Attaboy` | Ten congratulations each |

All four are English. Lance has the ids 0, 2, 4, 6, 10, 12, 14, 16, 18 and 19. Paula has 0, 2, 4, 6, 10, 12, 14, 20, 22 and 23.

```xml
<Voice>
 <VoiceVersion>1.0.0</VoiceVersion>
 <VoiceType>sports</VoiceType>
 <VoiceName>mine</VoiceName>
 <VoiceLanguage>0000</VoiceLanguage>
 <Phrases>
  <Phrase>
   <PhraseID>54</PhraseID>
   <PhraseString>distance %d</PhraseString>
   <PhraseClips><PathID>1</PathID><Positional index="1"/></PhraseClips>
  </Phrase>
 </Phrases>
 <PathList>
  <Path><PathID>1</PathID><PathString>mine_voi:distance.wav</PathString></Path>
 </PathList>
</Voice>
```

- `VoiceType` has to match the request. Version, name and language are not compared.
- `PhraseID` is below the count in `VoiceTypes`: 178 for sports, 24 for attaboy.
- `PathString` starts at the voices folder and uses colons.
- `Positional` is the place of an argument. A translation moves it to change the order of the words.
- `PhraseString` is a note for people.

A clip is a RIFF WAV file with uncompressed PCM, mono or stereo, 8000 to 48000 Hz. Apple's clips are 16-bit mono at 16000 Hz (sports) and 22050 Hz (attaboy). The reader does not check the format tag, so a compressed file plays as noise. It takes 8-bit samples as they are, and the mixer expects them signed. A WAV file has them unsigned. Use 16-bit clips (read from code).

## Numbers and phrases of the sports voices

The caller builds a number from phrases. The firmware has no function for it.

| Id | Words |
|---|---|
| 0 to 19 | zero to nineteen |
| 20 to 27 | twenty, thirty and so on to ninety |
| 28, 29 | hundred, thousand |
| 31 | point |
| 36 to 41 | second, seconds, minute, minutes, hour, hours |
| 42, 43 | meter, meters |
| 46 to 51 | mile, miles, kilometer, kilometers, calorie, calories |
| 54, 55 | "distance" and "time" with an argument |
| 56 to 65, 74, 81, 88, 89 | More sentences with an argument |
| 99 to 107 | oh one to oh nine |

"Distance twenty five" is phrase 54 with an argument of phrases 20 and 5. The ids from 66 to 150 that are not in the table are sentences or ends of sentences such as "miles to go".

Phrases 32, 34, 35, 52 and 53 (oh, half, and a half, stride, strides) name clips that are not on the iPod. They return `VoicePromptError_ClipMissing`. The ids 30, 33, 44, 45 and 151 to 177 are not in the files.

## Playing prompts

Load a voice when you need it and destroy the player soon after. A loaded voice blocks disk mode.

Work on a task that runs an event loop, for example the UI task. The calls can wait for the disk.

1. Create an `EventRecipient` with `EventRecipient_Construct(memory, 0)`. Give it a copy of its vtable with your handler at `EventRecipient_event_method`. The handler runs on the task that constructed the recipient. Return to the event loop to wait for an event. Keep the recipient until the player is destroyed.
2. Construct an `XmlFileStream` in memory from `Runtime_OperatorNew`. Call `XmlFileStream_open_method` with the path of the XML file and the volume. When it returns 0, delete the stream through `XmlFileStream_delete_method` and stop.
3. Allocate a zeroed `VoicePromptRequest`. Set `VoicePromptRequest_stream`, `VoicePromptRequest_recipient` and `VoicePromptRequest_voice_type`. Give it a vtable with a `VoicePromptRequest_delete_method`. That method deletes the stream, deletes `VoicePromptRequest_loader` through its method +4 when it is not NULL, and frees the request. The prompt task calls it.
4. Take `VoicePrompts_lock`. When `VoicePrompts_prepare_request` is not NULL, release the lock, delete your request and try later. Otherwise store the request there and release the lock.
5. Call `VoicePrompts_Post(VoicePrompts_Get(), VoicePromptCode_Prepare, NULL)`.
6. Wait for `VoicePromptCode_Prepared`. `VoicePromptEvent_player` now belongs to you. After a failed load it is NULL and `VoicePromptEvent_status` has the error.
7. Build the `VoicePhrase` nodes and call `VoicePromptPlayer_Play`. It returns when the sound has started. The clips still load right after `VoicePromptCode_Prepared`. A Play that needs the clip being read at that moment returns `VoicePromptError_ClipMissing`. Call it again, at most once for each clip of the list. An error that stays means that a clip is missing.
8. Wait for `VoicePromptCode_Ended` before the next `VoicePromptPlayer_Play`.
9. Call `VoicePromptPlayer_Destroy` at the end and give its result to `Runtime_OperatorDelete`.

The firmware asks each node for its kind through `VoicePhrase_kind_method`, so a node needs a vtable. A phrase list is linked through `VoicePhrase_next`. For an argument, set `VoicePhrase_arguments` to a second list: a `VoicePhraseKind_Argument` node with the index from the XML file, then the phrases of its value. The index is 0 to 3. The nodes stay yours.

`VoicePromptPlayer_Stop` ends the sound early. It takes the player plus `VoicePromptPlayer_sound` and sends no event. The player can play again afterwards.

There is no queue. A second `VoicePromptPlayer_Play` returns `VoicePromptError_Busy`, and each request slot holds one request. Put all phrases that belong together into one list.

`VoicePromptCode_Play` with `VoicePrompts_play_request` loads, plays and frees a voice in one step. `VoicePromptCode_Finished` comes at the end. Keep the nodes until then. Prefer the steps above: here an error from `VoicePromptPlayer_Play` is lost and the slot stays taken. To stop the sound, call `VoicePromptPlayer_Stop` on `VoicePromptRequest_player` and post `VoicePromptCode_Ended` to `VoicePrompts_Get()`.

## Music and volume

Music fades to an eighth of its level in 500 ms before the first clip. It stays there until the last clip has ended and then fades back. It does not pause. Prompts play without music too. Write `VoicePromptPlayer_volume` before a Play to make them quieter.

## What goes wrong

- A stream that did not open crashes the iPod when it is submitted.
- A phrase id that the XML file does not contain crashes the iPod when nothing else in the list has a clip. Check ids against your file.
- `VoicePromptCode_Play` ignores the error of a missing clip. An id past the count and a missing argument do the same (read from code). No event comes and the slot stays taken, so every later request finds it busy. Posting `VoicePromptCode_Ended` to `VoicePrompts_Get()` frees it.
- Disk mode does not start while a voice is loaded. The iPod stays on the Connected screen, also after the cable is out, and needs a restart. With the player destroyed first, disk mode works.
- A request that does not delete `VoicePromptRequest_loader` leaks the voice when the XML file has a `PhraseID` past the count. The leaked voice stays loaded.
- An XML error after `</PathList>` leaves the slot taken (read from code).
- A WAV file above `VoiceClip_MaxBytes` damages other clips or the memory behind the block (read from code).

Seen on stock 2.0.5 in the emulator with own clips: both ways to play, an argument, a pause, the volume, stop, the repeated Play while clips load, disk mode with and without a loaded voice, music that fades and the faults not marked "read from code". Apple's female voice said "distance five" over a song, and its phrases 32, 34, 35, 52 and 53 returned the error. TODO: test on an iPod, also with a sleeping disk. TODO: test a library reload with a loaded voice.
