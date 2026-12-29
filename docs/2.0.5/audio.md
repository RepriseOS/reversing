# Audio

## Effects chain

`Audio_InitEffectsChain` builds three effect stages in fixed order: sample-rate converter, three-band EQ, playback speed. All start disabled, the post-effects gain at unity, and source and output at 44.1 kHz, 16-bit stereo.

`Audio_ProcessEffectsAndOutput` runs each enabled stage on the PCM buffer, passing buffer pointer and frame count along, then applies the post-effects gain and submits the result. `Audio_SetPostEffectsGainQ15` sets that gain in Q15 (unity skips the multiply). It is reachable only as `AudioProperty_PostGain` of `Audio_SetProperty`, which nothing in 2.0.5 sends, so the gain is always unity. Neither Sound Check nor volume scales the PCM in the chain.

The chain is reconfigured per stream, not per track. `Audio_AssignDecodedStream` calls `Audio_SetSourceFormat` and `Audio_SetInputFrames` for each new decoded stream, and only the converter changes. `Audio_SetOutputFormat` calls every effect's `set_sample_rate_method`; the EQ reloads coefficients and resets histories only when the rate changed.

Submission is two calls. `AudioOutputQueue_Get` returns `AudioOutputQueue`, allocating its 128 KiB ring on first use. `AudioOutputQueue_ring_bytes` is the part in use: 0x8000 bytes below 22050 Hz, 0x10000 below 32000 Hz and 0x20000 from there up. The mixer keeps the rate in `AudioMixer_output_rate`. `AudioOutputQueue_Write` copies the frames in, or fails without copying when the ring is full. `AudioOutputQueue_Get_call` is the last point with the buffer and frame count in registers (r6 and r4, context in r9), so an extension that processes the final PCM hooks there. The context gives the format in `AudioEffectsContext_output_rate`, `AudioEffectsContext_output_bits` and `AudioEffectsContext_output_channels`. A hook checks for 16-bit stereo before touching samples.

## Output delay

The headphone output plays two buffers of `AudioOutput_BufferFrames` frames in turn. While one plays, `MeCCAIOTask_Run` fills the other with `Audio_FillOutputBuffer`, sets it as the next DMA transfer and waits for the end of the current one. The task wakes when a buffer ends, so each fill happens right after the start of the buffer before it.

The first frame `AudioOutputQueue_Read` takes is therefore played `AudioOutput_BufferFrames` frames later. That is 23.2 ms at 44100 Hz, 21.3 ms at 48000 Hz and 46.4 ms at 22050 Hz. Right after a read, the output is at the frame two buffers before the read position of the queue. It then moves on with the sample rate until the next read.

Both numbers are fixed. A new sample rate stops and restarts the output with the same buffers. Game sounds are mixed into the buffer during the same fill, so they have the same delay. The delay of the codec itself is unknown. The other output routes were not examined.

## Output underruns

`Audio_FillOutputBuffer` runs from IRAM whenever the output needs a buffer. While audio is active it reads from `AudioOutputQueue` through `AudioOutputQueue_Read`. An empty queue fills the whole buffer with silence (site `AudioOutputQueue_SilenceFill_call`) and increments `AudioOutputQueue_underruns` and `AudioOutputQueue_underruns_since_reset`. A queue holding less than a buffer is copied without silence and not counted. Both counters were seen constant during steady playback.

## Playback commands

The player hands playback to the task of `AudioWorkerTask_Run` through the `AudioWorker_Queue...` functions. The worker takes every queued command at once. It applies them in a fixed order: stop, pause, resume, play or load, seek. A pause taken together with a play runs before it, and the song plays. `AudioWorker_WaitUntilIdle` between the two keeps their order once the loader has its read-ahead memory. Until then `MeCCATrackLoader_PlayIndex` only stores the track, and the worker is idle before the stream starts. The block cache event that brings the memory starts it (0x0822c658). A stored play turns the output on at that point, and a stored load leaves it as it is.

`AudioWorker_QueuePlay` turns the music output on once the stream has started. `AudioWorker_QueueLoad` loads the same track and leaves the output as it is. The output is off after `MediaPlayer_Stop` or a pause, so a load is silent. `MediaTrack_StartPaused` queues a load, then a seek to the start position with `AudioWorker_QueueSeek`. On the first song after boot this crashes (seen in the emulator). The load is only stored at that point, so the seek fails with end code 5, and `MeCCA_HandleEndOfStream` calls through `Audio_StreamLoader`, which is null until the first stream starts. A load without the seek avoids it: `MediaPlaybackSource_SetPendingStart`, then `AudioWorker_QueueLoad`. `MeCCATrackLoader_PlayIndex` reads the start position when it takes the load and keeps it with a stored load.

`AudioWorker_QueuePlay` and `AudioWorker_QueueLoad` carry an index into the playback list. The worker looks the item up later, in `MeCCATrackLoader_PlayIndex` through `MediaPlaybackSource_GetItem`. `TrackLoader_OpenUpcoming` looks it up again when it opens the file. Neither takes `MediaPlayer_mutex`. If the list changes between `MediaPlayer_PlayIndex` and these lookups, another song can play (seen in the emulator).

`MediaPlayer_SetCurrentIndex` calls `MediaPlayer_FinishCurrentTrack` before it stores the new index. With bit 0 of `MediaPlayer_finish_flags` set, that call removes the finished entry from the list. The new index is stored as it was passed. If the removed entry came before it, the index then points one entry too far (read from code).

`AudioWorker_QueueResume` turns the output on. `MediaPlayer_Resume` queues it while `MediaPlayer_play_state` is 2.

`AudioWorker_WaitUntilIdle` can run with `MediaPlayer_mutex` held. `MediaPlayer_AdvanceTrack` does so at the end of a list, through `MediaPlayer_Stop`. The worker, the track loader and the decoder and read tasks have no path to a function that takes this mutex. This is read from code. The wait has no timeout. The calling task stands still until the worker has applied its commands.

To test for pending commands and return at once, call `AudioWorker_IsQueueEmpty` and then read `AudioWorker_idle`. Both are 1 when every command is handled. A stop drops a load queued before it. The order matters, because the worker clears `AudioWorker_idle` before it empties the queue. A load that `MeCCATrackLoader_PlayIndex` only stored counts as handled.

## EQ

`Audio_SetEQPreset` forwards to `EQ_SetDspPreset`, which stores the preset, reloads coefficients with `EQ_LoadPresetCoefficients` and resets every biquad history. Presets 1 to 22 have coefficient banks for 44.1 and 48 kHz. Preset 0, or any other rate, bypasses the EQ. During playback only `EQ_LoadPresetCoefficients` writes `ThreeBandEQ_enabled` (`Audio_InitEffectsChain` clears it once): set for a nonzero preset at a supported rate, clear otherwise. Every nonzero preset has at least one active stage. Unused stages are -1 in the stage map, which sets `EQStage_bypass`. Flat is preset 8, not a bypass: one unity-magnitude all-pass stage (b0 = 1, b1 and b2 equal to a1 and a2) and two bypassed ones, so the EQ keeps its latency and phase on Flat.

`EQ_ResetAllBiquadStates` (`EQ_Reset_slot`) has two callers, `EQ_SetDspPreset` and `EQ_SetSampleRate`. The preset is sent at each track start, gapless transitions included: when `MediaTrack_state` goes from 0 to 3 (from `MediaPlayer_PlayIndex` or `MediaPlayer_AdvanceTrack`), `MediaTrack_ApplyPlaybackSettings` calls `MediaTrack_ApplyEQ`, which sends `AudioProperty_EQPreset` through `Audio_SetProperty` on the media task. `EQ_SetDspPreset` resets even for an unchanged preset, so histories clear at every track start. The output queue is not flushed: on a gapless album the reset lands where the new track's first buffer enters the chain, a few buffers off the exact boundary. Changing the preset in Settings takes the same path (`MediaPlayer_ApplyEQSettingsId`). A seek goes through `Audio_RepositionDecoder`, which clears or rebuilds the queue and repositions the decoder but leaves the effects alone, so histories keep the pre-seek tail. Pause and resume touch neither.

`EQ_ProcessThreeBiquadsInPlace` runs up to three stereo biquads (`EQ_ProcessBiquadStereoS16`) in place. Coefficients are signed Q8.24, accumulation is 64-bit, and each active stage saturates to S16. The post-effects gain runs after the EQ and cannot undo its clipping; precut has to act before the first stage. Across the 22 presets the largest boost is about +7.4 dB, a low-frequency peak near 90 Hz. No preset applies an overall precut. A loud track on a boosting preset therefore clips at the stage saturation.

The presets are two tables of `EQ_PresetCount` rows, Off first. `EQ_PresetIds` holds each row's settings id, `EQ_Presets` its name and preview resource ids (`EQPreset_name`, `EQPreset_preview`). Settings ids run from `EQ_SettingsId_First` to `EQ_SettingsId_Last`, with `EQ_SettingsId_Off` and `EQ_SettingsId_Flat`. `EQ_SettingsIdToDspPreset` maps a settings id to the preset `EQ_SetDspPreset` takes. `EQ_SettingsIdToMenuIndex` and `EQ_MenuIndexToSettingsId` convert between settings id and row. Readers hold the table addresses as literals (`EQ_MenuIds_literal`, `EQ_SettingsIds_literal`, `EQ_PreviewTable_literal`, `EQ_NameTable_literal`, `EQ_ResourceTable_literal`) and the row count as immediates (`EQ_DspCount_word`, `EQ_PreviewCount_word`, `EQ_NameCount_word`, `EQ_SettingsCount_word`, `EQ_ProviderCount_word`, `EQ_ResourceCount_word`).

The setting is stored as a row index under `Preference_EQMenuIndex` (typed preference methods) and as a settings id in `PreferencesFile_eq_settings_id`. `Settings_SetEQPreset` stores the chosen row's settings id and applies it through `MediaPlayer_apply_eq_settings_id_method`. `MediaPlayer_GetEQSettingsId` and `MediaPlayer_GetEQMenuIndex` read it back.

`MediaTrack_ApplyEQ` runs for a track that `MediaTrack_IsReady` accepts. At `EQ_TrackPreset_call` it reads the track's own settings id (`MediaItem_GetEQSettingsId`, from `MediaRecord_eq_settings_id`). A nonzero id replaces the player's unless the player's is Flat. The result goes through `EQ_SettingsIdToDspPreset` to the audio task.

The effect record is a `ThreeBandEQ`: `ThreeBandEQ_sample_rate`, `ThreeBandEQ_enabled`, `ThreeBandEQ_preset` and three `EQStage` records at `ThreeBandEQ_stages`, each with coefficients, four history words per channel and a bypass flag. `ThreeBandEQ_vtable` carries reset and process (`EQ_Reset_slot`, `EQ_Process_slot`). `EQ_SetDspPreset` and `EQ_SetSampleRate` call `EQ_LoadPresetCoefficients` at `EQ_SetPreset_Load_call` and `EQ_SetRate_Load_call`. `AudioMixer_Get` returns the mixer whose `AudioMixer_effects` context holds the EQ at `AudioEffectsContext_eq`.

## Volume and Sound Check

Neither acts on the PCM. The volume lives in the `Volume_Get` controller. `Volume_Apply` (`Volume_apply_method`) clamps the level to `Volume_limit`, to `Volume_GetRegionalCeiling` and, until the high-volume warning is acknowledged, to 168, stores it in `Volume_current`, multiplies it by `Volume_track_adjustment` and sends the result (0 to 255) as channel 0 through `Audio_SetOutputLevel` to `AudioMixer_SetOutputLevel`, which calls the output device's `AudioOutputDevice_set_level_method`. `MediaTrack_ApplyVolumeAdjustment` sets the adjustment from `MediaRecord_volume` (1.0 when absent, at most 2.0) at every track start and reapplies the volume.

`MediaTrack_ApplyPlaybackSettings` applies Sound Check right after the EQ preset when enabled: `MediaRecord_sound_check` becomes an amplitude ratio, clamped to ±12 dB, converted to whole dB and sent through `AudioMixer_SetSoundCheckGain` to the device's `AudioOutputDevice_set_sound_check_method` (`AudioOutputDevice_SetSoundCheckGain` for headphones), which passes it to the codec driver. Both therefore act in hardware, after `AudioOutputQueue_Get_call` and `Audio_FillOutputBuffer`. The only software scaling after the queue is `AudioMixer_MixOutputBuffer`, which multiplies by the mixer's own Q15 levels (the ones `GameAudio_SetMixerLevel` ramps for games; unity skips the multiply) before adding the game and tone channels. TODO: trace those levels during stock music playback.

## Playing an own sound

`AudioService_PlaySound(AudioService_Get(), sound, on_end, context)` mixes a PCM sound into the output. It works outside a game.

1. Reserve `GameSound_bytes` and call `GameSound_Construct`.
2. Set `GameSound_data`, `GameSound_byte_count`, `GameSound_sample_rate`, `GameSound_channels` and `GameSound_bits_per_sample`.
3. Call `AudioService_PlaySound`.

Keep the record and the samples until the sound has ended. `on_end` runs on the output task and has to return at once. Pass one for every sound: a voice can keep the callback of an earlier sound. `on_end` does not come when another sound takes the voice (there are `AudioMixer_VoiceCount`). `GameSound_attached` is 0 then. After `AudioService_StopSound`, wait before you free the samples. Stop a sound only once.

Set `GameSound_next` to play sounds one after the other. `GameSound_tail_ms` adds silence after a sound. `GameSound_duck_level` and `GameSound_duck_ms` in the first sound lower the music for the whole chain. `on_end` comes once, with the first sound. Apple's prompts use level 0x1000 and 500 ms. For Apple's English voices and phrases from files see [voice-prompts.md](voice-prompts.md).

`ClickSounds` holds the samples of the click. A change counts only before the first click.

`WavWriter_Open`, `WavWriter_Write` and `WavWriter_Close` write a WAV file. Call `WavWriter_Open` once per file: a second call fails and clears the sizes in the header.

## Alarm tones

Each file in `iPod_Control/Tones` is a tone of the alarm clock. The first line is its name. Every other line is a frequency in hertz, a space and a length in milliseconds. A frequency of 0 is a rest. The list takes 19 files besides Beep, and a tone takes `Tone_MaxNotes` notes.

Own sounds with and without music, a WAV file and a tone file worked on stock 2.0.5 in the emulator. TODO: hear a tone file on an iPod.

## Codec chip

The firmware has drivers for two codecs and reaches the active one through `AudioCodec_ActiveOps`. `AudioCodec_SetRouteViaOps` selects inputs and outputs with `AudioCodecRoute_*` bits. These are the levels of codec id 0x4253:

| Output | Level 0 | Level 255 |
|---|---|---|
| Headphones | -60 dB | 2 dB |
| Line out | -60 dB | 0 dB |

Sound Check adds whole dB to both. According to Rockbox the codec has tone controls, a limiter and a beep generator. OSOS never writes their registers. `AudioCodec_SetRoute` powers the signal processor down for every route without `AudioCodecRoute_AnalogInput`.

## MP4 seek

`MediaPlayer_Seek` reaches the stream through `MediaStream_seek_method` (`MediaStream_Seek_slot`). `MediaStream_Seek` moves a target at or past `MediaStream_duration_ms` back to `MediaStream_duration_ms` minus `MediaStream_SeekEndMarginMs` when the duration is longer than that margin, resets the track slots and calls the parser at `MediaStream_parser` through `MediaParser_seek_to_time_method`. For MP4 that is `MP4Parser_SeekToTime` (`MP4Parser_SeekToTime_slot`), which rejects targets past `MP4Parser_duration_ms`, seeks the primary track with `MP4Parser_SeekPrimaryTrack`, then the audio track at `MP4Parser_audio_track` with `MP4Parser_SeekAudioTrack`.

`MP4Parser_SeekAudioTrack` has no index. It advances the `MP4Track` one sample per pass, adding each `MP4Track_time_to_sample` delta to `MP4Track_presentation_time` and `MP4Track_decode_time`, until the presentation time reaches the target in `MP4Track_timescale`. A target behind the current sample restarts from sample 1. Sample size, sample-to-chunk and chunk offset tables are read through windows that `MP4Parser_LoadSampleSizeWindow`, `MP4Parser_LoadSampleToChunkWindow` and `MP4Parser_LoadChunkOffsetWindow` refill from the file (`MP4_SampleSizeWindow`, `MP4_SampleToChunkWindow`, `MP4_ChunkOffsetWindow` entries at a time) with `MP4Parser_ReadBigEndianWords`. The time-to-sample table is read once when the track opens, at most `MP4_TimeToSampleWindow` entries, and never refilled. `MP4Parser_LoadTrackEdit` keeps `MP4Track_edit_media_start`, `MP4Track_edit_media_end` and `MP4Track_edit_duration` for the current edit, converting durations with `Runtime_UDiv64`. `MP4Parser_ReadSamples` is the playback read path, split into `MP4Parser_ReadAudioTrackSamples` and `MP4Parser_ReadPrimaryTrackSamples`.

The seek walk and the audio read path sign-extend only the low word of `MP4Track_decode_time` when comparing it with the edit bounds (`MP4Parser_SeekEditEndTest_word`, `MP4Parser_ReadEditStartTest_word`, `MP4Parser_ReadEditEndTest_word`). A file with an edit list therefore stops at 2^31 ticks: 13:31:35 at 44.1 kHz, 12:25:39 at 48 kHz. A seek replacement enters at `MP4Parser_SeekAudioTrack_entry`, which only the audio task runs.

## Gapless trim

`MeCCADecoder_Configure` trims a track when `MeCCADecoder_HasGaplessInfo` accepts it. That needs a nonzero `MediaRecord_sample_count`, which must fit in 32 bits together with `MediaRecord_postgap`. The importer ignores the 16-bit value at mhit +0x100 that libgpod calls the gapless track flag, so the trim works without it.

The decoder drops the first `MediaRecord_pregap` samples plus `MeCCADecoder_codec_delay`, and stops after `MediaRecord_sample_count` samples.

An MP4 edit list works on whole packets. `MP4Parser_ReadAudioTrackSamples` leaves out each packet that starts before the edit's media time and keeps every other packet whole. For AAC with 1024 samples per packet and a media time of 1024, that leaves out exactly the first packet. The decoder counts its position from the first packet that is kept, so a pregap in the iTunesDB comes on top of what the edit list dropped (read from code).

## EU volume policy

Volume runs from 0 to 256. `Platform_HasRegionalVolumeLimit` tests bit 0 of the imported SysInfo flags. `Platform_UsesVolumeWarningPolicy` tests bit 7 (`VolumePolicy_RegionTest_word`), else a stored override byte. The policy selects the EU Volume Limit screens (`VolumeLimitEU`, `SettingsMenuEU`), the high-volume warning, exposure counting and the startup clamp. `Volume_GetRegionalCeiling` returns 256 unless bit 0 or the policy is set; then 168 with EU Volume Limit on and 222 with it off (`Volume_EUOffCeiling_word`). `Volume_GetDefaultLimit` returns 222 under the same condition, else 256 (`Volume_EUDefaultLimit_word`). An iPod with bit 0 alone is held at 222 with no screen to change it.

`VolumePolicy_IsWarningAcknowledged` reports acknowledged when the policy test fails (`VolumePolicy_WarningPolicyTest_word`). `VolumePolicy_AcknowledgeWarning` and `VolumePolicy_ClearWarningAcknowledgment` change the answer. `VolumePolicy_Save` keeps it on the disk as the file `iPod_Control/Device/allow high volume`. `Preferences_LoadAndMigrate` clamps the saved volume only under the policy (`Volume_StartupClampTest_word`).

`MediaPlayer_FinishCurrentTrack`, on track change and stop, resets the warning once exposure passes 18 hours (`VolumeExposure_TrackFinishTest_word` is the policy branch). `MediaPlayer_PostVolumeExposureLimitEvent`, the exposure callback after 20 hours, posts event 5, which lowers the volume. Neither depends on the EU Volume Limit setting.

## Voice recording

`MicrophoneManager_Get` keeps the attached microphones. A headset uses input `MicrophoneInput_Headset`, a microphone on the dock connector uses `MicrophoneInput_Dock`. The Voice Memos row shows while `VoiceMemos_HasMicrophone` or `VoiceMemos_GetRecordingCount` returns a value other than 0.

A recording goes through these steps:

1. `MicrophoneManager_StartRecording` calls `Recorder_Start`. It opens the file, reserves the memory of `RecordingBuffer` and turns the audio input on.
2. `RecordingBuffer_Append` collects the samples in blocks of 0x80000 bytes and wakes the writer when little room is left.
3. The writer task runs `Recorder_WritePending`, which converts the blocks and writes them to the file.
4. `Recorder_Stop` wakes the writer for the rest, turns the input off and sets `Recorder_release_buffer`.
5. The writer closes the file and gives the memory back when `Recorder_release_buffer` is set.

Step 4 has a race. The writer can finish before `Recorder_Stop` sets `Recorder_release_buffer`. The memory then stays reserved, and songs and memos stay at 0:00 without sound until a restart. This was seen in the emulator with a fast disk. TODO: test it on an iPod with flash storage.

`RES_VoiceMemos_Screen` starts the recording when its layout is shown (`VoiceMemosController_StartOnShown`). `VoiceMemos_ToggleRecording` pauses and resumes it. The `VoiceMemos_elapsed_*` fields change once a second. Call `VoiceMemos_RefreshElapsed` for the exact time.

### Pause, save and delete

The stock keys and the pause menu work like this:

| Where | Input | Effect |
|---|---|---|
| recording screen | Menu or Play | pauses and opens `RES_VoiceMemos_Context_Menu_Screen` |
| recording screen | Menu held | saves, then `Navigator_PopToMainScreen` |
| pause menu | Menu, Play or Resume | `VoiceMemosMenu_Resume` |
| pause menu | Menu held | saves, then `Navigator_PopToMainScreen` |
| pause menu | Stop and Save | saves, then pops to `RES_VoiceMemos_Main_Menu_Screen` |
| pause menu | Delete | `VoiceMemos_DiscardRecording`, then pops to `RES_VoiceMemos_Main_Menu_Screen` |

The event tables of the layouts change the screens. The action handlers only change the recording.

To save or delete from the recording screen and return to the list:

1. Call `VoiceMemos_FinishRecording(memos, 1)` or `VoiceMemos_DiscardRecording(memos)`. The first deletes a recording below one second.
2. Check with `Navigator_has_screen_method` that `RES_VoiceMemos_Main_Menu_Screen` is open.
3. Call `Navigator_PopToScreen(RES_VoiceMemos_Main_Menu_Screen, 1, 0)`. The disk full alert uses the same call.

`VoiceMemosMenu_Resume` waits two seconds before it resumes. It holds the disk during that time. The recorder does not need the wait: `Voice_ResumeRecording` clears `Recorder_paused`, and the writer takes its own disk hold for each block. `VoiceMemos_ToggleRecording` therefore resumes at once, and two quick calls pause and resume. The purpose of the wait is unverified. When the pause menu closes within the two seconds without a resume, no code ends the disk hold. `TaskMessage_PostEndAfter(TaskMessageClient_ResumeRecording, 0)` ends it.

A deleted recording can come back after the next library load. `VoiceMemos_DiscardRecording` deletes the file while the writer task can have it open. A FAT disk refuses this with `FileStatus_AccessDenied`, and the firmware ignores the result. In the emulator this happened with recordings above about 6 seconds at `VoiceMemosQuality_Low`. On an HFS+ disk no test for an open file was found, so the writer can write to blocks that are free. To delete safely, wait until `WavWriter_open` at `Recorder_writer` is 0. The next recording opens another file with the same writer.

### Start a recording from another screen

`VoiceMemosMainMenu_StartRecording(controller)` works with any screen controller on top. Open `RES_VoiceMemos_Main_Menu_Screen` first. The pause menu, the disk full alert and the removal of the microphone pop to that screen, and [the iPod panics when it is not open](ui.md#navigation).

The backlight must be on. With the backlight off the power controller drops `PowerEvent_RecordingOpened`, and the iPod can sleep during a pause.

This section is read from the code.

## FM radio

`RadioModel_Get` returns the state of the radio. `RadioModel_presets` is an `Array` of the region's presets, sorted by frequency. `RadioPresets_Find` returns NULL when the frequency has no preset. `RadioModel_Start` sets the state to playing even without a tuner, so check `RadioModel_IsTunerAttached` first.

A scan belongs to `RES_Radio_Screen`. Its controller seeks again every 3 seconds until the next action. The radio plays on after the screen closes.

Presets exist twice: in `RadioModel_presets` and in the tuner's `RadioStations` of the region. `RadioModel_SaveFile` writes the tuner's lists, so a new preset has to go into both. Set `RadioModel_presets_changed` to have the file written. The file holds frequencies and no names.

A seek that finds nothing leaves `RadioTuner_seeking` at 1 and posts no radio event. The answer still reaches the observers of notification topic 7, as packet 0x13 with the frequency 0xffffffff.

The radio never passes through the iPod's digital audio. `AudioCodec_SetRoute` sends the codec's analog input to the headphones. `RadioTuner_*` controls the tuner over iAP lingo 7. A command counts as done when the tuner answers. `IAPTuner_HandlePacket` drops an answer that no request is waiting for.
