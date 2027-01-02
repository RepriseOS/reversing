/* SPDX-License-Identifier: GPL-3.0-only */
/* Generated from the symbols file for OSOS 2.0.5. */
#pragma once

#define OSOS_VERSION "2.0.5"
#define OSOS_RUNTIME_BASE 0x08000000
#define OSOS_RUNTIME_FILE_OFFSET 0x0000b798
#define OSOS_NATIVE_HEAP_BASE 0x08b3b1b0

#ifndef __ASSEMBLER__
#include <stdint.h>

struct AudioEffectsContext;
struct ChapterData;
struct ChapterIndex;
struct DateTime;
struct DirectoryIterator;
struct EGLNativeWindow;
struct GameFileRequest;
struct GameImageFormat;
struct GameInputEvent;
struct GameUser;
struct MediaEntry;
struct MediaItem;
struct MediaList;
struct MediaTrack;
struct Mem;
struct NativePath;
struct NativeString;
struct SearchRow;
struct ThreeBandEQ;
struct sqlite3;
struct sqlite3_blob;
struct sqlite3_context;
struct sqlite3_stmt;
struct sqlite3_vfs;
struct z_stream_s;

int AIFFParser_Close(void *parser);
void *AIFFParser_Construct(void *parser);
int AIFFParser_GetInfo(void *parser, void *out_info);
int AIFFParser_Open(void *parser, const char *path);
void ATA_BuildTaskFile(void *task_file, uint32_t lba, uint32_t count, uint32_t select);
void ATA_BuildTaskFile48(void *task_file, uint32_t lba, uint32_t count, uint32_t select);
int ATA_Close(void *drive);
void ATA_EnableInterrupts(void *drive, int enable);
int ATA_EnableReadAhead(void *drive);
int ATA_EnableSmart(void *drive);
int ATA_EnableWriteCache(void *drive);
int ATA_FlushCache(int reopen);
int ATA_GetCommandError(void *drive);
int ATA_GetPowerState(uint32_t *out_powered);
void ATA_HandleInterrupt(void);
int ATA_IdentifyDrive(void *drive, void *buffer);
int ATA_Init(void);
int ATA_Open(uint32_t unit, void **out_drive);
int ATA_ReadDataRegister(volatile const uint16_t *reg, uint16_t *out_value);
int ATA_ReadPio(void *drive, void *buffer, uint32_t count);
int ATA_ReadRegister(volatile const uint8_t *reg, uint32_t *out_value);
int ATA_ReadSectors(void *drive, uint32_t lba, uint32_t count, void *buffer);
void ATA_ResetDrive(void);
int ATA_RunDma(void *drive);
int ATA_SelectDrive(void *drive);
int ATA_SelectTransferMode(void *drive);
int ATA_SendCommand(void *drive, const void *task_file);
uint32_t ATA_SetPower(int on);
int ATA_SetTiming(void *drive, uint32_t pio_mode, uint32_t multiword_mode, uint32_t ultra_mode, uint32_t clock_khz);
int ATA_SetTransferMode(void *drive, uint32_t mode);
void ATA_SetupDma(void *drive, const void *buffer, uint32_t sectors, int write, int mode);
int ATA_Standby(int reopen);
void ATA_WaitInterrupt(void *drive, uint32_t mask);
int ATA_WaitNotBusy(void *drive, uint32_t milliseconds);
int ATA_WriteDataRegister(volatile uint16_t *reg, uint32_t value);
int ATA_WritePio(void *drive, const void *buffer, uint32_t count);
int ATA_WriteRegister(volatile uint8_t *reg, uint32_t value);
int ATA_WriteSectors(void *drive, uint32_t lba, uint32_t count, const void *buffer);
int ATA_WriteTaskFile(void *drive, const void *task_file, int ignore_open);
int ATA_WriteTaskFile48(void *drive, const void *task_file);
int AVSManager_Drain(void *manager);
void *AVSManager_Get(void);
int AVSManager_QueueFrame(void *manager, void *surface);
void AVSManager_ReleaseFrame(void *manager);
int AVSManager_RunFrames(void *manager);
void AVSManager_SetOutput(void *manager, uint32_t output);
void AVSManager_ShowFrame(void *manager, void *surface);
void AVSManager_TakeFrame(void *manager, void **out_surface);
int AVSManager_UpdateClock(void *manager);
int AboutAccessory_HandleEvent(void *self, void *event);
void *AccessoryEqualizer_Get(void);
uint32_t AccessoryEqualizer_GetPresetCount(void *equalizer);
void AccessoryEqualizer_GetPresetName(void *out, void *equalizer, uint32_t index);
void AccessoryEqualizer_OnNotification(void *observer, uint32_t topic, uint32_t arg, const uint8_t *data, uint32_t bytes);
int AccessoryEqualizer_SetPreset(void *equalizer, int index);
void *AccessoryManager_Get(void);
void AccessoryManager_OnNotification(void *observer, uint32_t topic, uint32_t arg, const uint8_t *data, uint32_t bytes);
void *AccessoryStatus_Get(void);
uint8_t AccessoryStatus_IsVideoAccepted(void *status);
void AccessoryStatus_SetTVConnection(void *status, uint32_t connection);
void AccessoryStatus_SetTVStandard(void *status, uint32_t standard);
void AccessoryStatus_SetVideoAccepted(void *status, uint8_t accepted);
void AccessoryStatus_SetVideoFit(void *status, uint32_t fit);
void AccessoryStatus_SetWideScreen(void *status, uint32_t wide);
int Accessory_SetPowerMode(int mode);
uint32_t AlarmPropertiesScreen_Activate(void *controller, uint32_t entering);
uint32_t AlarmPropertiesScreen_Deactivate(void *controller, uint32_t leaving);
uint32_t AlarmProperties_Activate(void *controller, uint32_t entering);
uint32_t AlarmProperties_Deactivate(void *controller, uint32_t leaving);
int AlarmProperties_DispatchAction(void *controller, const char *action, uint32_t argument);
void *AlarmTones_FindByName(void *tones, const struct NativeString *name);
void AlarmTones_GetName(struct NativeString *out_string, void *tones, int index);
void AlarmTones_Load(void *tones);
void AlarmTones_Play(void *tones, struct NativeString *name);
int AlarmTriggered_HandleLeaveAlarm(void *controller);
int Alarm_Advance(void *alarm);
uint32_t Alarm_GetFireTime(const void *alarm);
void *Alarm_Init(void *alarm, uint32_t argument);
int Alarm_Serialize(void *alarm, void *stream, int write);
int AlarmsService_AddAlarm(void *service, void *alarm);
int AlarmsService_AdvancePastAlarms(void *service);
int AlarmsService_CreateAlarm(void *service);
void AlarmsService_DeleteAlarmAt(void *service, int index);
void *AlarmsService_FindNextAlarm(void *service);
void *AlarmsService_Get(void);
void *AlarmsService_GetAlarmAt(void *service, uint32_t index);
void *AlarmsService_GetSelectedAlarm(void *service);
int AlarmsService_GetSelectedIndex(void *service);
int AlarmsService_HoldSelectedAlarm(void *service, int hold);
int AlarmsService_IsBlocked(void *service);
void AlarmsService_Load(void *service);
void AlarmsService_MoveToTriggered(void *service, void *alarm);
void AlarmsService_RearmTriggered(void *service);
int AlarmsService_ReleaseHeldAlarm(void *service);
void AlarmsService_RemoveAlarm(void *service, void *alarm);
void AlarmsService_RemoveCalendarAlarms(void *service);
int AlarmsService_Save(void);
int AlarmsService_ScheduleNextAlarm(void *service);
int AlarmsService_SelectAlarm(void *service, int index);
void AlarmsService_SelectSleepTimer(void *service, uint32_t choice);
int AlarmsService_SetProperty(void *service, uint32_t type, uint32_t property, const void *value);
void AlarmsService_SetSelectedLabel(void *service, uint32_t label);
void AlarmsService_SetSelectedPlaylist(void *service, int playlist);
void AlarmsService_SetSelectedRepeat(void *service, uint32_t frequency);
int AlarmsService_SetSelectedTime(void *service, const struct DateTime *time);
void AlarmsService_SetSelectedTone(void *service, int tone);
void AlarmsService_SnoozeTriggered(void *service);
int AlarmsService_SyncFile(void *service, int save);
int AlarmsService_ToggleSelectedAlarm(void *service);
int AlarmsService_Trigger(void *service, uint32_t reason);
void *AlbumArtworkProvider_Create(uint32_t source_kind, uint32_t selector);
int AlbumArtworkProvider_GetImageLocation(void *provider, uint32_t artwork_id, int format_id, struct NativePath *out_path, uint32_t *out_offset, uint32_t *out_bytes, uint8_t *out_flags);
void AlbumGroupVector_Append(void *vector, const void *row);
void AlbumGroupVector_InsertRange(void *vector, void *position, const void *begin, const void *end);
int AlbumsController_ApplyRequestedAlbum(void *controller, int entering);
int AlbumsController_SelectRow(void *controller, int index, int reset_selection);
void AnalogClockView_Draw(void *view);
void AnalogClockView_DrawHand(void *view, void *context, const int32_t *rect, void *const *pictures, int angle, const uint8_t *color, const int32_t *offset, int full_quarter);
void AnimationBlend_Bind(void *blend, void *progress, void *start, void *end);
void *AnimationBlend_Construct(void *memory, void *progress, void *start, void *end);
void AnimationBlend_SetProgress(void *blend, void *progress);
void AnimationBlend_Update(void *blend);
void *AnimationConstant_Construct(void *memory, int32_t value);
void AnimationEaseIn_Bind(void *ease, void *input, void *exponent);
void *AnimationEaseIn_Construct(void *memory, void *input, void *exponent);
void AnimationEaseIn_Update(void *ease);
void AnimationEaseOut_Bind(void *ease, void *input, void *exponent);
void *AnimationEaseOut_Construct(void *memory, void *input, void *exponent);
void AnimationEaseOut_Update(void *ease);
void *AnimationEndAction_Construct(void *action, uint32_t animation_id, void *view, uint8_t kind);
void *AnimationEndAction_ConstructWithTemplate(void *action, uint32_t animation_id, void *view, uint8_t kind, uint32_t template_id);
void *AnimationEndAction_ConstructWithWindow(void *action, uint32_t animation_id, void *view, void *window, uint8_t kind);
void *AnimationEndAction_Run(void *action);
void *AnimationManager_Get(void);
void AnimationManager_Link(void *manager, void *node);
void AnimationManager_Unlink(void *manager, void *node);
void AnimationManager_Update(void *manager, uint32_t now_ms);
void AnimationNode_Release(void *node);
void AnimationNode_Retain(void *node);
void AnimationScale_Bind(void *scale, void *input, int32_t factor);
void AnimationScale_Update(void *scale);
void AnimationScheduler_Add(void *scheduler, void *animation);
void AnimationScheduler_Finish(void *scheduler, uint32_t animation_id);
void *AnimationScheduler_Get(void);
void AnimationScheduler_ReapFinished(void *scheduler);
void AnimationScheduler_SetEndFunction(void *scheduler, uint32_t animation_id, void (*function)(uint32_t animation_id));
void AnimationSequence_Bind(void *sequence, uint32_t start_ms, uint32_t count, const uint32_t *durations_ms, void *const *nodes);
void *AnimationSequence_Construct(void *memory);
void *AnimationTimer_Construct(void *memory, uint32_t start_ms, uint32_t duration_ms, uint32_t repeat_mode, void *callback, void *callback_context);
void Animation_AddNode(void *animation, void *node);
void Animation_AddProperty(void *animation, uint32_t property, void *node, int argument);
void *Animation_Construct(void *memory, void *view, void *window, void *input);
void AppDataLoader_LoadService(void *task, uint32_t service_id, uint32_t argument);
void AppDataLoader_StartAll(void);
void AppDataLoader_StartService(uint32_t service_id);
void AppDataService_BuildFontGlyphs(void *service, uint32_t kind);
void AppDataService_PreloadScreenGlyphs(void *service, uint32_t screen);
void App_ApplyPreferences(void *app);
void App_ApplyVolume(void *app, uint32_t level);
void App_BeginMusicLoading(void *app);
void App_BeginVolumeLimitEdit(void *app, void *controller);
int App_CancelLoadingForDiskMode(void *app);
void App_CancelVolumeLimitEdit(void *app);
void App_ClickForWheelMotion(void *app, int motion);
int App_CommitVolumeLimitEdit(void *app);
void App_EnterDiskMode(void *app);
void App_ExitDiskMode(void *app);
int App_FinishLibraryLoad(void *app);
void App_FinishVolumeLimitEdit(void *app);
uint32_t App_GetBatteryLevel(void *app, int allow_drop);
uint32_t App_GetChargeState(void *app);
void App_HandleDiskGranted(void *app);
void App_HandleDiskModeRequest(void *app);
void App_HandlePlayStateChanged(void *app);
void App_HandleReloadTimer(void *app);
int App_IsExternalPowerConnected(void *app);
int App_IsVolumeLimitOff(void *app);
void App_NotifyPowerStatus(void *app);
void App_PollDiskModeEntry(void *app);
void App_PollMusicLoading(void *app);
void App_PrepareDiskMode(void *app);
void App_PreviewVolumeLimit(void *app, uint32_t limit);
void App_RefreshAfterDiskMode(void *app);
void App_RefreshLibraryCounts(void *app);
void App_RefreshSongCount(void *app);
int App_RemoveOnTheGoEntry(void *app, uint32_t row);
void App_ResetLibraryRefs(void *app);
void App_SetChargingMode(void *app, uint32_t charging);
void App_SetDiskModeFlag(void *app, int on);
uint32_t App_SetDiskModeState(void *app, uint32_t state);
void App_SetVolumeLimit(void *app, uint32_t limit);
void App_ShowChargingScreen(void *app);
void App_ShowDiskModeScreen(void *app);
void App_StartMusicLoading(void *app);
void App_StartVolumeLimitTimer(void *app);
void App_StepVolumeLimitDown(void *app, uint32_t delta, int click);
void App_StepVolumeLimitUp(void *app, uint32_t delta, int click);
void App_StoreBrightness(void *app, int value);
void App_SyncCurrentItem(void *app);
void Array_Clear(void *array);
void Array_CopyElement(void *array, int index, void *out);
void *Array_ElementAddress(void *array, int index);
void *Array_ElementAt(void *array, int index);
uint32_t Array_ElementBytes4(void *array);
uint32_t Array_ElementBytesField(void *array);
int Array_Find(void *array, const void *value);
int Array_GetAt(void *array, int index, void *out);
int Array_InsertAt(void *array, int index, const void *value);
int Array_Remove(void *array, const void *value);
int Array_RemoveAt(void *array, int index);
int Array_SetAt(void *array, int index, const void *value);
int ArtistsController_ApplyRequestedArtist(void *controller, int entering);
int ArtistsController_SelectRow(void *controller, int index, int reset_selection);
void *ArtworkDatabase_AddThumbLocationCache(void *database, uint32_t format);
void *ArtworkDatabase_Create(void *argument);
void ArtworkDatabase_Destroy(void *database);
void *ArtworkDatabase_FindById(void *database, uint32_t artwork_id);
void *ArtworkDatabase_FindForRecord(void *database, void *record);
void *ArtworkDatabase_GetAlbumAt(void *database, uint32_t index);
void *ArtworkDatabase_GetFirstAlbum(void *database);
int ArtworkDatabase_IsValid(const void *database);
int ArtworkDatabase_ReadAlbumList(void *reader);
int ArtworkDatabase_ReadImageList(void *reader);
int ArtworkDatabase_ReadImageThumbs(void *reader, void *image, uint32_t count, uint32_t flags);
void ArtworkFormat_Describe(struct GameImageFormat *out, int16_t format_id);
void ArtworkFormat_DescribeIndex(struct GameImageFormat *out, int index);
int ArtworkFormat_IdForIndex(int index);
void *ArtworkImageData_Construct(void *data, void *thumb, int16_t format_id, uint8_t mode);
void ArtworkImageData_Load(void *data, void *pool);
void *ArtworkImage_AddThumb(void *image, uint32_t format, uint32_t time);
void *ArtworkImage_FindThumb(void *image, uint32_t format);
void *ArtworkImage_FindThumbAtTime(void *image, uint32_t format, uint32_t time);
int ArtworkImage_IsValid(const void *image);
void *ArtworkLibrary_Construct(void *library, uint8_t mode);
void *ArtworkLibrary_Create(void);
void ArtworkLibrary_DescribeFormat(struct GameImageFormat *out, void *library, int16_t format_id);
int ArtworkLibrary_GetImageLocation(void *library, uint32_t artwork_id, uint32_t format, void *out_path, uint32_t *out_offset, uint32_t *out_bytes);
int ArtworkLibrary_GetImageSize(void *library, uint32_t artwork_id, uint32_t format, int32_t *out_width, int32_t *out_height);
void *ArtworkLibrary_GetTrackArtwork(void *library, uint32_t unused, uint64_t track_dbid);
void ArtworkReflection_GenerateRGB565(const void *reflection, const void *cover);
void ArtworkRenderer_Draw(void *renderer);
void ArtworkRenderer_SetLinearFiltering(void *renderer, int enabled);
int ArtworkSession_Attach(void *session, void *listener);
int ArtworkSession_BindQuery(void *session);
int ArtworkSession_Center(void *session, int absolute, int value);
int ArtworkSession_CenterAtTime(void *session, int position_ms);
void *ArtworkSession_Construct(void *session, const char *name);
void ArtworkSession_Delete(void *session);
void *ArtworkSession_Destroy(void *session);
int ArtworkSession_FillImage(void *session, void *entry, void *out_image, uint8_t *out_available);
int ArtworkSession_GetImage(void *session, void *out_image, int index, uint8_t *out_available, int format);
void ArtworkSession_SetCacheLimit(void *session, uint32_t limit, uint32_t bytes);
int ArtworkSession_SetFormat(void *session, int format);
int ArtworkSession_SetFormats(void *session, int format, int second_format);
int ArtworkSession_Start(void *session);
void ArtworkSession_Stop(void *session);
void ArtworkThumb_Destroy(void *thumb);
void *ArtworkThumb_GetNameCache(void *thumb);
int ArtworkThumb_IsValid(const void *thumb);
int ArtworkThumb_ResolveFilePath(void *thumb, void *out_path, uint8_t *out_missing);
void *ArtworkValue_GetThumbImage(void *value, uint32_t format, int load, uint32_t limit);
int ArtworkValue_IsValid(const void *value);
int ArtworkValue_ListThumbTimes(void *value, uint32_t format, void *out_vector);
int ArtworkWindow_Center(void *window, int absolute, int value);
void AsyncPiezo_OnToneEnd(void);
int AtomContainer_CountChildren(void *container, uint32_t parent, uint32_t type);
int AtomContainer_Create(void **out);
void *AtomContainer_CreateFromMemory(uint32_t bytes, const void *data);
uint32_t AtomContainer_FindChildById(void *container, uint32_t parent, uint32_t type, uint32_t id, int16_t *out_index);
uint32_t AtomContainer_FindChildByIndex(void *container, uint32_t parent, uint32_t type, int16_t index, uint32_t *out_id);
const void *AtomContainer_GetChildData(void *container, uint32_t parent, uint32_t type, int16_t index, uint32_t *out_bytes);
int AtomContainer_Insert(void *container, uint32_t parent, uint32_t type, uint32_t id, int16_t index, uint32_t bytes, const void *data, uint32_t *out_offset);
void AtomContainer_Release(void *container);
void *AudibleParser_Construct(void *parser);
int AudibleParser_GetInfo(void *parser, uint8_t *info);
int AudibleParser_Open(void *parser);
int AudioCodec_GetRateViaOps(uint32_t *out_rate);
int AudioCodec_Init(uint32_t mode);
int AudioCodec_InitViaOps(uint32_t mode);
void AudioCodec_ReadRegister(uint8_t reg, uint16_t *out);
uint32_t AudioCodec_RoundRate(uint32_t rate);
int AudioCodec_SelectOps(uint32_t id);
int AudioCodec_SetAnalogPlaybackViaOps(int on);
int AudioCodec_SetHeadphoneLevelViaOps(uint32_t level);
int AudioCodec_SetLineLevelViaOps(uint32_t level);
int AudioCodec_SetPathViaOps(uint32_t path, int on);
int AudioCodec_SetRate(uint32_t *rate);
int AudioCodec_SetRateViaOps(uint32_t *rate);
int AudioCodec_SetRecordLevelViaOps(uint32_t level);
int AudioCodec_SetRoute(uint32_t route);
int AudioCodec_SetRouteViaOps(uint32_t route);
int AudioCodec_SetSoundCheckViaOps(int decibels);
void AudioCodec_UpdateBits(uint8_t reg, uint32_t mask, uint32_t value);
void AudioCodec_WriteRegister(uint8_t reg, uint8_t value);
int AudioDecoderSlot_Pause(void *slot);
int AudioDecoderSlot_Resume(void *slot);
int AudioDecoder_SelectForCodec(void **slot, const uint8_t *format);
void AudioMixer_EnterDiskMode(void);
void AudioMixer_ExitDiskMode(void);
void *AudioMixer_Get(void);
void AudioMixer_GetMaxOutputFrames(void *mixer, uint32_t *frames);
uint32_t AudioMixer_GetMusicLevel(void);
uint32_t AudioMixer_IsMusicActive(void *mixer);
void AudioMixer_MixOutputBuffer(void *mixer, int16_t *pcm, uint32_t frames);
void AudioMixer_ScaleStereoQ15(void *mixer, int16_t *pcm, uint32_t left_q15, uint32_t right_q15, uint32_t frames);
void AudioMixer_SetMusicActive(void *mixer, uint32_t active);
void AudioMixer_SetOutputLevel(void *mixer, uint32_t level, uint32_t channel);
void AudioMixer_SetOutputRate(void *mixer, uint32_t *rate);
void AudioMixer_SetOutputRate_thunk(void *mixer, uint32_t *rate);
void AudioMixer_SetOutputRoute(void *mixer, uint32_t route);
void AudioMixer_SetOutputRoute_thunk(void *mixer, uint32_t route);
void AudioMixer_SetSoundCheckGain(void *mixer, int16_t gain_db);
int AudioMixer_SetVoiceFormat(void *voice, uint32_t sample_rate, uint32_t bits_per_sample, uint32_t channels);
void AudioOutStateTask_Run(void);
void *AudioOutputDevice_Construct(void *device);
void *AudioOutputDevice_Get(void);
int AudioOutputDevice_SetCaptureCallback(void *device, void *callback);
int AudioOutputDevice_SetFillCallback(void *device, void *callback);
int AudioOutputDevice_SetFormat(void *device, uint32_t *rate);
int AudioOutputDevice_SetSoundCheckGain(void *device, uint16_t gain_db);
int AudioOutputDevice_Start(void *device);
int AudioOutputDevice_Stop(void *device);
void *AudioOutputQueue_Get(void);
int AudioOutputQueue_GetFreeBytes(void *queue, uint32_t *bytes);
uint32_t AudioOutputQueue_GetPlayedMs(void *queue);
void *AudioOutputQueue_Get_thunk(void);
void AudioOutputQueue_HandlePlayedOut(void *queue);
int AudioOutputQueue_Rebuild(void *queue, int keep_position, uint32_t position);
int AudioOutputQueue_Write(void *queue, uint32_t unused, const int16_t *pcm, uint32_t frames, uint32_t unused2, uint32_t tag, uint32_t flags);
int AudioOutputQueue_Write_thunk(void *queue, uint32_t unused, const int16_t *pcm, uint32_t frames, uint32_t unused2, uint32_t tag, uint32_t flags);
void *AudioService_Get(void);
void AudioService_OutputDecodedBlock(void *service);
void AudioService_PlaySound(void *service, void *sound, void (*on_end)(void *sound, void *context, int ended), void *context);
void AudioService_ReleaseAllSounds(void *service);
void AudioService_ReleaseSound(void *service, void *sound);
int AudioService_SetProperty(void *service, struct AudioEffectsContext *context, uint32_t property, const void *value);
void AudioService_SetSpeed(uint8_t mode, int16_t value);
void AudioService_StopSound(void *service, void *sound);
void AudioVoice_MixMono16(void *voice, int16_t *out, const int16_t *mix_in, const void *samples, uint32_t *frames);
void AudioVoice_MixMono16Resampled(void *voice, int16_t *out, const int16_t *mix_in, const void *samples, uint32_t *frames);
void AudioVoice_MixMono8(void *voice, int16_t *out, const int16_t *mix_in, const void *samples, uint32_t *frames);
void AudioVoice_MixMono8Resampled(void *voice, int16_t *out, const int16_t *mix_in, const void *samples, uint32_t *frames);
void AudioVoice_MixStereo16(void *voice, int16_t *out, const int16_t *mix_in, const void *samples, uint32_t *frames);
void AudioVoice_MixStereo16Resampled(void *voice, int16_t *out, const int16_t *mix_in, const void *samples, uint32_t *frames);
void AudioVoice_MixStereo8(void *voice, int16_t *out, const int16_t *mix_in, const void *samples, uint32_t *frames);
void AudioVoice_MixStereo8Resampled(void *voice, int16_t *out, const int16_t *mix_in, const void *samples, uint32_t *frames);
void AudioVoice_Render(void *voice, int16_t *pcm, int32_t frames);
void AudioVoice_SelectFormatMixMethod(void *voice);
void AudioVoice_SetSpeed(void *voice, uint32_t speed, int force);
void *AudioWorker_Get(void);
int AudioWorker_IsQueueEmpty(void *worker);
void AudioWorker_QueueLoad(void *worker, uint32_t index);
void AudioWorker_QueuePause(void *worker);
void AudioWorker_QueuePlay(void *worker, uint32_t index);
void AudioWorker_QueueResume(void *worker);
void AudioWorker_QueueSeek(void *worker, uint32_t position_ms);
void AudioWorker_QueueStop(void *worker);
void AudioWorker_WaitUntilIdle(void *worker);
void Audio_AcquirePCMReadDescriptor(void *manager, uint32_t queue, uint32_t *descriptor);
int Audio_AcquirePCMWriteBuffer(void *manager, uint32_t queue, int16_t **out_pcm, int preserve_pointer);
int Audio_AssignDecodedStream(uint32_t unused, const uint8_t *format, struct AudioEffectsContext **out_context);
void Audio_CommitPCMWriteBuffer(void *manager, uint32_t queue, uint32_t unused, int16_t *pcm, uint32_t frames, uint32_t unused2, uint32_t start_ms, uint32_t flags, uint32_t stream_id);
void *Audio_GetDiagnosticWavCapture(void);
void Audio_GetOutputFrames(struct AudioEffectsContext *context, uint32_t *frames);
uint32_t Audio_GetOutputRoute(void);
void *Audio_GetPCMBufferManager(void);
uint32_t Audio_GetVolumeExposureSeconds(void);
void Audio_OutputDecodedBlock(void *effects_slot);
void Audio_ReleasePCMReadBuffer(void *manager, uint32_t queue, int notify);
int Audio_RepositionDecoder(void *stream, uint32_t position);
void Audio_ResampleMonoS16(void *resampler, const int16_t *input, uint32_t frames, uint32_t *output_frames);
void Audio_ResampleStereoS16(void *resampler, const int16_t *input, uint32_t frames, uint32_t *output_frames);
void Audio_SetEQPreset(struct AudioEffectsContext *audio, uint32_t preset);
void Audio_SetInputFrames(struct AudioEffectsContext *context, uint32_t frames);
int Audio_SetOutputFormat(struct AudioEffectsContext *context, uint32_t rate_hz, uint32_t bits, uint32_t channels);
void Audio_SetOutputLevel(uint32_t level, uint32_t channel);
void Audio_SetPlaybackSource(void *source);
void Audio_SetPostEffectsGainQ15(struct AudioEffectsContext *context, uint32_t gain_q15);
int Audio_SetProperty(void *effects_slot, struct AudioEffectsContext *context, uint32_t property, const void *value);
void Audio_SetResamplerRateRatio(void *resampler, uint32_t source_rate, uint32_t output_rate);
int Audio_SetSourceFormat(struct AudioEffectsContext *context, uint32_t rate_hz, uint32_t bits, uint32_t channels, uint8_t flag);
void Audio_SetSpeed(struct AudioEffectsContext *context, const uint8_t *mode_and_value);
void Audio_StartDiagnosticWavCapture(void *capture, const char *path, uint32_t channels, uint32_t rate, uint32_t bits);
void Audio_StopDiagnosticWavCapture(void *capture);
int AudiobookChapters_SelectRow(void *controller, int row);
int AudiobookSettings_ApplyChoice(void *controller, void *event);
int AudiobookSettings_HandleEvent(void *controller, void *event);
int Audiobooks_BuildAndShowContextualMenu(void *controller);
void BGRA8888_ToRgb565(const void *source, uint16_t *target, int width, int height);
void BGRA8888_ToYuv420(int width, int height, const void *pixels, uint8_t *y, uint8_t *u, uint8_t *v);
int BTree_GetNode(void *control, uint32_t node, void *out_node);
int BTree_ReleaseNode(void *control, void *node);
uint32_t Backlight_BrightnessToPercent(uint32_t brightness);
void *Backlight_Get(void);
uint8_t Backlight_GetState(void);
int Backlight_SetLevel(void *backlight, uint32_t percent);
void Backlight_SetState(uint32_t state);
void *BankResourceService_Construct(void *service, void *parent);
int BankResourceService_GetResource(void *service, uint32_t type, uint32_t id, void **out);
void BankResourceService_RegisterBank(void *service, uint32_t code, void *bank, int select);
void BankResourceService_SelectBank(void *service, uint32_t code);
int BankResourceService_SetResource(void *service, uint32_t type, uint32_t id, const void *data, uint32_t bytes);
uint32_t Base64_DecodeInPlace(char *text, uint32_t bytes);
char *Base64_Encode(const void *data, uint32_t bytes);
uint32_t BatteryGauge_GetLevel(void *gauge, int allow_drop);
uint16_t Battery_AdcToMillivolts(uint32_t raw);
uint32_t Battery_GetChargeFraction(void);
int Battery_GetMillivolts(void);
int Battery_IsPmuReg1aBit0Set(void);
int Battery_RawToStep(uint32_t raw, uint32_t *out_step);
int Battery_ReadAdc(uint32_t *out_raw);
int Battery_ReadStep(uint32_t *out_step);
void Big5_AppendUtf16(uint32_t code, void *units);
void *BitSet_AddUtf8(void *set, const char *text);
void BitSet_Clear(void *set);
int BitSet_Contains(const void *set, uint32_t word, uint32_t bit);
void *BitSet_Destroy(void *set);
void *BitSet_Init(void *set, uint32_t capacity, uint32_t tag);
void BitSet_Set(void *set, uint32_t bit, int value);
void BitmapCache_Draw(void *cache, void *context, const int32_t *source_rect, const int32_t *rect, uint32_t alpha);
void BitmapCache_DrawOnBaseline(void *cache, void *context, const int32_t *point);
void BitmapCache_GetRect(int32_t *rect, void *cache);
void *BitmapCache_Init(void *cache, void *service, uint32_t resource_id);
void BitmapCache_Load(void *cache);
void *BitmapDigitsView_CreateFromDescriptor(void *owner, void *parent, void *event_target, const void *descriptor);
void BitmapShowcaseView_BeforeFrame(void *view);
void BitmapShowcaseView_BeforeFrame_thunk(void *frame_client);
void *BitmapShowcaseView_CreateStep(void *view, const void *source, uint32_t buffer, uint32_t blend);
void BitmapShowcaseView_LoadNext(void *view);
void BitmapShowcaseView_SetStepPixels(int allocate);
void BitmapShowcaseView_ShowNext(void *view);
void BitmapView_Draw(void *view, void *draw_argument, const int32_t *clip);
void BitmapView_InvalidateBitmap(void *view);
void BitmapView_LoadBitmap(void *view);
void BitmapView_SizeToBitmap(void *view);
void Bitmap_AllocatePixels(void *bitmap, const int32_t *rect, uint32_t format, uint32_t a, uint32_t b);
void *Bitmap_Construct(void *bitmap);
void *Bitmap_ConstructWithBounds(void *bitmap, const int32_t *rect, uint32_t format, uint32_t a, uint32_t b, void *heap);
void *Bitmap_Destroy(void *bitmap);
void Bitmap_LoadResource(void *bitmap, const void *resource, uint32_t argument, uint32_t flags);
void Bitmap_SetFromArtworkSessionImage(const void *image, void *bitmap);
void Blit_BlendAlpha(void *state);
void Blit_ConvertFormat(void *state, uint32_t color, const int32_t *fade_rect);
void Blit_CopyRows(void *state);
int BlockCacheClient_CancelPending(void *client);
void BlockCacheClient_ReturnBlock(void *client, void *block);
int BlockCacheClient_SetDesiredBytes(void *client, uint32_t bytes, uint32_t weight);
void *BlockCacheClients_Get(void);
void BlockCacheClients_Resume(void *clients);
void BlockCacheClients_Suspend(void *clients, uint8_t keep);
uint32_t BlockCache_AddBlocks(void *cache, uint32_t count);
uint32_t BlockCache_CountPendingClients(void *cache);
void *BlockCache_Get(void);
uint32_t BlockCache_GetAssignedBlockCount(void *cache);
uint32_t BlockCache_GetBlockBytes(void);
uint32_t BlockCache_GetTotalBlocks(void);
int BlockCache_Grow(uint32_t bytes);
void BlockCache_IncrementPendingClientCount(void *cache);
int BlockCache_PostClientRequest(void *cache, uint32_t argument);
int BlockCache_PostRebalance(void *cache, uint32_t argument);
int BlockCache_PostWaitPending(void *cache, uint32_t argument);
int BlockCache_PushFreeBlock(void *cache, void *block);
void BlockCache_Trim(void);
void BlockList_Erase(void **out_next, void *list, void **node);
int BrightnessController_HandleEvent(void *controller, void *event);
int BrightnessController_HandleWheel(void *controller, void *event);
void *BrowserValue_Destroy(void *value);
void *BrowserValue_InitEmpty(void *value);
int BufferedFile_GetPosition(void *file, uint64_t *position);
uint32_t ButtonEvent_GetUIKeyCode(void *event);
int CEATA_Close(void *drive);
void CEATA_EnableInterrupts(void *drive, int enable);
int CEATA_FlushCache(int reopen);
int CEATA_GetCommandError(void);
int CEATA_GetPowerState(uint32_t *out_powered);
void CEATA_HandleInterrupt(void);
int CEATA_Identify(void *drive, void *buffer);
int CEATA_Init(void);
int CEATA_Open(uint32_t unit, void **out_drive);
int CEATA_ReadRegister(uint32_t reg, uint32_t *out_value);
int CEATA_ReadRegisters(uint32_t address, void *buffer, uint32_t bytes);
int CEATA_ReadSectors(void *drive, uint32_t lba, uint32_t count, void *buffer);
int CEATA_ResetDrive(void);
int CEATA_SendCommand(void *drive, const void *task_file, uint32_t bytes);
uint32_t CEATA_SetPower(int on);
int CEATA_SoftReset(void);
int CEATA_Standby(int reopen);
int CEATA_StartDrive(uint32_t bus_width);
int CEATA_StopTransfer(void);
int CEATA_WaitInterrupt(void *drive, uint32_t mask);
int CEATA_WaitReady(void);
int CEATA_WriteRegister(uint32_t reg, uint32_t value);
int CEATA_WriteRegisters(uint32_t address, const uint32_t *buffer, uint32_t bytes);
int CEATA_WriteSectors(void *drive, uint32_t lba, uint32_t count, const void *buffer);
int CalendarDates_Contains(void *dates, const void *first_day, const void *day);
void CalendarDayCell_Draw(void *view, void *draw_argument, const int32_t *clip);
void *CalendarDay_Construct(void *memory, const uint32_t *day, uint32_t week_start);
void *CalendarEventArray_Get(void *array, int index);
int CalendarEvent_FindOccurrence(void *event, const uint32_t range[4], uint32_t out[4]);
int CalendarEvent_FindRepeat(void *event, const uint32_t zoned_range[4], uint32_t out[4]);
int CalendarEvent_OccursOn(void *event, const void *first_day, const void *day, uint32_t out[4]);
int CalendarEvent_Repeats(const void *event);
void CalendarEvent_ToEventZone(void *event, const uint32_t range[4], uint32_t out[4]);
void CalendarEvent_ToLocal(void *event, uint32_t range[4]);
int CalendarRange_ContainsDay(const uint32_t range[4], const uint32_t *day);
int CalendarRange_Overlaps(const uint32_t a[4], const uint32_t b[4]);
void *CalendarService_Get(void);
int CalendarService_IsLoading(void *service);
void CalendarService_Load(void *service, void *task);
void CalendarService_LoadToDos(void *service);
void CalendarService_SelectCalendar(void *service, int index);
void CalendarService_SelectDay(void *service, uint32_t day);
void CalendarService_SelectEvent(void *service, int row);
void CalendarService_SetStore(void *service, void *store);
void *CalendarStore_GetCalendar(void *store, int index);
int CalendarStore_GetCount(void *store);
void *CalendarToDoArray_Get(void *array, int index);
void CalendarView_DrawClipped(void *view, void *draw_argument, const int32_t *clip);
void CalendarZone_RefreshLocalOffset(void);
void Calendar_CollectEvents(void *calendar, const uint32_t range[4], void *out_array);
int Calendar_HasEventOnDay(void *calendar, const uint32_t *day);
int Calendar_IsLeapYear(uint32_t year);
void *CatalogRecord_Destroy(void *record);
void *CatalogRecord_Init(void *record);
int Catalog_Lookup(void *catalog, uint32_t parent_id, const char *name, int name_length, uint32_t unused, void *out_record, uint32_t *hint_node);
int Catalog_ReadFolderEntry(void *catalog, uint32_t folder_id, uint16_t index, void *out_record, uint32_t *out_id, uint16_t *out_kind);
void *CenterWipeTransition_Construct(void *memory, void *old_surface, void *new_surface, void *half_width);
int ChapterData_AddChapter(struct ChapterData *data, uint32_t start_ms);
int ChapterData_CopyName(struct ChapterData *data, int position_ms, uint32_t flags, uint32_t max_bytes, void *out);
int ChapterData_CopyValueAt(struct ChapterData *data, int position_ms, uint32_t type, uint32_t flags, uint32_t max_bytes, void *out);
int ChapterData_Create(struct ChapterData **out);
int ChapterData_CreateFromBlob(uint32_t bytes, const void *blob, struct ChapterData **out);
void ChapterData_Destroy(struct ChapterData *data);
uint32_t ChapterData_FindChapterAt(struct ChapterData *data, int position_ms, uint32_t flags);
uint32_t ChapterData_GetFlags(const struct ChapterData *data);
int ChapterData_ReadHeader(struct ChapterData *data);
void ChapterData_Release(struct ChapterData *data);
int ChapterIndex_Build(void *container, uint32_t parent, uint32_t type, struct ChapterIndex **out);
void *ChapterIndex_FindAt(const struct ChapterIndex *index, int position_ms, uint32_t flags, uint32_t *out_index);
int Charger_GetKind(void);
uint32_t Charger_GetState(void);
int Charger_SetEnabled(int enable);
void *ChargingScreen_Create(void);
void ClickSounds_Apply(void *bank, uint32_t index, void *sound);
void Clicker_PlayClick(void);
void Clicker_PlayClick_thunk(void);
int ClockGate_IsOn(uint32_t gate0, uint32_t gate1, uint32_t *out);
int ClockGate_Set(uint32_t gate0, uint32_t gate1, int clear);
int ClockGate_Set_thunk(uint32_t gate0, uint32_t gate1, int clear);
void Clock_Add(void *out, const void *clock, int days, int hours, int minutes, int seconds);
int Clock_BusyWaitMicroseconds(uint32_t microseconds);
int Clock_BusyWaitMilliseconds(uint32_t milliseconds);
uint32_t Clock_GetMicroseconds(void);
uint32_t Clock_GetMilliseconds(void);
int Clock_HasElapsed(uint32_t start, uint32_t microseconds);
int Clock_HasElapsedMilliseconds(uint32_t start, uint32_t milliseconds);
void Clock_ReadMicroseconds(uint32_t *out_microseconds);
void Clock_SetDayOfYear(void *clock);
void Clock_SetMonthDay(void *clock);
void *ColorFadeTransition_Construct(void *memory, void *old_surface, void *new_surface, void *brightness, uint32_t color);
int ComposersController_SelectRow(void *controller, int index, int reset_selection);
void CompositeView_DrawClipped(void *view, void *draw_argument, const int32_t *clip);
void CompositeView_FitChildren(void *view);
void CompositeView_HandleChildLayoutRequest(void *view);
void CompositeView_Layout(void *view);
void CompositeView_LayoutChildren(void *view, int invalidate);
void CompositeView_SetBounds(void *view, const int32_t *rect, int invalidate);
void CompositeView_UpdateVisibleBounds(void *view);
void Compositor_PresentLayers(void *compositor, int present);
int Compositor_TakeDirtyWindow(void *compositor, void **out_window, int32_t *out_rect);
void Condition_Broadcast(void *condition);
void Condition_Init(void *condition, void *lock);
void Condition_Signal(void *condition, int from_interrupt);
void Condition_Wait(void *condition);
int Condition_WaitTimeout(void *condition, uint32_t timeout);
int Condition_WaitTimeoutCore(void *condition, uint32_t timeout);
void *ContactArray_Get(void *array, int index);
int ContactFieldRows_GetIndexedResource(void *rows, uint32_t type, uint32_t property, int index, void **out);
int ContactFieldRows_GetResource(void *rows, uint32_t type, uint32_t property, void **out);
void ContactFieldRows_Set(void *rows, void *fields, int flag);
struct NativeString *ContactPicturePaths_Get(void *array, int index);
void Contact_GetIndexedProperty(struct NativeString *out, void *contact, uint32_t property, int index);
int Contact_GetPictureLocation(void *contact, struct NativeString *path, uint32_t *offset, uint32_t *length);
void Contact_GetProperty(struct NativeString *out, void *contact, uint32_t property);
void Contact_SetPictureLocation(void *contact, const struct NativeString *path, uint32_t offset, uint32_t length);
void ContactsModel_ApplySortPreference(void *model);
void ContactsModel_BuildFields(void *out_rows, void *model, void *contact, uint32_t kinds, int publish);
void ContactsModel_Clear(void *model);
void *ContactsModel_Get(void);
int ContactsModel_GetIndexedResource(void *model, uint32_t type, uint32_t property, int index, void **out);
int ContactsModel_GetResource(void *model, uint32_t type, uint32_t property, void **out);
void ContactsModel_Load(void *model, void *task);
int ContactsModel_LoadPicture(void *model, void *contact, uint32_t format, void **out_bitmap, uint32_t *out_bytes);
void ContactsModel_Select(void *model, int index, int notify);
void ContactsModel_SelectNext(void *model);
void ContactsModel_SelectPrevious(void *model);
int ContextMenuController_DispatchAction(void *controller, const char *action, uint32_t argument);
void ContextMenuItems_Append(void *items, uint32_t item_id, const char *action, uint32_t flags);
void *ContextMenuItems_Destroy(void *items);
void *ContextMenuItems_Init(void *items, uint8_t flag);
void *ContextMenuModel_Get(void);
int ContextMenuModel_GetIndexedProperty(void *model, uint32_t type, uint32_t property, int index, uintptr_t *out);
int ContextMenuModel_GetProperty(void *model, uint32_t type, uint32_t property, uintptr_t *out);
uint32_t ContextMenuModel_GetRememberedIndex(void *model);
void ContextMenuModel_SetItems(void *model, const void *items);
void *ControllerRegistry_InvokeControllerFactory(void *registry, const char *class_name, const char *controller_name);
void *ControllerRegistry_InvokeScreenFactory(void *registry, const char *class_name, const char *controller_name, uint32_t screen_id, uint32_t layout_id, uint32_t transition);
int Controller_AssignEventMap(void *controller, void *event_map);
void Controller_CommitNavigatorProperties(void *controller);
int Controller_DispatchNamedEvent(void *controller, void *event);
uint8_t Controller_DispatchResourceEvent(void *controller, const void *event_name, uint32_t action_context, uint32_t handler_argument);
int Controller_ExecuteNavigatorAction(void *controller, void *action, int action_context, uint8_t *stop_dispatch);
void *Controller_FindEventBinding(void *controller, const void *event_name);
int Controller_InvokeActionHandler(void *controller, const char *action, uint32_t argument);
uint32_t CoverFlowController_Deactivate(void *controller, uint32_t leaving);
int CoverFlowController_HandleWheel(void *controller, void *event);
void CoverFlowController_Scroll(void *controller, int delta);
int CoverFlowController_TransitionEnded(void *controller, uint8_t show_reason);
void CoverFlowCover_Draw(void *cover);
void CoverFlowCover_InitializeAnimation(void *cover, uint32_t start_ms, int place, uint32_t row);
void CoverFlowCover_InitializeBeside(void *cover, void *neighbour, int places);
void CoverFlowCover_MoveBackToNowPlaying(void *cover, uint32_t start_ms, const uint16_t *pixels, uint32_t size);
void CoverFlowCover_MoveOut(void *cover, uint32_t start_ms);
void CoverFlowCover_MoveToNowPlaying(void *cover, uint32_t start_ms);
void CoverFlowCover_Retarget(void *cover, uint32_t start_ms, int delta);
void CoverFlowCover_SetEndFromPlace(void *cover);
void CoverFlowCover_StartFromCurrent(void *cover);
void CoverFlowCover_TurnToBack(void *cover, uint32_t start_ms, const uint16_t *pixels, uint32_t size);
void CoverFlowCover_TurnToFront(void *cover, uint32_t start_ms, const uint16_t *pixels, uint32_t size);
void CoverFlowEdges_SmoothCenter(const void *buffer);
void CoverFlowEdges_SmoothSide(const void *buffer, int place);
void CoverFlowList_Draw(void *list);
void CoverFlowList_Scroll(void *list, uint32_t start_ms, int delta);
int CoverFlowModel_GetIndexedProperty(void *model, uint32_t type, uint32_t property, uint32_t index, uintptr_t *out);
void *CoverFlowModel_GetInstance(void);
void CoverFlowModel_SelectAlbum(void *model, int row);
int CoverFlowScreen_HandleEvent(void *controller, void *event);
void CoverFlowView_Draw(void *view, void *draw_argument, const int32_t *clip);
void CoverFlowView_RenderFrame(void *view);
void CoverFlowView_Scroll(void *view, int delta);
void CppString_Destroy(void *string);
void *CppString_Init(void *string, const char *text);
void *CppString_InitBytes(void *string, const void *data, uint32_t bytes, void *allocator);
uint32_t CpuSpeed_Apply(void);
uint32_t CpuSpeed_Apply_thunk(void);
uint32_t CpuSpeed_Boost(uint32_t amount);
uint32_t CpuSpeed_Boost_jump(uint32_t amount);
uint32_t CpuSpeed_Boost_thunk(uint32_t amount);
int CpuSpeed_SetBusDividers(uint32_t divider16, uint32_t divider8);
void CpuSpeed_SetCoreVoltage(uint32_t millivolts);
void CpuSpeed_SetLevel(uint32_t level);
void CpuSpeed_SetRequest(int set, uint32_t bits);
void CpuSpeed_SetRequest_thunk(int set, uint32_t bits);
void CpuSpeed_StepFaster(void);
void CpuSpeed_StepSlower(void);
void Cpu_HaltWithClocksOff(void);
void Crc32Msb_BuildTable(void);
void *CrossFadeTransition_Construct(void *memory, void *old_surface, void *new_surface, void *alpha);
int DMA_ConfigureChannel(uint32_t source, uint32_t source_width, uint32_t source_burst, uint32_t destination, uint32_t destination_width, uint32_t destination_burst, uint8_t *out_controller, int8_t *out_channel);
int DMA_ConfigureChannel_thunk(uint32_t source, uint32_t source_width, uint32_t source_burst, uint32_t destination, uint32_t destination_width, uint32_t destination_burst, uint8_t *out_controller, int8_t *out_channel);
int DMA_Copy(void *destination, const void *source, uint32_t bytes);
int DMA_FillWords(void *destination, const uint32_t *pattern, uint32_t words);
int DMA_ReleaseChannel(uint32_t controller, int32_t channel);
int DMA_StartTransfer(uint32_t source, uint32_t destination, uint32_t bytes, uint32_t circular, uint32_t controller, int32_t channel);
int DMA_StartTransferCircular(uint32_t source, uint32_t destination, uint32_t bytes, uint32_t controller, int32_t channel);
int DMA_StartTransferOnce(uint32_t source, uint32_t destination, uint32_t bytes, uint32_t controller, int32_t channel);
int DMA_StopChannel(uint32_t controller, int32_t channel);
int DMA_WaitChannel(uint32_t controller, int32_t channel);
void DaisyView_BeforeFrame(void *view);
void DaisyView_BeforeFrame_thunk(void *frame_client);
void *DaisyView_Construct(void *view, void *model, void *parent, void *event_target, const void *options);
void DaisyView_Draw(void *view, void *draw_argument, const int32_t *clip);
void DaisyView_HandleVisibleChange(void *view, int visible);
void DataCache_CleanAll(void);
void DataCache_CleanInvalidateAll(void);
void DataCache_CleanInvalidateRange(void *address, uint32_t bytes);
void DataCache_CleanLine(void *address);
void DataCache_CleanRange(const void *address, uint32_t bytes);
void DataCache_InvalidateRange(void *address, uint32_t bytes);
int DateTimeScreen_Activate(void *controller, uint32_t entering);
int DateTimeScreen_Deactivate(void *controller, uint32_t leaving);
void DateTimeSettings_CommitDate(void *settings);
void *DateTimeSettings_Get(void);
void DateTimeSettings_SelectTimeZone(void *settings, uint32_t row);
void DateTimeSettings_Toggle24HourClock(void *settings);
void DateTimeSettings_ToggleDaylightSaving(void *settings);
void DateTimeSettings_ToggleTimeInTitle(void *settings);
int DateTime_Compare(const struct DateTime *left, const struct DateTime *right);
int DateTime_FormatEnglish(char *out, uint32_t out_bytes, const char *pattern, const struct DateTime *date);
void DateTime_FormatEnglishRecent(struct DateTime *date, int recent, char *out);
void DateTime_FromDayNumber(uint32_t day, struct DateTime *out);
void DateTime_FromFat(uint32_t fat_date, uint32_t fat_time, void *out);
void DateTime_FromHfs(uint32_t hfs_seconds, void *out, int local);
void DateTime_FromUnixSeconds(uint32_t seconds, struct DateTime *out);
void DateTime_GetCurrent(struct DateTime *out);
uint32_t DateTime_ToDayNumber(struct DateTime *time);
int DateTime_ToFields(const struct DateTime *date, int32_t *fields);
uint32_t DateTime_ToHfsSeconds(const void *date, int local);
int DateTime_ToUnixSeconds(const void *date, int unused);
void *DebugMenu_CreateProvider(void);
void DebugOptions_Load(void);
void DebugOptions_ReadDemoMode(void);
void DebugOptions_ReadEnableLogging(void);
int DebugOptions_ReadEnableOptions(void);
void DebugOptions_ReadLock(void);
void DebugOptions_ReadPowerPrints(void);
void DebugOptions_ReadUsbSwapConfigs(void);
void DebugOptions_Reset(void);
uint32_t DigitalAudio_ChooseRate(void *digital_audio, uint32_t rate);
void DirectoryIterator_Destroy(struct DirectoryIterator *iterator);
struct DirectoryIterator *DirectoryIterator_Init(struct DirectoryIterator *iterator, const char *path, uint8_t recursive, uint32_t volume);
int DirectoryIterator_Next(struct DirectoryIterator *iterator, struct NativePath *path, uint8_t *is_directory);
int Directory_CreateWithParents(const char *path, uint32_t volume);
int DiskClient_Yield(void *client);
int DiskDeviceMedia_FlushCache(void *media);
int DiskDeviceMedia_PowerUp(void *media);
int DiskDevice_FlushCache(void *device);
void *DiskDevice_Get(uint32_t unit);
uint32_t DiskDevice_GetBlockBytes(void *device);
uint32_t DiskDevice_GetLastBlock(void *device);
int DiskDevice_PowerDown(void *device);
int DiskDevice_PowerUp(void *device);
int DiskDevice_ReadSectors(void *device, uint32_t lba, void *buffer, int count);
int DiskDevice_WriteSectors(void *device, uint32_t lba, const void *buffer, int count, uint32_t flags);
int DiskHold_IsAnyHeld(void);
void DiskMedia_ExecuteCommand(void *media);
void DiskMedia_ReadBlocks(void *port, uint32_t block, uint32_t count);
void DiskMedia_WriteBlocks(void *port, uint32_t block, uint32_t count);
void *DiskModeController_Construct(void *memory, const char *name);
void *DiskModeController_CreateNamed(const char *name);
void *DiskModeController_CreateScreen(const char *name, uint32_t screen_id, uint32_t layout_id, uint32_t transition);
void DiskModeController_HandleActivity(void);
void DiskModeController_HandleBusyActivity(void);
int DiskModeController_ShouldSync(void *controller);
int DiskModeController_ShowConnected(void);
void DiskModeController_ShowDisconnected(void);
void DiskModeController_ShowLoading(void);
void DiskModeController_StartSyncing(void *controller, int busy);
void DiskModeController_SwitchToConnected(void *controller);
void *DiskModeModel_Create(void *memory);
int DiskModeModel_GetProperty(void *model, uint32_t type, uint32_t property, uintptr_t *out);
int DiskModeModel_IsBusy(void *model);
void DiskModeModel_NoteActivity(void *unused, int busy);
void DiskModeModel_NotifyProgress(void);
void DiskModeModel_NotifySyncArrows(void *model);
void DiskModeModel_NotifyText(void *model);
void DiskModeModel_SetProgressMaximum(int maximum);
void DiskModeModel_SetProgressValue(int value);
int DiskMode_ClientsAllowEntry(void);
int DiskMode_ClientsAllowRequest(void);
int DiskPort_Init(void *port);
int DiskPort_SetPower(void *port, int off);
void *DiskReader_Get(void);
void DiskReader_SetRunning(void *self, int running);
void DiskReader_Start(void *reader);
void DiskReader_Stop(void *reader);
int Disk_CheckBatteryVoltage(void);
int Disk_FlushCache(int reopen);
int Disk_GetBlockBytes(uint32_t *out_bytes);
int Disk_GetBlockCount(uint32_t *out_count);
uint64_t Disk_GetCachedFreeBytes(void);
uint64_t Disk_GetFreeBytes(void);
int Disk_GetPowerState(uint32_t *out_powered);
int Disk_GetSectorBytes(uint32_t *out_bytes);
uint32_t Disk_GetStorageKind(void);
uint64_t Disk_GetTotalBytes(void);
int Disk_HasExternalPower(void);
int Disk_InitAndOpen(uint32_t init_a, uint32_t init_b);
int Disk_Open(uint32_t unit, void **out_handle);
int Disk_ReadBlocks(void *buffer, uint32_t block, uint32_t count);
int Disk_ResetDrive(void);
int Disk_SelectDriver(void);
int Disk_SetPower(int on);
int Disk_Standby(int reopen);
int Disk_WriteBlocks(const void *buffer, uint32_t block, uint32_t count);
void DisplayLayerConfig_Init(void *config);
int DisplayLayer_AllocateSurfaces(void *layer, int clear);
int DisplayLayer_Configure(void *layer, void *config);
void DisplayLayer_Disable(void *layer);
void DisplayLayer_Enable(void *layer);
void *DisplayLayer_GetDrawSurface(void *layer);
void DisplayLayer_HoldSurface(void *layer);
void *DisplayLayer_Lock(void *layer);
int DisplayLayer_PopState(void *layer);
int DisplayLayer_PushState(void *layer);
void DisplayLayer_ReleaseHeldSurface(void *layer);
int DisplayLayer_ReleaseSurfaces(void *layer);
void DisplayLayer_SetAlpha(void *layer, uint8_t alpha);
void DisplayLayer_SetPlanes(void *layer, void *plane0, void *plane1, void *plane2, void *plane3);
void *DisplayLayer_SetRects(void *layer, int x, int y, int source_y, int source_x, int width, int height, int source_width, int source_height);
int DisplayLayer_SetSurface(void *layer, void *surface);
int DisplayLayer_ShowPlanes(void *layer, uint32_t plane0, uint32_t plane1, uint32_t plane2, uint32_t plane3);
void *DisplayLayer_Unlock(void *layer);
void DisplayLayer_UseLayerAlpha(void *layer);
void DisplayLayer_UsePixelAlpha(void *layer);
void DisplayPipe_FitVideoWindow(void *display, int full_screen, uint32_t source_x, uint32_t source_y, uint32_t source_width, uint32_t source_height, uint32_t x, uint32_t y, uint32_t width, uint32_t height, int has_aspect, uint32_t aspect_width, uint32_t aspect_height);
void *DisplayPipe_Get(void);
int DisplayPipe_GetWindowPlanes(void *display, uint32_t window, uint32_t *planes);
void DisplayPipe_HandleSyncInterrupt(void *display);
int DisplayPipe_Init(void *display);
void DisplayPipe_OnSyncInterrupt(void *display);
int DisplayPipe_Open(void *display);
void DisplayPipe_RequestFrame(void *display);
void DisplayPipe_RestoreRegisters(void);
void DisplayPipe_SaveRegisters(void);
int DisplayPipe_SetBackgroundColor(void *display, uint32_t color);
int DisplayPipe_SetGammaTables(const uint32_t *red, const uint32_t *green, const uint32_t *blue);
void DisplayPipe_SetSyncInterrupt(void *display, void *semaphore);
int DisplayPipe_SetVideoFit(void *display, uint8_t fit);
int DisplayPipe_SetVideoFullScreen(void *display, int on);
int DisplayPipe_StartFrame(void *display, int from_interrupt);
int DisplayPipe_WriteBlendRegister(uint32_t index, uint32_t high, uint32_t second_alpha, uint32_t low, uint32_t alpha);
int DisplayPipe_WriteVideoTransform(uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t swap_axes);
void *DisplaySurface_Create(uint32_t format, uint32_t rows, uint32_t width, uint32_t stride, uint32_t alignment_shift, uint32_t plane0, uint32_t plane1, uint32_t plane2, uint32_t plane3);
void DisplaySurface_Fill(void *surface, const void *color);
void *DisplaySurface_GetPlane(void *surface, uint32_t plane);
void DisplaySurface_SetPlanes(void *surface, uint32_t plane0, uint32_t plane1, uint32_t plane2, uint32_t plane3);
void DisplaySurface_SetReleased(void *surface, uint8_t released);
void DisplaySurface_WaitReleased(void *surface);
void DmaChannel_SetBurst(void *channel, uint8_t burst_index);
void DmaChannel_SetWidth(void *channel, uint8_t width_index);
double Double_Add(double left, double right);
double Double_Divide(double numerator, double divisor);
double Double_FromInt(int32_t value);
double Double_FromUnsigned(uint32_t value);
double Double_Multiply(double left, double right);
double Double_Subtract(double left, double right);
int32_t Double_ToInt(double value);
void Duration_Format(uint32_t seconds, int negative, struct NativeString *out, int style);
void Duration_FormatUtf8(uint32_t seconds, int negative, char *out, int style);
int EAppBlockManager_HandleMessage(void *manager, void *message);
void EAppBlocks_Acquire(void *manager);
void EAppBlocks_Release(void *manager);
void EGL_StoreSurfaceWord(void *surface, uint32_t value);
int EQSetting_SelectCurrentRow(void *controller, uint32_t show_reason);
uint32_t EQ_GetPresetCount(void);
struct ThreeBandEQ *EQ_InitThreeBiquadState(struct ThreeBandEQ *eq);
void EQ_LoadPresetCoefficients(struct ThreeBandEQ *eq);
int EQ_MenuIndexToNameId(uint32_t menu_index, uint32_t *out_string_id);
int EQ_MenuIndexToSettingsId(uint32_t menu_index, uint32_t *settings_id);
void EQ_ProcessBiquadStereoS16(struct ThreeBandEQ *eq, const int16_t *input, int16_t *output, uint32_t frames, uint32_t stage);
void EQ_ProcessThreeBiquadsInPlace(struct ThreeBandEQ *eq, int16_t *input, uint32_t frames, int16_t **output, uint32_t *output_frames);
void EQ_ResetAllBiquadStates(struct ThreeBandEQ *eq);
void EQ_ResetBiquadState(struct ThreeBandEQ *eq, uint32_t stage);
void EQ_SetDspPreset(struct ThreeBandEQ *eq, uint32_t preset);
void EQ_SetSampleRate(struct ThreeBandEQ *eq, uint32_t rate_hz);
uint32_t EQ_SettingsIdToDspPreset(uint32_t settings_id);
int EQ_SettingsIdToMenuIndex(uint32_t settings_id, uint32_t *menu_index);
int EULimitConfirmation_Activate(void *controller);
int EULimitConfirmation_ApplyChoice(void *controller, void *event);
int EULimitConfirmation_HandleEvent(void *controller, void *event);
void EucCn_AppendUtf16(uint32_t code, void *units);
void EucKr_AppendUtf16(uint32_t code, void *units);
void EventLog_CountRecord(void *log, const void *record);
void EventLog_FlushBinary(void *log);
void *EventLog_Get(void);
const char *EventLog_GetChannelName(uint32_t channel);
const char *EventLog_GetEventName(uint32_t event);
void EventLog_Post(void *log, uint32_t event, uint32_t argument);
void EventLog_SetEnabled(void *log, int enabled);
void EventLog_StartAccepting(void *log);
int EventManager_AddRouter(int (*router)(void **out_queue, const void *message));
void *EventManager_AllocEvent(void);
uint32_t EventManager_CountFreeEvents(void);
int EventManager_ForwardMessage(void *source, void *destination, const void *message, int synchronous, int wait_for_node);
void EventManager_FreeEvent(void *event);
int EventManager_PostMessage(const void *message, int priority_queue);
void EventMessage_ReceiveWait(void *queue, void *out, void **out_node);
int EventMessage_TryReceive(void *queue, void *out, void **out_node);
void *EventRecipient_Construct(void *memory, int in_chain);
int EventRecipient_PostEvent(void *event, void *recipient, int no_wait, void *source_queue, int wait_for_node);
void EventTimer_Init(void *timer, uint32_t argument, void *recipient, void *event_queue);
void *Event_Construct(void *memory, uint32_t kind);
void Event_Signal(uint32_t event);
const char *ExtrasDatabase_GetPath(void *database);
int ExtrasMenu_DispatchAction(void *controller, const char *action, uint32_t argument);
int FT_Activate_Size(void *size);
int FT_Add_Module(void *library, const void *clazz);
long FT_DivFix(long a, long b);
int FT_Done_Face(void *face);
int FT_Done_Size(void *size);
unsigned FT_Get_Char_Index(void *face, unsigned long charcode);
void *FT_Get_Module(void *library, const char *name);
unsigned long FT_Get_Next_Char(void *face, unsigned long charcode, unsigned *agindex);
int FT_Init_FreeType(void **alibrary);
int FT_Load_Glyph(void *face, unsigned glyph_index, int load_flags);
long FT_MulDiv(long a, long b, long c);
long FT_MulFix(long a, long b);
int FT_New_Face(void *library, const char *path, long face_index, void **aface);
int FT_New_Library(void *memory, void **alibrary);
int FT_New_Size(void *face, void **asize);
int FT_Open_Face(void *library, const void *args, long face_index, void **aface);
void FT_Outline_Get_CBox(const void *outline, long *cbox);
void FT_Outline_Translate(const void *outline, long dx, long dy);
int FT_Render_Glyph(void *slot, int render_mode);
int FT_Set_Char_Size(void *face, long width, long height, unsigned hres, unsigned vres);
int FT_Stream_ExtractFrame(void *stream, unsigned long count, unsigned char **pbytes);
int FT_Stream_Open(void *stream, const char *path);
void FT_Stream_ReleaseFrame(void *stream, unsigned char **pbytes);
void FadingTextView_DrawString(void *view, const char *text, const int32_t *clip);
int FairPlay_DecryptBuffer(void *context, const void *input, void *output, uint32_t bytes);
int FairPlay_ReleaseContextAdapter(void *context);
int FairPlay_VerifyGameFileAndCreateContext(uint32_t storage, const void *data, uint32_t bytes, const uint8_t *digest, const void *optional, const void *sinf, uint32_t sinf_bytes, void **context);
int FatVolume_DeleteFile(void *volume, struct NativeString *path);
int FatVolume_GetError(void *volume);
uint32_t FatVolume_GetFreeKilobytes(void *volume);
uint32_t FatVolume_GetTotalKilobytes(void *volume);
int FatVolume_MapError(void *volume, int fat_error);
int FatVolume_Mount(void *volume);
int FatVolume_Open(void *volume, struct NativeString *path, int read_only, int *out_descriptor, uint32_t *out_size);
void FatVolume_ToDrivePath(void *volume, struct NativeString *path);
int FatVolume_Unmount(void *volume);
int FatVolume_UnmountDrive(void *volume);
void Fat_AddOpenNode(void *node, void *volume, uint32_t sector, uint32_t index);
void *Fat_AllocIterator(void);
void *Fat_AllocNode(void);
void *Fat_BuildExtentMap(void *volume, void *node);
int Fat_CloseDriveDescriptors(void *drive);
void Fat_CloseSearch(void *search);
void Fat_CopyBytes(void *destination, const void *source, uint32_t bytes);
int Fat_DeleteFile(const char *path);
int Fat_FindFirst(void *search, const char *pattern);
int Fat_FindNext(void *search);
void *Fat_FindOpenNode(void *volume, uint32_t sector, uint32_t index);
int Fat_FindSectorBuffer(void **out_buffer, void *volume, uint32_t sector);
uint32_t Fat_GetClusterRun(void *volume, uint32_t cluster, uint32_t *out_next, uint32_t maximum);
void *Fat_GetDescriptor(int descriptor, uint32_t flags);
uint32_t Fat_GetDirectoryFirstSector(void *iterator);
void *Fat_GetDrive(uint32_t drive);
int Fat_GetFatEntry(void *volume, uint32_t cluster, uint32_t *out_entry);
void *Fat_GetFatSector(void *volume, uint32_t index, int write);
uint32_t Fat_GetFreeBytes(uint32_t drive);
uint32_t Fat_GetNextCluster(void *volume, uint32_t cluster);
void *Fat_GetSectorBuffer(void *volume, uint32_t sector);
int Fat_GetSpace(uint32_t drive, uint32_t *out_total_sectors, uint32_t *out_free_sectors);
void *Fat_GetTaskContext(void);
int64_t Fat_GrowFile(void *descriptor, uint32_t bytes, uint32_t cluster, uint32_t mode);
int Fat_InitPools(void);
void Fat_InvalidateDriveBuffers(void *drive);
int Fat_IsDotDotName(const char *name, void *unused);
int Fat_IsDotName(const char *name, void *unused);
int Fat_IsValidDrive(uint32_t drive);
void *Fat_IteratorPool(void *iterator);
void Fat_Lock(void);
void Fat_LockDrive(uint32_t drive);
void *Fat_LookupChild(void *iterator, void *directory, const char *name, void *unused, uint32_t flags);
void *Fat_LookupName(void *iterator, void *directory, const char *name, void *unused, uint32_t flags, int32_t sector);
int Fat_MatchShortName(const char *pattern, const char *name, int wildcards);
int Fat_MountDrive(uint32_t drive);
int Fat_NextDirectorySector(void *iterator);
const char *Fat_NextPathComponent(char *name, void *unused, const char *path);
int Fat_Open(const char *path, uint32_t flags, uint32_t mode);
void *Fat_OpenCurrentDirectory(void *volume);
int Fat_OpenFromSector(const char *path, uint32_t flags, uint32_t mode, int32_t sector);
void *Fat_OpenRootDirectory(void *volume);
void *Fat_OpenSubdirectory(void *iterator);
const char *Fat_ParseDrive(uint32_t *out_drive, const char *path);
uint32_t Fat_Read(int descriptor, void *buffer, uint32_t bytes);
int Fat_ReadLongName(uint32_t drive, void *iterator, char *out);
int Fat_ReadSectors(uint32_t drive, uint32_t sector, void *buffer, uint32_t count, uint32_t flags);
void Fat_ReleaseDriveNodes(void *drive);
void Fat_ReleaseIterator(void *iterator);
void Fat_ReleaseNode(void *node);
void Fat_ReleaseSectorBuffer(void *buffer, int invalidate);
void Fat_ReleaseTaskDirectories(uint32_t drive);
void *Fat_ResolveDirectory(const char *path);
int Fat_ScanDirectory(void *iterator, const char *name, void *unused, uint32_t flags);
uint32_t Fat_SectorToCluster(void *drive, uint32_t sector);
int64_t Fat_Seek(void *descriptor, int64_t offset, int whence);
void Fat_SetError(uint32_t error);
int Fat_SplitPath(char *directory, char *name, void *unused, const char *path);
void Fat_Unlock(void);
void Fat_UnlockDrive(uint32_t drive);
int Fat_UnmountDrive(uint32_t drive, int force);
int Fat_WriteFsInfo(void *drive);
int Fat_WriteSectorBuffer(void *buffer);
int Fat_WriteSectors(uint32_t drive, uint32_t sector, const void *buffer, uint32_t count, uint32_t flags);
int FileHandle_Close(void *handle);
int FileHandle_Flush(void *handle);
int FileHandle_IsOpen(void *handle);
void *FileHandle_Open(void *handle, const char *path, int read_only, int volume, uint32_t buffer_bytes, int buffer_count, int argument);
int FileHandle_OpenNative(void *handle);
void *FileHandle_OpenString(void *handle, struct NativeString *path, int read_only, int volume, uint32_t buffer_bytes, int buffer_count, int argument);
int FileHandle_Read(void *handle, uint32_t byte_count, void *buffer, uint32_t *out_count, uint32_t flags);
int FileHandle_ReadDefault(void *handle, uint32_t byte_count, void *buffer, uint32_t *out_count);
int FileHandle_ReadFlags2(void *handle, uint32_t byte_count, void *buffer, uint32_t *out_count);
int FileHandle_Write(void *handle, uint32_t byte_count, const void *buffer, uint32_t *out_count, uint32_t flags);
int FileHandle_WriteDefault(void *handle, uint32_t byte_count, const void *buffer, uint32_t *out_count);
void FileStream_Destroy(void *stream);
void *FileStream_Init(void *stream, const char *path, int read_only, int volume, uint32_t buffer_bytes);
void *FileVolumeRef_Destroy(void *ref);
void *FileVolumeRef_GetFileSystem(void *ref, int check);
void *FileVolumeRef_Init(void *ref, uint32_t index, uint8_t flag);
void *FileVolumeTable_Get(void);
int FileVolumeTable_IsMounted(void *table, uint32_t index);
int FileVolume_DrainAndFlush(void *volume, void *ref);
int FileVolume_Flush(uint32_t index);
uint64_t FileVolume_GetFreeKilobytes(uint32_t index);
void *FileVolume_GetNull(void);
uint64_t FileVolume_GetTotalKilobytes(uint32_t index);
int FileVolume_MountFileSystem(uint32_t index);
int FileVolume_MountFileSystemRef(void *volume, void *ref);
int FileVolume_ReadSectors(void *volume, uint32_t sector, uint32_t count, void *buffer, uint32_t flags);
int FileVolume_Unmount(uint32_t index);
int FileVolume_WriteSectors(void *volume, uint32_t sector, uint32_t count, const void *buffer, uint32_t flags);
int File_CloseLegacyHandle(void *handle);
int File_DeleteLegacyPath(void *path);
int File_DeleteUtf8(const char *path, uint32_t volume);
int File_DiscardBytes(void *file, int bytes);
int File_ExistsUtf8(const char *path, uint32_t volume);
int File_GetLegacyHandlePosition(void *handle, uint32_t *out_position);
int File_GetLegacyHandleSize(void *handle, uint32_t *out_bytes);
int File_GetStat(void *path, void *stat, uint16_t *out);
int File_MapStatus(int status);
int File_OpenLegacyPath(void *path, uint32_t fork, int mode, void **out_handle);
int File_ReadLegacyHandle(void *handle, void *buffer, uint32_t bytes, uint32_t flags, uint32_t *out_read);
int File_RenameNativePaths(struct NativePath *source, struct NativePath *destination, uint32_t volume);
int File_SeekLegacyHandle(void *handle, uint64_t offset);
int File_SeekLegacyHandle64(void *handle, int64_t offset, int whence);
void File_StoreLegacyHandleSize(void *handle, uint32_t *out_bytes);
int File_WriteLegacyHandle(void *handle, const void *buffer, uint32_t bytes, uint32_t flags, uint32_t *out_written);
int32_t Fixed16_Power(int32_t base, int32_t exponent);
void *FixedPool_Allocate(void *pool);
int FixedPool_Create(uint32_t slot_bytes, uint32_t slots, void **out_pool);
void FixedPool_Destroy(void *pool);
void FixedPool_Free(void *pool, void *slot);
void FixedPool_FreeChunk(void *chunk);
int FixedPool_IsValid(const void *pool);
uint32_t FontCache_BuildAllGlyphs(uint32_t kind);
void FontCache_CloseAll(void);
void FontCache_CloseOpenFonts(void);
void *FontCache_GetOpenFonts(void);
void *FontFallback_Find(uint32_t character, uint32_t size, uint32_t test, int32_t test_adjust, uint32_t *out, uint16_t *out_glyph);
void *FontFileRecord_Create(uint32_t volume, struct NativeString *directory, struct NativeString *name, long face_index);
void FontScaler_Init(void);
void FontStream_Close(void *stream);
int FontStream_Open(void *stream, const char *path);
unsigned long FontStream_Read(void *stream, unsigned long offset, unsigned char *buffer, unsigned long count);
void Font_Construct(uint32_t *font, const char *family, uint32_t size, uint8_t style);
int Font_GetCharAdvance(uint32_t character, const uint32_t *font, void *unused, uint32_t upper_case);
void Font_GetTaskState(const uint32_t *font, void **out);
uint32_t Font_LookupGlyph(void *metrics, uint32_t character, const uint32_t *font, void **state, uint32_t upper_case);
void GLAlbumArtAnimation_RenderCover(void *animation);
void GLAlbumArtAnimation_Start(void *animation, uint32_t start_ms);
void GLAlbumArtView_Draw(void *view, void *draw_argument, const int32_t *clip);
void *GLAlbumArtView_GetImage(void *view);
void GLAlbumArtView_LeaveOwnLayer(void *view, uint32_t new_layout_kind);
void GLAlbumArtView_Refresh(void *view);
void GLAlbumArtView_UseOwnLayer(void *view);
int GLContext_BeginDraw(void *context, uint32_t mode);
void *GLContext_GetCurrent(void);
int32_t GLFixed_Invert(int32_t value);
void GLQuadMesh_Draw(void *mesh);
void *GLShaderCache_AddRecord(void *cache, uint32_t kind, const void *state, uint32_t bytes);
void *GLShaderCache_Allocate(void *cache, uint32_t kind, const void *state, uint32_t bytes);
void GLShaderCache_Compact(void *cache);
void *GLShaderCache_Construct(void *cache, uint32_t code_bytes, float keep_share, uint32_t registered_limit);
void *GLShaderCache_Destruct(void *cache);
void *GLShaderCache_Find(void *cache, uint32_t kind, const void *state);
void GLShaderCache_FlushCode(void *cache, void *code, uint32_t bytes);
void GLShaderCache_Prepare(void *cache, uint32_t kind, const void *state, void *input);
int GLShaderCache_Register(void *cache, uint32_t kind, const void *state, const void *shader);
void GLShaderGenerator_Finish(void *generator, void *cache, const void *state);
void *GLTextureMap_GetOrCreate(void *map, uint32_t name);
void GLTile_AssignVaryings(void *tile);
uint32_t GLTile_CoverAll(void *tile, void *coverage_input, uint8_t *coverage);
uint32_t GLTile_CoverSpans(void *tile, void *coverage_input, const uint16_t *spans, uint8_t *coverage);
void GLTile_DrawBilinear(void *tile, void *varyings, const uint8_t *coverage);
void GLTile_DrawNearest(void *tile, void *varyings, const uint8_t *coverage);
void GLTile_FillPolygon(void *tile, void *const *vertices, uint32_t count);
void GLTile_FillTriangle(void *tile, const void *a, const void *b, const void *c);
void GLTile_SelectFunctions(void *tile);
uint32_t GLTile_TestDepth(void *tile, void *coverage_input, uint8_t *coverage);
uint32_t GLTile_TestDepthSpans(void *tile, void *coverage_input, const uint16_t *spans, uint8_t *coverage);
void GLVertexArray_SetPoints(void *array, const int32_t *data, uint32_t count, uint32_t components);
void GLVertexArray_UploadTextureCoordinates(void *array, const int32_t *values, uint32_t count, uint32_t components);
void *GameArtworkProvider_Create(uint32_t source_kind, uint32_t selector);
uint32_t GameArtworkProvider_GetArtworkId(void *provider, uint32_t index);
uint32_t GameArtworkProvider_GetCount(void *provider);
int GameArtworkProvider_GetImageLocation(void *provider, uint32_t artwork_id, int format_id, struct NativePath *out_path, uint32_t *out_offset, uint32_t *out_bytes, uint8_t *out_flags);
void *GameAudio_AddFile(void *browser, void *path, uint32_t unused, uint32_t length_ms);
void GameAudio_AppendMediaSelection(const char *path, void *record, uint8_t use_record, uint32_t duration_ms);
void GameAudio_ApplyClearPlaybackList(void *bridge);
void GameAudio_ApplyInitPlaybackList(void *bridge, uint32_t shuffle, uint32_t repeat);
void GameAudio_ApplyMediaSelection(void *bridge, void *owned_path, void *record, uint8_t use_record, uint32_t duration_ms);
void GameAudio_ApplyPlaybackChanged(void *bridge, uint8_t changed);
void GameAudio_ApplyRemoveEntryAtIndex(void *bridge, uint32_t index);
void GameAudio_ClearPlaybackList(void);
void *GameAudio_GetBridge(void);
int GameAudio_GetCachedSpeed(void *bridge);
uint32_t GameAudio_GetCurrentIndex(void);
uint32_t GameAudio_GetEQMenuIndex(void);
uint32_t GameAudio_GetEntryCount(void);
int32_t GameAudio_GetGain(void);
int32_t GameAudio_GetItemHandleAtIndex(uint32_t index);
uint32_t GameAudio_GetMixerLevel(void);
uint32_t GameAudio_GetPlaybackOrder(void);
uint8_t GameAudio_GetPlaybackState(void);
uint32_t GameAudio_GetPosition(void);
uint32_t GameAudio_GetRemainingPosition(void);
uint32_t GameAudio_GetRepeatMode(void);
int GameAudio_GetSpeed(void);
void GameAudio_GetVersion(uint16_t out_version[2]);
uint32_t GameAudio_GetVolume(void);
uint32_t GameAudio_GetVolumeLimit(void);
int GameAudio_HasPlaybackList(void);
void GameAudio_InitPlaybackList(uint8_t shuffle, uint8_t repeat);
int GameAudio_IsPaused(void);
uint8_t GameAudio_IsPlaybackListUnrestricted(void);
int GameAudio_IsPlaybackOrderReversed(void);
int GameAudio_IsPlaying(void);
uint8_t GameAudio_IsPlayingOnTheGo(void);
int GameAudio_IsRepeatAll(void);
int GameAudio_IsRepeatOne(void);
int GameAudio_IsScanning(void);
int GameAudio_IsScanningBackward(void);
int GameAudio_IsScanningForward(void);
int GameAudio_IsShuffleEnabled(void);
int GameAudio_IsStopped(void);
void GameAudio_NextTrack(void);
void GameAudio_PlayIndex(uint32_t index, uint8_t flag, uint32_t option);
void GameAudio_PreviousTrack(void);
void GameAudio_QueuePreviousTrack(void *bridge);
uint32_t GameAudio_ReadMixerLevel(void);
uint8_t GameAudio_ReadPlaybackListUnrestricted(void *bridge);
uint8_t GameAudio_ReadPlayingOnTheGo(void *bridge);
void GameAudio_RefreshCurrentEntry(void);
void GameAudio_RemoveEntryAtIndex(uint32_t index);
void GameAudio_RequestPowerHold(void);
void GameAudio_RestorePlayerSettings(void *bridge);
void GameAudio_Seek(uint32_t milliseconds);
void GameAudio_SetEQMenuIndex(uint32_t index);
void GameAudio_SetEQMenuIndexTemporary(uint32_t index);
void GameAudio_SetGain(int32_t gain);
void GameAudio_SetItemStartPosition(uint32_t index, uint32_t position_ms);
void GameAudio_SetMixerLevel(uint32_t level);
void GameAudio_SetPlaybackChanged(uint8_t changed);
void GameAudio_SetPlaybackOrder(uint8_t order);
void GameAudio_SetRepeatMode(uint8_t mode);
void GameAudio_SetShuffleOrderBuilt(uint8_t built);
int GameAudio_SetSpeed(int speed);
void GameAudio_SetVolume(uint32_t volume);
int GameAudio_SnapshotPlayerSettings(void *bridge);
void GameAudio_StartScanBackward(void);
void GameAudio_StartScanForward(void);
void GameAudio_Stop(void);
void GameAudio_StopScan(void);
void GameAudio_TogglePlayPause(uint8_t wait);
void *GameBacklight_Get(void);
void GameBacklight_SetDimmed(void *backlight, int dimmed);
int GameBacklight_SetLevel(void *backlight, int percent);
void GameBacklight_Teardown(void *backlight);
int GameCatalog_ReadManifestMetadata(struct NativeString *identifier, uint32_t storage, struct NativeString *out_name, struct NativeString *out_version, struct NativeString *out_user_data_path, struct NativePath *out_artwork_path, void *out_localized_names);
void GameDebug_CloseFile(void *handle);
int GameDebug_OpenFile(uint32_t directory_kind, const char *relative_path, int read_only, void **out_handle);
void GameDebug_Printf(const char *format, ...);
int GameDebug_ReadFile(void *handle, void *buffer, uint32_t byte_count, uint32_t *out_count);
int GameDebug_WriteFile(void *handle, const void *buffer, uint32_t byte_count, uint32_t *out_count);
void *GameDirectoryEntry_Construct(void *entry, struct NativeString *name, uint8_t is_directory, void *next);
void *GameDirectoryList_Destroy(void *list);
void *GameDirectory_BuildList(void *out_result, void *request);
int GameDirectory_GetStatus(int list_handle);
int GameDirectory_QueueList(uint32_t directory_kind, const char *relative_path, uint32_t create, struct GameFileRequest *request);
int GameDirectory_ReadEntry(int list_handle, char *out_name, uint32_t capacity, uint8_t *out_is_directory);
void GameDirectory_ReleaseList(int list_handle);
int GameDirectory_Rewind(int list_handle);
void GameDisplay_Acquire(void);
void GameDisplay_Release(void);
int GameFileService_AddHandle(void *service, void **handle);
void GameFileService_Append(void *service, void *entry);
void GameFileService_Drain(void *service);
void *GameFileService_GetHandle(void *service, int index);
void GameFileService_Perform(void *service, void *entry);
void GameFileService_PerformClose(void *service, void *entry);
void GameFileService_PerformDelete(void *service, void *entry);
void GameFileService_PerformList(void *service, void *entry);
void GameFileService_PerformOpen(void *service, void *entry);
void GameFileService_PerformRead(void *service, void *entry);
void GameFileService_PerformRename(void *service, void *entry);
void GameFileService_PerformSeek(void *service, void *entry);
void GameFileService_PerformWrite(void *service, void *entry);
void GameFileService_RemoveHandle(void *service, int index);
void GameFileService_RunWorker(void *service);
void GameFileService_TaskEntry(int argc, char **argv);
int GameFile_QueueClose(struct GameFileRequest *request);
int GameFile_QueueDelete(uint32_t directory_kind, const char *relative_path, struct GameFileRequest *request);
int GameFile_QueueOpen(uint32_t directory_kind, const char *relative_path, int read_only, struct GameFileRequest *request);
int GameFile_QueueReadFile(uint32_t directory_kind, const char *relative_path, struct GameFileRequest *request);
int GameFile_QueueRename(uint32_t directory_kind, const char *directory, const char *name, const char *new_name, struct GameFileRequest *request);
int GameFile_QueueTransfer(struct GameFileRequest *request);
int GameFile_QueueWriteFile(uint32_t directory_kind, const char *relative_path, struct GameFileRequest *request);
void GameFiles_BuildPath(struct NativeString *out, uint32_t directory_kind, struct NativeString *identifier, uint32_t storage, const char *relative_path);
const char *GameFiles_GetStorageDirectoryName(uint32_t directory_kind);
void GameGraphics_GetCurrentPixelBuffer(void **out_pixels);
void GameImageFormat_Init(struct GameImageFormat *out, uint32_t height, uint32_t width, uint32_t row_bytes, uint16_t word_c, uint32_t word_10, uint32_t word_14, uint32_t bits_per_pixel, uint16_t format_code);
void GameInput_ForwardButtonEvent(const struct GameInputEvent *event);
void GameInput_ReadWheel(int32_t *out_delta, uint32_t *out_flags);
void *GameListEntry_Construct(void *entry, struct NativeString *name, struct NativePath *empty_path, struct NativeString *identifier, struct NativePath *artwork_path, struct NativeString *version, struct NativeString *user_data_path, void *localized_names, uint8_t storage);
void *GameListEntry_Destroy(void *entry);
int GameList_Add(void *list, void *const *entry);
void *GameList_Destroy(void *list);
int GameList_RemoveAt(void *list, int index);
int GameList_RemoveEntry(void *list, void *entry);
int GameLoader_LoadVerifiedManifest(void *loader);
int GameLoader_ReadVerifyAndDecryptExecutable(void *loader, const char *identifier, uint32_t capacity, void *buffer, uint32_t *out_bytes);
int GameLoader_ResolveImportsAndEntryPoints(void *image, uint32_t image_bytes, uint32_t *out_entries);
void GameLocalizedNames_Construct(void *names);
void *GameLocalizedNames_Destroy(void *names);
void *GameManifestFile_Destroy(void *file);
void GameManifestFile_Init(void *file, const char *path, uint8_t volume, uint32_t max_bytes);
int GameManifestFile_Read(void *file, const void **out_data, uint32_t *out_bytes);
void GameManifestParser_Destroy(void *parser);
void GameManifestParser_Init(void *parser, const void *text, uint32_t bytes);
int GameManifestParser_Parse(void *parser, void *out_manifest);
void *GameManifest_Construct(void *manifest);
void *GameManifest_Destroy(void *manifest);
void GameManifest_InitReader(void *reader, const char *manifest_path, uint8_t volume, const char *signature_path);
int GameManifest_ReadWithOptionalSignature(void *reader, void *out_manifest);
void *GameMemory_Allocate(uint32_t byte_count);
void GameMemory_Free(void *block);
void *GameMemory_Reallocate(void *block, uint32_t byte_count);
int32_t GameMetadata_ArtworkLibraryCreate(void);
void GameMetadata_ArtworkLibraryDestroy(int32_t artwork_library);
void GameMetadata_ArtworkLibraryGetFormat(struct GameImageFormat *out, int32_t artwork_library, int16_t format_id);
uint32_t GameMetadata_ArtworkLibraryGetFormatCount(int32_t artwork_library);
int32_t GameMetadata_ArtworkLibraryGetFormatIdAt(int32_t artwork_library, uint32_t index);
int32_t GameMetadata_ArtworkLibraryGetTrackImage(int32_t artwork_library, uint64_t persistent_id);
void GameMetadata_DestroyTrackers(void);
void GameMetadata_FilterCopyName(int32_t filter, char *buffer, uint32_t *inout_bytes);
int32_t GameMetadata_FilterCreate(const char *name);
void GameMetadata_FilterDestroy(int32_t filter);
void *GameMetadata_GetTrackers(void);
int32_t GameMetadata_ImageCountThumbs(int32_t image, int16_t format_id);
void GameMetadata_ImageDataDestroy(int32_t image_data);
uint32_t GameMetadata_ImageDataGetByteCount(int32_t image_data);
int GameMetadata_ImageDataGetFileExtent(int32_t image_data, const char *scratch_path, uint32_t *out_offset, uint32_t *out_bytes);
void GameMetadata_ImageDataGetFormat(struct GameImageFormat *out, int32_t image_data);
const void *GameMetadata_ImageDataGetLoadedHeader(int32_t image_data);
const void *GameMetadata_ImageDataGetPixels(int32_t image_data);
uint32_t GameMetadata_ImageDataGetTime(int32_t image_data);
void GameMetadata_ImageDataLoad(int32_t image_data);
uint32_t GameMetadata_ImageDataReadTime(int32_t image_data);
void GameMetadata_ImageDestroy(int32_t image);
void GameMetadata_ImageGetDate(struct DateTime *out, int32_t image);
uint32_t GameMetadata_ImageGetId(int32_t image);
int32_t GameMetadata_ImageGetThumbAt(int32_t image, int16_t format_id, int load, uint32_t index);
int32_t GameMetadata_ImageGetThumbBeforeAbove(int32_t image, int16_t format_id, int load, uint32_t limit);
int GameMetadata_ImageIsSame(int32_t image, int32_t other);
int GameMetadata_ImageIsValid(int32_t image);
void GameMetadata_LibraryClearSelections(int32_t library);
void GameMetadata_LibraryCopyEQPresetName(int32_t library, uint32_t menu_index, char *buffer, uint32_t *inout_bytes);
int32_t GameMetadata_LibraryCreate(void);
void GameMetadata_LibraryDestroy(int32_t library);
int32_t GameMetadata_LibraryFindPlaylist(int32_t library, uint64_t persistent_id);
int32_t GameMetadata_LibraryFindTrack(int32_t library, uint64_t persistent_id);
int32_t GameMetadata_LibraryGetAlbumAt(int32_t library, uint32_t index);
uint32_t GameMetadata_LibraryGetAlbumCount(int32_t library);
int32_t GameMetadata_LibraryGetAlbumImage(int32_t library, uint32_t index);
int32_t GameMetadata_LibraryGetArtistAt(int32_t library, uint32_t index);
uint32_t GameMetadata_LibraryGetArtistCount(int32_t library);
int32_t GameMetadata_LibraryGetComposerAt(int32_t library, uint32_t index);
uint32_t GameMetadata_LibraryGetComposerCount(int32_t library);
uint32_t GameMetadata_LibraryGetEQPresetCount(int32_t library);
int32_t GameMetadata_LibraryGetFilteredPlaylistAt(int32_t library, uint32_t index);
uint32_t GameMetadata_LibraryGetFilteredPlaylistCount(int32_t library);
int32_t GameMetadata_LibraryGetGenreAt(int32_t library, uint32_t index);
uint32_t GameMetadata_LibraryGetGenreCount(int32_t library);
int GameMetadata_LibraryGetOrderFlag(int32_t library);
int32_t GameMetadata_LibraryGetPlaylistAt(int32_t library, uint32_t index);
uint32_t GameMetadata_LibraryGetPlaylistCount(int32_t library);
uint32_t GameMetadata_LibraryGetSeasonCount(int32_t library);
uint32_t GameMetadata_LibraryGetSeasonNumberAt(int32_t library, uint32_t index);
int32_t GameMetadata_LibraryGetTVShowAt(int32_t library, uint32_t index);
uint32_t GameMetadata_LibraryGetTVShowCount(int32_t library);
int32_t GameMetadata_LibraryGetTrackAt(int32_t library, uint32_t index);
uint32_t GameMetadata_LibraryGetTrackCount(int32_t library);
uint8_t GameMetadata_LibraryGetTrackDataByte905(int32_t library);
uint8_t GameMetadata_LibraryGetTrackDataByte906(int32_t library);
void GameMetadata_LibraryReset(int32_t library);
void GameMetadata_LibrarySelectAlbum(int32_t library, int32_t filter);
void GameMetadata_LibrarySelectArtist(int32_t library, int32_t filter);
void GameMetadata_LibrarySelectComposer(int32_t library, int32_t filter);
void GameMetadata_LibrarySelectGenre(int32_t library, int32_t filter);
void GameMetadata_LibrarySelectPlaylist(int32_t library, int32_t playlist);
void GameMetadata_LibrarySelectSeasonAt(int32_t library, uint32_t index);
void GameMetadata_LibrarySelectTVShow(int32_t library, int32_t filter);
void GameMetadata_LibrarySetAlbumOrder(int32_t library);
void GameMetadata_LibrarySetArtistOrder(int32_t library);
void GameMetadata_LibrarySetBrowserFlagEF8(int32_t library);
void GameMetadata_LibrarySetBrowserFlagEF9(int32_t library);
void GameMetadata_LibrarySetComposerOrder(int32_t library);
void GameMetadata_LibrarySetDatabaseOrder(int32_t library);
void GameMetadata_LibrarySetGenreOrder(int32_t library);
void GameMetadata_LibrarySetKindMasks(int32_t library, uint32_t include_kinds, uint32_t exclude_kinds);
void GameMetadata_LibrarySetOrderFlag(int32_t library, uint8_t flag);
void GameMetadata_LibrarySetOrderMode7(int32_t library);
void GameMetadata_LibrarySetOrderMode8(int32_t library);
void GameMetadata_LibrarySetOrderMode9(int32_t library);
void GameMetadata_LibrarySetTitleOrder(int32_t library);
void GameMetadata_PhotoAlbumCopyName(int32_t album, char *buffer, uint32_t *inout_bytes);
void GameMetadata_PhotoAlbumDestroy(int32_t album);
int32_t GameMetadata_PhotoAlbumGetImageAt(int32_t album, uint32_t index);
uint32_t GameMetadata_PhotoAlbumGetImageCount(int32_t album);
uint8_t GameMetadata_PhotoAlbumGetPlayMusic(int32_t album);
int32_t GameMetadata_PhotoAlbumGetPlaylist(int32_t album);
int32_t GameMetadata_PhotoAlbumGetTrack(int32_t album);
int GameMetadata_PhotoAlbumIsValid(int32_t album);
int32_t GameMetadata_PhotoLibraryCreate(void);
void GameMetadata_PhotoLibraryDestroy(int32_t photo_library);
int32_t GameMetadata_PhotoLibraryFindAlbum(int32_t photo_library, const char *name, int32_t name_bytes);
int32_t GameMetadata_PhotoLibraryGetAlbumAt(int32_t photo_library, uint32_t index);
uint32_t GameMetadata_PhotoLibraryGetAlbumCount(int32_t photo_library);
void GameMetadata_PhotoLibraryGetFormat(struct GameImageFormat *out, int32_t photo_library, int16_t format_id);
uint32_t GameMetadata_PhotoLibraryGetFormatCount(int32_t photo_library);
int32_t GameMetadata_PhotoLibraryGetFormatIdAt(int32_t photo_library, uint32_t index);
int32_t GameMetadata_PhotoLibraryGetImageAt(int32_t photo_library, uint32_t index);
int32_t GameMetadata_PhotoLibraryGetImageById(int32_t photo_library, uint32_t artwork_id);
uint32_t GameMetadata_PhotoLibraryGetImageCount(int32_t photo_library);
void GameMetadata_PlaylistCopyName(int32_t playlist, char *buffer, uint32_t *inout_bytes);
void GameMetadata_PlaylistDestroy(int32_t playlist);
uint16_t GameMetadata_PlaylistGetCount(int32_t playlist);
uint64_t GameMetadata_PlaylistGetPersistentId(int32_t playlist);
int32_t GameMetadata_PlaylistGetTrackAt(int32_t playlist, uint32_t index, uint32_t order_mode);
int GameMetadata_PlaylistIsOnTheGo(int32_t playlist);
int GameMetadata_PlaylistIsValid(int32_t playlist);
int GameMetadata_PlaylistRefresh(int32_t playlist);
int GameMetadata_PlaylistRemoveEntryAt(int32_t playlist, uint32_t index, uint32_t order_mode, int reverse);
void GameMetadata_TrackCopyAlbum(int32_t track, char *buffer, uint32_t *inout_bytes);
void GameMetadata_TrackCopyArtist(int32_t track, char *buffer, uint32_t *inout_bytes);
void GameMetadata_TrackCopyCategory(int32_t track, char *buffer, uint32_t *inout_bytes);
void GameMetadata_TrackCopyComment(int32_t track, char *buffer, uint32_t *inout_bytes);
void GameMetadata_TrackCopyComposer(int32_t track, char *buffer, uint32_t *inout_bytes);
void GameMetadata_TrackCopyDescription(int32_t track, char *buffer, uint32_t *inout_bytes);
void GameMetadata_TrackCopyDisplayArtist(int32_t track, char *buffer, uint32_t *inout_bytes);
void GameMetadata_TrackCopyFileType(int32_t track, char *buffer, uint32_t *inout_bytes);
void GameMetadata_TrackCopyGenre(int32_t track, char *buffer, uint32_t *inout_bytes);
void GameMetadata_TrackCopyGrouping(int32_t track, char *buffer, uint32_t *inout_bytes);
void GameMetadata_TrackCopyPath(int32_t track, char *buffer, uint32_t *inout_bytes);
void GameMetadata_TrackCopyPodcastRssUrl(int32_t track, char *buffer, uint32_t *inout_bytes);
void GameMetadata_TrackCopyRecordString48(int32_t track, char *buffer, uint32_t *inout_bytes);
void GameMetadata_TrackCopyShowName(int32_t track, char *buffer, uint32_t *inout_bytes);
void GameMetadata_TrackCopyTitle(int32_t track, char *buffer, uint32_t *inout_bytes);
void GameMetadata_TrackDestroy(int32_t track);
uint16_t GameMetadata_TrackGetBitrateKbps(int32_t track);
uint32_t GameMetadata_TrackGetBookmarkMs(int32_t track);
void GameMetadata_TrackGetDateAdded(struct DateTime *out, int32_t track);
void GameMetadata_TrackGetDateModified(struct DateTime *out, int32_t track);
uint16_t GameMetadata_TrackGetDiscNumber(int32_t track);
uint32_t GameMetadata_TrackGetDurationMs(int32_t track);
uint32_t GameMetadata_TrackGetDurationSeconds(int32_t track);
uint16_t GameMetadata_TrackGetEQSettingsId(int32_t track);
int GameMetadata_TrackGetEntryId(int32_t track, uint32_t *out_id);
int GameMetadata_TrackGetEntryWord18(int32_t track, uint32_t *out_value);
uint32_t GameMetadata_TrackGetFileSizeBytes(int32_t track);
uint64_t GameMetadata_TrackGetGaplessData(int32_t track);
void GameMetadata_TrackGetLastPlayed(struct DateTime *out, int32_t track);
void GameMetadata_TrackGetLastSkipped(struct DateTime *out, int32_t track);
uint64_t GameMetadata_TrackGetPersistentId(int32_t track);
uint32_t GameMetadata_TrackGetPlayCount(int32_t track);
uint32_t GameMetadata_TrackGetPostgap(int32_t track);
uint32_t GameMetadata_TrackGetPregap(int32_t track);
int32_t GameMetadata_TrackGetRating(int32_t track);
uint32_t GameMetadata_TrackGetRecordWordF4(int32_t track);
int GameMetadata_TrackGetReleaseDate(int32_t track, struct DateTime *out);
uint64_t GameMetadata_TrackGetSampleCount(int32_t track);
uint32_t GameMetadata_TrackGetSeasonNumber(int32_t track);
uint32_t GameMetadata_TrackGetSkipCount(int32_t track);
uint32_t GameMetadata_TrackGetStartTimeMs(int32_t track);
uint32_t GameMetadata_TrackGetStopTimeMs(int32_t track);
uint16_t GameMetadata_TrackGetTrackNumber(int32_t track);
float GameMetadata_TrackGetVolumeAdjustment(int32_t track);
uint16_t GameMetadata_TrackGetYear(int32_t track);
int GameMetadata_TrackHasArtworkFlag(int32_t track);
int GameMetadata_TrackHasLyricsFlag(int32_t track);
int GameMetadata_TrackHasPodcastFlag(int32_t track);
void GameMetadata_TrackIncrementPlayCount(int32_t track);
void GameMetadata_TrackIncrementSkipCount(int32_t track);
int GameMetadata_TrackIsAIFF(int32_t track);
int GameMetadata_TrackIsAudiobook(int32_t track);
int GameMetadata_TrackIsM4A(int32_t track);
int GameMetadata_TrackIsM4B(int32_t track);
int GameMetadata_TrackIsM4P(int32_t track);
int GameMetadata_TrackIsMP3(int32_t track);
int GameMetadata_TrackIsMP4Audio(int32_t track);
int GameMetadata_TrackIsMusicVideo(int32_t track);
int GameMetadata_TrackIsTVShow(int32_t track);
int GameMetadata_TrackIsValid(int32_t track);
int GameMetadata_TrackIsVideo(int32_t track);
int GameMetadata_TrackIsWAV(int32_t track);
int GameMetadata_TrackRemembersPosition(int32_t track);
void GameMetadata_TrackSetBookmarkMs(int32_t track, uint32_t bookmark_ms);
void GameMetadata_TrackSetRating(int32_t track, int32_t rating);
void GameRuntime_AppendCompletedRequest(void *runtime, struct GameFileRequest *request);
void GameRuntime_AppendInputEvent(void *runtime, uint8_t button, uint8_t type, uint32_t timestamp);
uint32_t GameRuntime_ChooseFrameInterval(void *runtime);
void *GameRuntime_Get(void);
void GameRuntime_InvokeFrameCallback(void *runtime);
int GameRuntime_LoadExecutableAndResolveImports(void *runtime);
int GameRuntime_LoadManifestAndLaunch(void *runtime);
int GameRuntime_RequestLaunch(void *runtime, struct NativeString *identifier, uint8_t storage, uint32_t notification);
int GameRuntime_RequestStop(void *runtime, uint32_t reason);
int GameRuntime_ShouldContinueFrames(void *runtime);
struct GameFileRequest *GameRuntime_TakeCompletedRequests(void *runtime);
void GameRuntime_WaitUntilIdle(void *runtime);
int GameSaveFile_Close(uint32_t slot);
int GameSaveFile_Open(uint32_t directory_kind, const char *relative_path, int *out_slot);
int GameSaveFile_Read(uint32_t slot, void *buffer, int *byte_count, int whence, uint32_t offset);
int GameSaveFile_Retain(uint32_t slot);
int GameSaveFile_Write(uint32_t slot, const void *buffer, int byte_count);
void GameSaveSlot_Flush(void *slot);
void GameSaveSlot_Free(void *slot);
int GameSaveSlot_IsBound(void *slot);
int GameSaveSlot_Read(void *slot, void *buffer, int *byte_count, int whence, uint32_t offset);
void GameSaveSlot_Release(void *slot);
int GameSaveSlot_Store(void *slot, const void *buffer, uint32_t byte_count);
int GameSaveTable_Close(void *table, uint32_t slot);
void GameSaveTable_FlushAll(void *table);
void *GameSaveTable_Get(void);
int GameSaveTable_Open(void *table, uint32_t directory_kind, const char *relative_path, int *out_slot);
int GameSaveTable_Read(void *table, uint32_t slot, void *buffer, int *byte_count, int whence, uint32_t offset);
int GameSaveTable_Retain(void *table, uint32_t slot);
int GameSaveTable_Write(void *table, uint32_t slot, const void *buffer, int byte_count);
uint32_t GameScreen_Activate(void *controller, uint32_t entering);
uint32_t GameScreen_Deactivate(void *controller, uint32_t leaving);
uint32_t GameScreen_StopGame(void *controller, uint32_t leaving);
int32_t GameSettings_GetValue(const char *name, void *out_value, uint32_t *size);
int32_t GameSettings_ReadLanguageIndex(int32_t preference, void *out_value, uint32_t *size, const void *argument);
int32_t GameSettings_ReadMappedString(int32_t preference, void *out_value, uint32_t *size, const void *table);
void *GameSound_Construct(void *sound);
int GameSound_Create(void);
int GameSound_Destroy(int sound);
uint32_t GameSound_GetBitsPerSample(int sound);
uint32_t GameSound_GetByteCount(int sound);
uint32_t GameSound_GetChannels(int sound);
const void *GameSound_GetData(int sound);
uint8_t GameSound_GetFlagC(int sound);
int GameSound_GetFlags(int sound);
uint32_t GameSound_GetLeadInMilliseconds(int sound);
int GameSound_GetNext(int sound);
int32_t GameSound_GetPan(int sound);
uint32_t GameSound_GetPlayCount(int sound);
uint32_t GameSound_GetSampleRate(int sound);
uint32_t GameSound_GetSpeed(int sound);
uint32_t GameSound_GetSpeedScale(void);
int GameSound_GetState(int sound);
uint32_t GameSound_GetTailMilliseconds(int sound);
uint32_t GameSound_GetVoicePosition(int sound);
uint32_t GameSound_GetVolume(int sound);
uint32_t GameSound_GetZero(void);
int GameSound_IsPlaying(int sound);
int GameSound_Pause(int sound);
int GameSound_Play(int sound);
int GameSound_Resume(int sound);
int GameSound_SetBitsPerSample(int sound, uint32_t bits);
int GameSound_SetByteCount(int sound, uint32_t byte_count);
void GameSound_SetChainState(void *sound, uint32_t state);
int GameSound_SetChannels(int sound, uint32_t channels);
int GameSound_SetData(int sound, const void *samples);
int GameSound_SetFlagC(int sound, uint8_t value);
int GameSound_SetFlags(int sound, uint8_t flags);
int GameSound_SetLeadInMilliseconds(int sound, uint32_t milliseconds);
int GameSound_SetMusicDuck(int sound, uint32_t level, uint32_t milliseconds);
int GameSound_SetNext(int sound, int next_sound);
int GameSound_SetPan(int sound, int32_t pan);
int GameSound_SetPlayCount(int sound, uint32_t count);
int GameSound_SetSampleRate(int sound, uint32_t hertz);
int GameSound_SetSpeed(int sound, uint32_t speed);
int GameSound_SetState(int sound, uint8_t state);
int GameSound_SetTailMilliseconds(int sound, uint32_t milliseconds);
int GameSound_SetVolume(int sound, uint32_t volume);
int GameSound_Stop(int sound);
int GameSound_Unused(int sound);
int GameSystem_GetBacklightLevel(void);
int GameSystem_GetBatteryLevel(void);
void GameSystem_GetDateTime(uint32_t out_fields[6]);
int GameSystem_GetGameName(char *out_name, int capacity, int localized);
uint32_t GameSystem_GetGamesPlatformId(void);
int GameSystem_GetPath(uint32_t directory_kind, char *out_path, int *size, const char *relative_path);
int GameSystem_IsExternalPowerConnected(void);
int GameSystem_IsModelCode1(void);
void GameSystem_SetBacklightDimmed(int dimmed);
int GameSystem_SetBacklightEnabled(int enabled);
int GameSystem_SetBacklightLevel(int percent);
void GameSystem_Sleep(uint32_t milliseconds);
struct GameUser *GameUserList_Add(void *users, const char *name);
int GameUserList_Transfer(void *users, int save);
struct GameUser *GameUser_Add(const char *name);
void GameUser_CopyDateAdded(void *out_date, struct GameUser *user);
void GameUser_CopyDateModified(void *out_date, struct GameUser *user);
struct GameUser *GameUser_FindById(uint32_t id);
struct GameUser *GameUser_GetAt(uint32_t index);
uint32_t GameUser_GetCount(void);
uint16_t GameUser_GetId(struct GameUser *user);
const char *GameUser_GetName(struct GameUser *user);
void GameUser_Remove(struct GameUser *user);
void GameUser_SetName(struct GameUser *user, const char *name);
uint32_t GamesMenuScreenController_Deactivate(void *controller, uint32_t leaving);
int GamesMenu_HandleSelect(void *controller);
void GamesService_AbortGame(void *service);
uint32_t GamesService_BuildList(void *service);
void GamesService_ClearList(void *service);
void GamesService_ClearPendingArtworkRow(void *service, uint32_t row);
void GamesService_FinishGame(void *service);
void *GamesService_Get(void);
int GamesService_GetArtworkId(void *service, uint32_t index, uint32_t *out_id);
int GamesService_GetArtworkPath(void *service, uint32_t artwork_id, struct NativePath *out);
uint8_t GamesService_GetArtworkStorage(void *service, uint32_t artwork_id);
int GamesService_GetIndexedProperty(void *service, uint32_t type, uint32_t property, uint32_t index, void **out);
int GamesService_HandleEvent(void *service, void *event);
int GamesService_Init(void *service);
uint8_t GamesService_IsGameActive(void *service);
void GamesService_RequestSelectedGameLaunch(void *service);
void GamesService_ResetAfterGame(void *service);
void GamesService_ScanRoot(void *service, void *list, uint32_t volume, const char *root);
void GamesService_StopGame(void *service);
int GeniusDatabase_Close(void);
void *GeniusDatabase_Get(void);
int GeniusDatabase_Open(void);
void *GeniusHost_Create(void);
int GeniusLib_GetVersionLimits(uint32_t *limits);
void *GeniusLib_Inflate(const void *data, uint32_t bytes, uint32_t growth);
uint64_t GeniusLib_NextTrack(void *generator);
void *GeniusMix_GetInstance(void);
int GeniusMix_IsPlaying(void *mix);
int GeniusMix_IsSelectedPlaying(void *mix);
void GeniusMix_Load(void *mix, void *library_reference);
int GeniusMix_SelectNext(void *mix);
int GeniusMix_SelectPrevious(void *mix);
int GeniusMix_Start(void *mix);
void GeniusMix_Unload(void *mix);
int GeniusMixes_DispatchAction(void *controller, const char *action, uint32_t argument);
int GeniusMixes_HandlePlaylistReady(void *controller, uint32_t argument);
int GeniusMixes_HandleSelectMix(void *controller, uint32_t argument);
int GeniusPlaylistBuilder_HasMinimum(void *builder);
void GeniusPlaylistBuilder_Release(void *builder);
void *GeniusQueries_Create(void *queries);
void *GeniusQueries_ReadConfig(void *statement, uint32_t *out_bytes, uint32_t *out_version);
void GeniusSliderView_Draw(void *view, void *draw_argument, const int32_t *clip);
void GeniusSliderView_DrawFill(void *view, void *context, const int32_t *rect);
void GeniusSliderView_DrawIcon(void *view, void *context, const int32_t *rect);
void GeniusSliderView_DrawKnob(void *view, void *context, const int32_t *rect);
void GeniusSliderView_DrawLabel(void *view, void *context, const int32_t *rect);
void GeniusSliderView_DrawWell(void *view, void *context, const int32_t *rect);
int GeniusSliderView_HandleWheel(void *view, void *event);
void GeniusSliderView_LoadBitmapCaches(void *view);
void GeniusSliderView_ResetKnob(void *view);
int Genius_AddRowToOnTheGo(void *controller, int row);
int Genius_CanStartForItem(void *genius, struct MediaItem *item);
int Genius_DispatchAction(void *controller, const char *action, uint32_t argument);
void *Genius_GetInstance(void);
void Genius_GetItem(void *genius, uint32_t row, void *item);
void Genius_GetVersionLimits(void *genius, uint32_t *out);
void Genius_Load(void *genius);
int Genius_MapVisibleRow(void *genius, int row);
int Genius_SavePlaylist(struct MediaList *list, struct MediaList **out_list, uint32_t index, int copy);
int Genius_StartForItem(void *genius, struct MediaItem *item);
int GenresController_SelectRow(void *controller, int index, int reset_selection);
uint32_t GetCachedHardwareVersion(void);
int GlobalController_HandleAction(void *controller, const char *action, uint32_t argument);
int GlyphCache_Build(void *cache, void *glyph_indices, uint32_t kind, int render);
int GlyphCache_FreeStrike(void *cache, void *strike);
void *GlyphCache_GetForFont(void *font);
void GlyphCache_PurgeStrikes(void *cache);
int GpioInterrupt_Disable(uint32_t pin);
int GpioInterrupt_Enable(uint32_t pin, uint32_t level_triggered);
void GpioInterrupt_HandleGroup(uint32_t group);
int GpioInterrupt_Install(uint32_t pin, uint32_t a, uint32_t b, void (*handler)(void *), void *argument, void *semaphore);
int GpioInterrupt_SetPolarity(uint32_t pin, uint32_t high);
void Gpio_ApplyConfig(const void *records);
int Gpio_Configure(uint32_t pin, uint32_t function, uint32_t value);
int Gpio_ReadPin(uint32_t pin, uint32_t *value);
void Gpio_SaveConfig(void *records);
int Gpio_WritePin(uint32_t pin, uint32_t value);
void *GraniteLayerManager_Construct(void *manager, uint32_t output);
void *GraniteLayerManager_Get(uint32_t output);
void *GraniteLayerManager_GetLayer(void *manager, uint32_t layer);
int GraniteLayerManager_IsUnused(void *manager);
void GraniteLayerManager_LockLayers(void *manager);
void GraniteLayerManager_PopOrder(void *manager);
void GraniteLayerManager_PushOrder(void *manager);
int GraniteLayerManager_Resume(void *manager);
void GraniteLayerManager_SetBackgroundColor(void *manager, uint32_t color);
void GraniteLayerManager_SetDriverCallback(void *manager, void *callback);
void GraniteLayerManager_SetLayerInUse(void *manager, uint32_t layer, int in_use);
void GraniteLayerManager_SetLayerOrder(void *manager, uint32_t first, uint32_t second, uint32_t third, uint32_t fourth, uint32_t fifth);
void GraniteLayerManager_SetOrder(void *manager, uint8_t order, uint8_t argument);
int GraniteLayerManager_SetTVConnection(void *manager, uint8_t connection);
void GraniteLayerManager_SetTVOrder(void *manager, uint32_t video, const uint8_t *priorities);
int GraniteLayerManager_SetTVStandard(void *manager, uint8_t standard);
int GraniteLayerManager_SetTVWideScreen(void *manager, uint8_t wide);
int GraniteLayerManager_SetVideoFit(void *manager, uint8_t fit);
void GraniteLayerManager_StartTVOut(void *manager);
void GraniteLayerManager_StopTVOut(void *manager);
int GraniteLayerManager_Suspend(void *manager);
void GraniteLayerManager_SyncSurfaces(void *manager);
void GraniteLayerManager_UnlockLayers(void *manager);
void GraniteLayerManager_Update(void *manager);
void GraphicsContext_ClearRect(void *context, const int32_t *rect);
void *GraphicsContext_ConstructDefault(void *context);
void GraphicsContext_CopyRect(void *context, void *source, const int32_t *source_rect, const int32_t *rect, uint32_t alpha, const int32_t *fade_rect);
void GraphicsContext_Destroy(void *context);
void GraphicsContext_DrawCharacters(void *context, const char *text, int count);
void GraphicsContext_DrawLine(void *context, int x0, int y0, int x1, int y1);
void GraphicsContext_DrawUtf16(void *context, const uint16_t *text, int count);
void GraphicsContext_DrawUtf8(void *context, const char *text);
int GraphicsContext_DrawUtf8InWidth(void *context, const char *text, int width, uint32_t align);
int GraphicsContext_DrawUtf8Truncated(void *context, const char *text, const char *ellipsis, int width, uint32_t align, uint32_t mode);
void GraphicsContext_DrawWrappedCharacters(void *context, const char *text, int count, const int32_t *rect, uint32_t align, int line_gap, uint32_t unused, void *lines, void *layout);
void GraphicsContext_DrawWrappedTruncated(void *context, const char *text, const char *ellipsis, const int32_t *rect, uint32_t align, int line_gap, uint32_t mode);
void GraphicsContext_DrawWrappedUtf8(void *context, const char *text, const int32_t *rect, uint32_t align, int line_gap, void *lines, void *layout);
void GraphicsContext_FillRect(void *context, const int32_t *rect);
int GraphicsContext_FitWidth(void *context, const char *text, int count, int width, int *out_width);
void GraphicsContext_FrameRect(void *context, const int32_t *rect);
int GraphicsContext_GetFontAscent(void *context);
int GraphicsContext_GetFontDescent(void *context);
int GraphicsContext_GetFontLineHeight(void *context);
void *GraphicsContext_InitFromBitmapResource(void *context, void *bitmap, const void *resource);
void *GraphicsContext_InitWithBitmap(void *context, void *bitmap);
int GraphicsContext_MeasureUtf8(void *context, const char *text);
int GraphicsContext_MeasureWrappedCharacters(void *context, const char *text, int count, int width, int line_gap, uint32_t unused, int *out_width);
int GraphicsContext_MeasureWrappedUtf8(void *context, const char *text, int width, int line_gap);
void GraphicsContext_SetBackgroundColor(void *context, const uint8_t *rgba);
void GraphicsContext_SetColor(void *context, const uint8_t *rgba);
void GraphicsContext_SetDrawMode(void *context, uint8_t mode);
void GraphicsContext_SetFont(void *context, const uint32_t *font);
void GraphicsContext_SetOrigin(void *context, int x, int y);
void GraphicsContext_SetTextPen(void *context, int x, int baseline);
int GraphicsManager_Init(void *graphics);
void *GrowWindowTransition_Construct(void *memory, void *old_surface, void *new_surface, void *width, void *height, void *alpha, uint8_t overlay_is_old);
void H264Decoder_ClearRegisters(void *decoder);
int H264Decoder_Close(void *decoder);
void *H264Decoder_Construct(void *decoder);
int H264Decoder_DecodeFrame(void *decoder, uint8_t *data, uint32_t size, void *surface, void *second_surface);
void H264Decoder_EnableInterrupt(void);
void *H264Decoder_Get(void);
void H264Decoder_OnInterrupt(void);
int H264Decoder_Open(void *decoder, const void *info);
void H264Decoder_Reset(void *decoder);
int H264Decoder_RunHardware(void *decoder, void *surface, void *second_surface);
void HPhoneDetTask_Run(void);
void HardwareEvent_Deliver(uint32_t index, uint32_t *argument);
int HardwareEvent_Dispatch(uint32_t index, uint32_t *argument);
void HardwareEvent_HandleChanges(uint32_t changes);
int HardwareEvent_MapSource(uint32_t source, uint8_t *out_index);
void HardwareEvent_Post(uint32_t source);
void HardwareEvent_PostWithArgument(uint32_t source, uint32_t argument);
int HardwareEvent_SetHandler(int (*handler)(uint32_t index, uint32_t *argument));
void *HardwareTest_Get(void);
void HardwareTest_PlayTone(void *self, uint32_t tone_value, uint32_t duration);
void HardwareTest_PostKey(void *self, uint32_t key, int down);
void HardwareTest_Reset(void *self);
int HardwareTest_SetAnalogPlayback(void *self, int on);
void HardwareTest_SetBacklight(void *self, int on);
int HardwareTest_SetUSBRole(void *self, int value);
void HardwareTest_Sleep(void *self);
uint32_t HeadphoneJack_IsPlugged(void);
uint32_t HeadphoneJack_ReadPin(void);
void *HeapBuffer_Create(uint32_t bytes);
void *HeapBuffer_CreateUnzeroed(uint32_t bytes);
void HeapBuffer_Destroy(void *buffer);
uint32_t HeapBuffer_GetLength(const void *buffer);
int HeapBuffer_Grow(void **buffer, int32_t delta);
int HeapBuffer_Resize(void *buffer, uint32_t bytes);
void Heap_AddRegion(void *heap, void *base, uint32_t bytes);
void *Heap_Allocate(uint32_t byte_count);
void *Heap_AllocateBlock(void *heap, uint32_t byte_count, int zero, uint8_t tag, void *old, int copy, int quiet);
void *Heap_AllocateWithTag(uint32_t byte_count, uint32_t tag);
void *Heap_AllocateZeroed(uint32_t byte_count);
void Heap_Construct(void *heap, void *base, uint32_t bytes);
void Heap_CountBlock(void *heap, void *block, uint32_t tag);
void Heap_Free(void *allocation);
void Heap_FreeBlock(void *heap, void *allocation, uint32_t tag);
void Heap_FreeIfSet(void *allocation);
void Heap_FreeWithTag(void *allocation, uint32_t tag);
uint32_t Heap_GetTotalBytes(void);
void *Heap_InsertFreeBlock(void *heap, void *block);
void Heap_Lock(void *heap);
void *Heap_TakeFreeBlock(void *heap, uint32_t block_bytes, uint32_t tag);
void Heap_Unlock(void *heap);
int HfsBTreeFile_GetBlock(void *file_ref, uint32_t node, uint32_t options, void *block);
int HfsBTreeFile_ReleaseBlock(void *file_ref, void *block, uint32_t options);
int HfsVolume_DeleteFile(void *volume, struct NativeString *path);
int HfsVolume_GetInfo(void *volume, struct NativeString *path, void *out_info);
int HfsVolume_Mount(void *volume);
int HfsVolume_Open(void *volume, struct NativeString *path, int read_only, int *out_descriptor, uint32_t *out_size);
int HfsVolume_ResolveParent(void *volume, struct NativeString *path, uint32_t *out_parent_id, struct NativePath *out_name);
void Hibernate_Enter(int power_off);
void Hibernate_RestoreIram(void);
void Hibernate_Resume(void);
int HoldSwitch_GetLogicalState(void);
int HoldSwitch_ReadHardwareBit(uint32_t *out_raw_bit);
int32_t HoldSwitch_ReadSetting(int32_t preference, void *out_value, uint32_t *size, const void *argument);
void I2C0_HandleInterrupt(void);
int I2C0_Lock(void);
int I2C0_Read(uint32_t address, uint32_t count, uint8_t *bytes);
int I2C0_RecoverBus(void);
int I2C0_Unlock(void);
int I2C0_Write(uint32_t address, uint32_t count, const uint8_t *bytes);
void I2SDevice_QueueTransfer(void *device, uint32_t bytes, void *buffer);
void I2SDevice_StartTransfer(void *device, uint32_t bytes, void *buffer);
int I2S_Configure(uint32_t block, uint32_t direction, uint32_t high, uint32_t low);
int I2S_Configure_thunk(uint32_t block, uint32_t direction, uint32_t high, uint32_t low);
uint32_t I2S_GetBase(uint32_t block);
int I2S_Start(uint32_t block, uint32_t direction);
int I2S_Start_thunk(uint32_t block, uint32_t direction);
void *IAPArtwork_GetLibrary(void);
int IAPArtwork_SendFormats(void *lingo, void *packet);
int IAPArtwork_SendTrackArtworkData(void *lingo, void *packet, uint64_t track_dbid, uint32_t format_id, uint32_t time_ms);
int IAPArtwork_SendTrackArtworkTimes(void *lingo, void *packet, uint64_t track_dbid, uint32_t format_id, uint32_t start, uint32_t count);
uint32_t IAPDigitalAudio_ChooseRate(uint32_t rate);
int IAPDigitalAudio_HandleCommand(void *lingo, uint32_t *packet);
uint32_t IAPDigitalAudio_HandleEvent(void *lingo, uint32_t event, uint32_t value);
int IAPDigitalAudio_IsRateSupported(uint32_t rate);
int IAPDigitalAudio_Reset(void *lingo);
int IAPDigitalAudio_SendTrackAudioAttributes(void *lingo, int force);
void IAPDisabledLingo_Construct(void *lingo);
int IAPDisplayRemote_HandleCommand(void *lingo, void *packet);
int IAPDisplayRemote_HandleEvent(void *lingo, uint32_t event, uint32_t value);
int IAPEqualizer_HandleCommand(void *lingo, void *packet);
int IAPEqualizer_HandleEvent(void *lingo, uint32_t event, uint32_t value);
int IAPEqualizer_RequestCurrentPreset(void *lingo);
int IAPEqualizer_RequestPresetCount(void *lingo);
int IAPEqualizer_RequestPresetName(void *lingo, uint8_t index);
int IAPEqualizer_SendPreset(void *lingo, uint8_t index);
int IAPExtendedInterface_EnterRemoteUI(void);
int IAPExtendedInterface_ExitRemoteUI(void);
int IAPExtendedInterface_GetRemoteUIMode(uint8_t *out_active);
int IAPExtendedInterface_GetTrackArtworkData(void *lingo, void *packet);
int IAPExtendedInterface_GetTrackArtworkTimes(void *lingo, void *packet);
int IAPExtendedInterface_HandleCommand(void *lingo, void *packet);
int IAPExtendedInterface_SendChapterInfo(void *lingo, void *packet);
int IAPExtendedInterface_SendChapterName(void *lingo, void *packet);
int IAPExtendedInterface_SendChapterPlayStatus(void *lingo, void *packet);
int IAPExtendedInterface_SetChapter(void *lingo, void *packet);
int IAPExtendedInterface_SetDisplayImage(void *lingo, void *packet);
int IAPGeneral_HandleCommand(void *lingo, void *packet);
int IAPGeneral_HandleEvent(void *lingo, uint32_t event, uint32_t value);
int IAPHardwareTest_HandleCommand(void *lingo, void *packet);
int IAPHardwareTest_HandleEvent(void *lingo, uint32_t event, uint32_t value);
void *IAPIncomingThread_Create(void *manager);
void IAPIncoming_HandleData(void *thread, void *data);
int IAPIncoming_HandleMessage(void *thread, void *message);
int IAPIncoming_HandlePacket(void *thread, void *packet);
int IAPIncoming_Post(void *thread, uint32_t message, uint32_t bytes, const void *payload);
int IAPIncoming_PostData(void *thread, void *data, int keep);
void IAPIncoming_PostPacket(void *thread, void *packet);
void IAPIncoming_ResumeTransport(void *thread);
int IAPLingo_AddOpenRequest(void *lingo, uint32_t accessory, uint32_t transaction, uint32_t command, uint32_t value, uint32_t milliseconds);
int IAPLingo_TakeOpenRequest(void *lingo, uint32_t accessory, uint16_t *transaction, uint16_t *command, uint32_t *out_value);
void *IAPManager_Get(void);
void IAPManager_GetModes(void *manager, uint8_t *mode, uint8_t *previous_mode);
int IAPManager_GetPortAuthState(void *manager, int port);
int IAPManager_IsPortAuthenticated(void *manager, int port);
int IAPMicrophone_HandleCommand(void *lingo, void *packet);
int IAPMicrophone_HandleEvent(void *lingo, uint32_t event, uint32_t value);
uint32_t IAPPorts_GetLingoEvents(void *ports, int lingo);
void *IAPPorts_GetTransport(void *ports, int port);
void IAPPorts_ResetPort(void *ports, int port);
void IAPPorts_SetLingoEvents(void *ports, int lingo, uint32_t events);
void IAPPorts_SetTransport(void *ports, int port, void *transport);
int IAPSimpleRemote_HandleCommand(void *lingo, void *packet);
int IAPSimpleRemote_HandleEvent(void *lingo, uint32_t event, uint32_t value);
int IAPSports_HandleCommand(void *lingo, void *packet);
int IAPSports_HandleEvent(void *lingo, uint32_t event, uint32_t value);
int IAPStorage_CloseFile(void *lingo, uint32_t port, uint32_t handle);
int IAPStorage_FinishFeatureFile(void *lingo, uint32_t port, uint32_t handle);
int IAPStorage_HandleCommand(void *lingo, void *packet);
int IAPStorage_HandleEvent(void *lingo, uint32_t event, uint32_t value);
int IAPStorage_OpenFeatureFile(void *lingo, uint32_t port, const uint8_t *payload, uint32_t bytes, uint8_t *out_handle);
int IAPStorage_OpenFile(void *lingo, uint32_t port, uint32_t mode, const char *path, uint8_t *out_handle);
int IAPStorage_WriteFile(void *lingo, uint32_t port, uint32_t handle, uint32_t offset, uint32_t count, const uint8_t *data);
int IAPTransmitter_HandleEvent(void *lingo, uint32_t event, uint32_t value);
int IAPTuner_HandleEvent(void *lingo, uint32_t event, uint32_t value);
int IAPTuner_HandlePacket(void *lingo, void *packet);
int IAPUSBHost_HandleCommand(void *lingo, void *packet);
int IAPUSBHost_HandleEvent(void *lingo, uint32_t event, uint32_t value);
int IAP_BuildPacketFrame(void *packet);
uint32_t IAP_GetPacketAccessoryId(void *packet);
void *IAP_GetPacketFrame(void *packet);
uint16_t IAP_GetPacketFrameLength(void *packet);
int16_t IAP_GetPayloadLimit(void *session, int lingo);
int IAP_VerifyDeviceSignatureAlternate(void *authentication, void *signature, uint32_t signature_bytes);
int IAP_VerifyDeviceSignatureRSA(void *manager, uint32_t channel, uint32_t key_id, void *signature, uint32_t signature_bytes);
uint32_t ID3v2_SyncsafeToUint32(const uint8_t *bytes);
uint32_t IRQ_DisableSave(void);
void *IRQ_Dispatch(uint32_t *frame);
void IRQ_RestoreState(uint32_t cpsr);
int ITunesDB_CheckHash(void *hash, const void *expected, uint32_t bytes);
int ITunesDB_CheckSignature(void *reader, const void *hash, const void *signature);
int ITunesDB_CreateHash(void **out_hash, const void *device_id);
int ITunesDB_DeriveHashKey(const uint8_t *device_id, uint8_t *key);
int ITunesDB_ExpandHashPair(const uint8_t *pair, uint8_t *out);
uint32_t ITunesDB_GetFileTime(void);
int ITunesDB_ImportCachedString(void *reader, uint32_t encoding, uint32_t mhod_type, void *cache, uint32_t *token, uint32_t glyph_field, int collect);
int ITunesDB_ImportPlaylistDataset(void *reader);
int ITunesDB_ImportPlaylistOrderIndex(void *reader, struct MediaList *list, uint32_t *buffer, uint32_t byte_count);
int ITunesDB_ImportTrackDataset(void *reader);
uint32_t ITunesDB_MapSortType(uint32_t sort_type);
int ITunesDB_ReadDeviceId(void *reader);
int ITunesDB_ReadImportBytes(void *reader, void *destination, uint32_t bytes);
int ITunesDB_SkipImportBytes(void *reader, int bytes);
int ITunesDB_UpdateHash(void *hash, const void *data, uint32_t bytes);
int ITunesUEpisodes_BuildAndShowContextualMenu(void *controller);
int ITunesUEpisodes_DispatchAction(void *controller, const char *action, uint32_t argument);
void *IconMenuRow_Initialize(void *row, int submenu);
void *IconTitleMenuRow_Initialize(void *row, int submenu);
int Id3File_ReadLyrics(void *file, void **out_data, uint32_t *out_bytes);
void ImportGlyphFields_AddUtf16(void *fields, uint32_t field, const uint16_t *text, uint32_t count);
void Indexed16_ToRgb565(const void *source, uint16_t *target, int width, int height);
void Indexed16_ToYuv420(int width, int height, const void *pixels, uint8_t *y, uint8_t *u, uint8_t *v);
void InputWheel_AccumulateMotion(void);
void InputWheel_ConsumeMotion(int32_t *out_delta, uint32_t *out_flags, uint32_t *out_touch_count);
void InputWheel_ConsumeMotionAndExtra(int32_t *out_delta, uint32_t *out_flags, uint32_t *out_touch_count);
uint32_t InputWheel_ConvertPosition(uint32_t touch);
uint32_t Input_FilterButton(uint32_t key, uint32_t pressed);
void Input_HandleButton(uint32_t button, uint32_t pressed);
void Input_PostKey(uint32_t key, int down, int priority_queue);
void Input_ReleaseAllKeys(void);
void InstructionCache_InvalidateAll(void);
void InterruptController_ClearHandler(void *controller, uint32_t number);
void InterruptController_ClearHandler_thunk(void *controller, uint32_t number);
void InterruptController_Disable(void *controller, uint32_t number);
void InterruptController_Disable_thunk(void *controller, uint32_t number);
void InterruptController_Enable(void *controller, uint32_t number);
void InterruptController_Enable_thunk(void *controller, uint32_t number);
void *InterruptController_Get(void);
void *InterruptController_Get_thunk(void);
void InterruptController_Init(void *controller);
void InterruptController_SetHandler(void *controller, uint32_t number, void (*handler)(void));
void InterruptController_SetHandler_thunk(void *controller, uint32_t number, void (*handler)(void));
void Interrupt_Attach(void *interrupt, void (*handler)(void));
void Interrupt_Destroy(void *interrupt);
void Interrupt_Detach(void *interrupt);
void Interrupt_Disable(void *interrupt);
void Interrupt_Enable(void *interrupt);
void Interrupt_Init(void *interrupt, uint32_t number);
void Interrupt_SetHandler(void *interrupt, void (*handler)(void));
uint32_t Interrupts_MaskAll(void);
void Interrupts_Restore(uint32_t mask);
int JpegDecoder_Decode(int from_memory, const char *path, const void *data, uint32_t bytes, uint8_t *y, uint8_t *cb, uint8_t *cr, uint32_t width, uint32_t height);
void JpegDecoder_StartPass(void *decoder, void *buffer);
void *JpegRequests_Construct(void *requests);
void JpegRequests_Destroy(void *requests);
void *JpegRequests_TakePixels(void *requests, int format_index);
int JpegThumbs_DecodeMemory(void *decoder, const void *data, uint32_t bytes, void *requests);
int JpegThumbs_DecodeToFormats(void *decoder, int from_memory, const char *path, const void *data, uint32_t bytes, void *requests);
int KernelLock_Wait(int *handle);
uint32_t KernelSemaphore_Allocate(void);
void KernelSemaphore_Free(uint32_t semaphore);
int KernelSemaphore_WaitTimeout(uint32_t semaphore, uint32_t ticks);
int Kernel_AckMessage(void *message);
int Kernel_AckMessage_thunk(void *message);
uint32_t Kernel_AllocateTask(void);
uint32_t Kernel_AllocateTask_thunk(void);
void *Kernel_AllocateTimer(void);
void *Kernel_AllocateTimer_thunk(void);
void Kernel_BlockTasks(uint32_t first, uint32_t last);
void Kernel_CallService(uint32_t *request);
void Kernel_ClearSemaphore(uint32_t semaphore);
int Kernel_DefineQueue(uint32_t queue, uint32_t width, uint32_t depth, void *body, uint32_t count);
int Kernel_DefineQueue_thunk(uint32_t queue, uint32_t width, uint32_t depth, void *body, uint32_t count);
int Kernel_DefineTask(uint32_t task, uint32_t priority, void *stack, uint32_t bytes, void (*entry)(void));
void Kernel_DelayTask(uint32_t task, uint32_t ticks);
void Kernel_DelayTask_thunk(uint32_t task, uint32_t ticks);
int Kernel_Dequeue(uint32_t queue, void *out);
int Kernel_Dequeue_thunk(uint32_t queue, void *out);
uint32_t Kernel_Elapsed(uint32_t *stamp);
uint32_t Kernel_Elapsed_thunk(uint32_t *stamp);
int Kernel_Enqueue(uint32_t queue, const void *entry);
int Kernel_Enqueue_thunk(uint32_t queue, const void *entry);
void Kernel_FreeTimer(void *timer);
void Kernel_FreeTimer_thunk(void *timer);
uint32_t Kernel_GetCurrentTask(void);
uint32_t Kernel_GetCurrentTask_thunk(void);
uint32_t Kernel_GetPriority(uint32_t task);
uint32_t Kernel_GetPriority_thunk(uint32_t task);
uint32_t Kernel_GetResourceOwner(uint32_t resource);
uint32_t Kernel_GetResourceOwner_thunk(uint32_t resource);
const char *Kernel_GetSemaphoreName(uint32_t semaphore);
int32_t Kernel_GetSemaphoreState(uint32_t semaphore);
uint32_t Kernel_GetStepCount(void);
uint32_t Kernel_GetStepCount_thunk(void);
const char *Kernel_GetTaskName(uint32_t task);
void *Kernel_GetTaskThread(uint32_t task);
void *Kernel_GetTaskThread_thunk(uint32_t task);
const char *Kernel_GetVersion(void);
int Kernel_LockResource(uint32_t resource);
int Kernel_LockResourceTimeout(uint32_t resource, uint32_t ticks);
int Kernel_LockResourceTimeout_thunk(uint32_t resource, uint32_t ticks);
int Kernel_LockResource_thunk(uint32_t resource);
void Kernel_PaintStack(void *stack, uint32_t bytes);
void *Kernel_ReceiveMessageTimeout(uint32_t mailbox, uint32_t sender, uint32_t ticks, uint32_t *out_status);
void *Kernel_ReceiveMessageTimeout_thunk(uint32_t mailbox, uint32_t sender, uint32_t ticks, uint32_t *out_status);
void *Kernel_ReceiveMessageWait(uint32_t mailbox, uint32_t sender);
void *Kernel_ReceiveMessageWait_thunk(uint32_t mailbox, uint32_t sender);
void Kernel_ResumeTask(uint32_t task);
void Kernel_SendMessage(uint32_t mailbox, void *message, uint32_t priority, uint32_t semaphore);
void Kernel_SendMessageWait(uint32_t mailbox, void *message, uint32_t priority, uint32_t semaphore);
void Kernel_SendMessageWait_thunk(uint32_t mailbox, void *message, uint32_t priority, uint32_t semaphore);
void Kernel_SendMessage_thunk(uint32_t mailbox, void *message, uint32_t priority, uint32_t semaphore);
void Kernel_SetCurrentPriority(uint32_t priority);
void Kernel_SetPriority(uint32_t task, uint32_t priority);
void Kernel_SetPriority_thunk(uint32_t task, uint32_t priority);
int Kernel_SetResourceInherit(uint32_t resource, uint32_t inherit);
int Kernel_SetResourceInherit_thunk(uint32_t resource, uint32_t inherit);
void Kernel_SetTaskThread(uint32_t task, void *thread);
void Kernel_SetTaskThread_thunk(uint32_t task, void *thread);
void Kernel_SetTimeSlice(uint32_t task, uint32_t ticks);
int Kernel_SignalSemaphore(uint32_t semaphore);
int Kernel_SignalSemaphore_thunk(uint32_t semaphore);
void Kernel_StartTask(uint32_t task);
void *Kernel_StartTimer(void *timer, uint32_t ticks, uint32_t period, uint32_t semaphore);
void *Kernel_StartTimer_thunk(void *timer, uint32_t ticks, uint32_t period, uint32_t semaphore);
void Kernel_StopTickTimer(void);
int Kernel_StopTimer(void *timer);
int Kernel_StopTimer_thunk(void *timer);
void Kernel_SuspendCurrentTask(void);
void Kernel_SuspendTask(uint32_t task);
void Kernel_SuspendTask_thunk(uint32_t task);
void Kernel_TerminateTask(uint32_t task);
void Kernel_TerminateTask_thunk(uint32_t task);
void Kernel_UnblockTasks(uint32_t first, uint32_t last);
int Kernel_UnlockResource(uint32_t resource);
int Kernel_UnlockResource_thunk(uint32_t resource);
uint32_t Kernel_WaitAnySemaphore(const uint32_t *semaphores);
uint32_t Kernel_WaitAnySemaphore_thunk(const uint32_t *semaphores);
int Kernel_WaitSemaphore(uint32_t semaphore);
int Kernel_WaitSemaphoreTimeout(uint32_t semaphore, uint32_t ticks);
int Kernel_WaitSemaphoreTimeout_thunk(uint32_t semaphore, uint32_t ticks);
int Kernel_WaitSemaphore_thunk(uint32_t semaphore);
int Kernel_YieldTask(void);
void KeyRepeatTask_Run(void);
void KeyRepeat_HandleMessage(const void *message);
void KeyRepeat_Init(void);
void KeyboardView_Draw(void *view, void *draw_argument, const int32_t *clip);
void KeyboardView_DrawKey(void *view, void *context, int key, const int32_t *rect, int selected);
void KeyboardView_DrawKeyRow(void *view, void *context, const int32_t *rect);
void KeyboardView_DrawWell(void *view, void *context, const int32_t *rect);
void KeyedArray_Add(void *array, uint32_t key, uint32_t value);
void *KeyedArray_Construct(void *array);
int KeyedArray_Find(void *array, uint32_t key, uint32_t *out);
void KeyedArray_Get(void *array, uint32_t key, uint32_t *value);
void KeyedArray_Remove(void *array, uint32_t key);
void KeyedArray_Set(void *array, uint32_t key, uint32_t value);
uint32_t LCD_ClockAcquire(void);
void LCD_ClockRestore(uint32_t was_on);
uint32_t LCD_EnterCommandMode(void);
void LCD_InitInterface(void);
int LCD_SendFrameAndWait(void);
void LCD_SetInterfaceConfig(uint32_t interface_config);
int LCD_StartFrame(int wait);
void LCD_WaitFrameIdle(void);
void LCD_WaitWriteReady(void);
void LCD_WriteCommand(uint32_t command);
void LCD_WriteCommandBytes(uint32_t command, uint8_t count, ...);
void LCD_WriteData(uint32_t data);
void LCD_WriteRegister(uint32_t reg, uint32_t value);
int LanguageBanks_Build(void *banks);
void *LanguageBanks_Construct(void *banks);
void *LanguageBanks_Create(void);
void *LanguageBanks_Get(void);
void LanguageBanks_Register(void *banks, void *service);
void *LanguageResourceService_Construct(void *service, void *parent);
int LanguageResourceService_FormatDate(void *service, char *out, uint32_t out_bytes, uint32_t kind, struct DateTime *date);
void LanguageResourceService_FormatDateString(void *service, struct NativeString *out, uint32_t kind, struct DateTime *date);
int LanguageResourceService_FormatPattern(void *service, char *out, uint32_t out_bytes, const char *pattern, const struct DateTime *date);
int LanguageResourceService_FormatPatternRaw(void *service, char *out, uint32_t out_bytes, const char *pattern, const struct DateTime *date);
void *LanguageResourceService_GetDateStrings(void *service);
int LanguageResourceService_GetResource(void *service, uint32_t type, uint32_t id, void **out);
void LanguageResourceService_SelectLanguage(void *service, uint32_t code);
void *Layout_Destruct(void *layout);
int Layout_FindInstance(void *layout, uint32_t group, uint32_t template_id, void **out_instance);
uint8_t Layout_GetKind(void *layout);
void *LcdDevice_Get(void);
void LcdPanelDcs0_Power(uint32_t state, void *image);
void LcdPanelDcs_Power(uint32_t state, void *image);
int LcdPanelDcs_SetMode(uint32_t mode);
void LcdPanelDcs_SetWindow(uint32_t mode, uint32_t x, uint32_t y, uint32_t width, uint32_t height);
void LcdPanelReg_Power(uint32_t state, void *image);
int LcdPanelReg_SetMode(uint32_t mode);
void LcdPanelReg_SetWindow(uint32_t mode, uint32_t x, uint32_t y, uint32_t width, uint32_t height);
const void *LcdPanel_GetDescriptor(void);
void LcdPanel_GetSyncPin(uint8_t *pin, uint8_t *argument);
uint32_t LcdPanel_GetType(void);
int LcdPanel_Init(void);
void LcdPanel_RunSequence(const uint8_t *sequence, uint32_t length, const void *image);
int LcdPanel_SendRect(const void *pixels, uint32_t width, uint32_t height, uint32_t x, uint32_t y);
int LcdPanel_SetMode(uint32_t mode);
int LcdPanel_SetPower(uint32_t state, void *image);
void LcdPanel_Setup(void);
int LcdPanel_WriteDma(const void *pixels, uint32_t width, uint32_t height);
uint32_t Lcd_SetPowered(int on);
int LegacyPath_Find(const void *folder, const uint16_t *name, uint32_t chars, void *out_path);
int LegacyPath_InitUtf8(uint16_t volume, const char *path, void *out);
uint32_t LibraryBrowser_BuildAlbums(void *model);
uint32_t LibraryBrowser_BuildArtists(void *model);
uint32_t LibraryBrowser_BuildITunesU(void *model);
uint32_t LibraryBrowser_BuildPodcasts(void *model);
uint32_t LibraryBrowser_BuildSeasons(void *model);
uint32_t LibraryBrowser_BuildSeries(void *model);
uint32_t LibraryBrowser_BuildSongs(void *model);
void LibraryBrowser_CopyAlbumArtistSubtitle(void *model, int index, struct NativeString *out);
void LibraryBrowser_CopyAlbumJumpLabel(void *model, int index, struct NativeString *out);
void LibraryBrowser_CopyAlbumName(void *model, int index, struct NativeString *out);
void LibraryBrowser_CopyArtistName(void *model, int index, struct NativeString *out);
void LibraryBrowser_CopyComposerName(void *model, int index, struct NativeString *out);
void LibraryBrowser_CopyGenreName(void *model, int index, struct NativeString *out);
void LibraryBrowser_CopyITunesUName(void *model, int index, struct NativeString *out);
void LibraryBrowser_CopyPodcastName(void *model, int index, struct NativeString *out);
void LibraryBrowser_CopySongJumpLabel(void *model, int index, struct NativeString *out);
void LibraryBrowser_CopySongTitle(void *model, int index, struct NativeString *out);
void *LibraryBrowser_Create(uint32_t ownership);
void *LibraryBrowser_Destroy(void *model);
uint32_t LibraryBrowser_GetAlbumArtworkId(void *model, uint32_t index);
void LibraryBrowser_GetAlbumTrackCount(void *model, int index, uint32_t *out);
void LibraryBrowser_GetAlbumValue(void *value, void *model, int index);
void LibraryBrowser_GetArtistAlbumCount(void *model, int index, uint32_t *out);
void LibraryBrowser_GetArtistValue(void *value, void *model, int index);
void LibraryBrowser_GetComposerValue(void *value, void *model, int index);
void LibraryBrowser_GetCurrentList(void *model, void *list_view);
void LibraryBrowser_GetGenreAlbumCount(void *model, int index, uint32_t *out);
void LibraryBrowser_GetGenreArtistCount(void *model, int index, uint32_t *out);
void LibraryBrowser_GetGenreValue(void *value, void *model, int index);
int LibraryBrowser_GetITunesUEpisodeCount(void *model, int index, uint32_t *out);
int LibraryBrowser_GetITunesUHasNewEpisodes(void *model, int index, uint8_t *out);
int LibraryBrowser_GetITunesUHasVideo(void *model, int index, uint8_t *out);
void LibraryBrowser_GetITunesUValue(void *value, void *model, int index);
void LibraryBrowser_GetOnTheGoList(void *list_view, void *model);
int LibraryBrowser_GetOrderFlag(void *model);
void LibraryBrowser_GetOwnerAlbumArtwork(void *artwork_out, void *model, uint32_t index);
uint32_t LibraryBrowser_GetPlaylistCount(void *model);
void LibraryBrowser_GetPlaylistValue(void *value, void *model, uint32_t index);
int LibraryBrowser_GetPodcastEpisodeCount(void *model, int index, uint32_t *out);
int LibraryBrowser_GetPodcastHasNewEpisodes(void *model, int index, uint8_t *out);
int LibraryBrowser_GetPodcastHasVideo(void *model, int index, uint8_t *out);
void LibraryBrowser_GetPodcastValue(void *value, void *model, int index);
int LibraryBrowser_GetReleaseDate(void *model, int index, struct DateTime *out);
int LibraryBrowser_GetSeasonEpisodeCount(void *model, int index, uint32_t *out);
uint32_t LibraryBrowser_GetSeasonNumber(void *model, int index);
uint32_t LibraryBrowser_GetSeriesArtworkId(void *model, int index);
int LibraryBrowser_GetSeriesEpisodeCount(void *model, int index, uint32_t *out);
int LibraryBrowser_GetSeriesSeasonCount(void *model, int index, uint32_t *out);
void LibraryBrowser_GetSeriesValue(void *value, void *model, int index);
uint32_t LibraryBrowser_GetVideoPlaylistCount(void *model);
void LibraryBrowser_GetVideoPlaylistValue(void *value, void *model, int index);
void *LibraryBrowser_Init(void *model, uint8_t item_flags, uint32_t ownership);
void *LibraryBrowser_InitBorrowed(void *model, uint8_t item_flags, void *browser);
void LibraryBrowser_ReadSongItem(void *out, void *model, int index);
int LibraryBrowser_Reset(void *model);
void LibraryBrowser_SelectAlbumValue(void *model, const void *value);
void LibraryBrowser_SelectArtistValue(void *model, const void *value);
void LibraryBrowser_SelectComposerValue(void *model, const void *value);
void LibraryBrowser_SelectGenreValue(void *model, const void *value);
void LibraryBrowser_SelectITunesUValue(void *model, const void *value);
void LibraryBrowser_SelectList(void *model, void *list_view);
void LibraryBrowser_SelectPodcastValue(void *model, const void *value);
int LibraryBrowser_SelectSeason(void *model, int index);
void LibraryBrowser_SelectSeriesValue(void *model, const void *value);
void *LibraryModelRef_Assign(void *destination, void *source);
void *LibraryModelRef_Get(void *reference);
void *LibraryModelRef_Init(void *reference, void *model, int synchronized);
void *LibraryModelRef_InitCopy(void *reference, const void *source);
void LibraryModelRef_Release(void *reference);
int Library_AddList(void *browser, struct MediaList *list);
int Library_BuildFilteredPlaylists(void *browser);
uint64_t Library_GetAudioBytes(void *browser);
uint64_t Library_GetMusicVideoBytes(void *browser);
uint64_t Library_GetPhotoBytes(void *browser);
uint64_t Library_GetVideoBytes(void *browser);
int Library_LoadArtworkDatabase(void *browser);
int Library_LoadPhotoDatabase(void *browser, uint32_t kind, const char *path);
int Library_MountBuiltInVolume(void);
int Library_RemoveList(void *browser, struct MediaList *list);
void Library_SelectPhotoAlbum(void *browser, uint32_t kind, uint32_t index);
void Library_UnloadArtworkDatabase(void *browser);
void Library_UnloadPhotoDatabase(void *browser, uint32_t kind);
uint8_t LineBreak_GetPairAction(uint32_t before, uint32_t after);
void ListArtworkSession_Destroy(void);
void *ListArtworkSession_Get(void);
int ListArtworkSession_SetSource(void *session, uint32_t selector);
void ListView_DrawRow(void *view, void *draw_argument, const int32_t *clip, int row, const int32_t *rect, uint32_t highlighted, uint32_t selected_view);
void ListView_DrawRows(void *view, void *draw_argument, const int32_t *clip);
void ListView_FlashRow(void *view, int row);
int ListView_HandleWheel(void *view, void *event);
void ListView_InvalidateRow(void *view, int row);
void ListView_ScrollByWheel(void *view, int steps, uint32_t speed);
int ListenerList_Add(void *list, void *listener);
int ListenerList_Remove(void *list, void *listener);
void LoadProgress_BeginStage(void *progress, uint32_t stage);
void LoadProgress_FinishStage(void *progress);
void *LoadProgress_Get(void);
void LoadProgress_Report(void *progress, uint32_t stage, int value);
void LoadProgress_Reset(void *progress);
void LoadProgress_SetFileWeight(uint32_t stage, const void *path);
void LoadProgress_Step(void *progress, uint32_t stage);
void LoadProgress_SumWeights(void *progress);
int LocaleDateTime_Format(char *out, uint32_t out_bytes, const char *pattern, const struct DateTime *date, const void *strings);
int LocaleDateTime_FormatFields(char *out, uint32_t out_bytes, const char *pattern, const int32_t *fields, const void *strings);
int LocaleDateTime_FormatRaw(char *out, uint32_t out_bytes, const char *pattern, const struct DateTime *date, const void *strings);
int LocaleDateTime_FormatRecent(char *out, uint32_t out_bytes, struct DateTime *date, const void *strings);
void LocaleDateTime_Load(void *service, const void *resource, void *out);
int LockConfirmation_HandleEvent(void *controller, void *event);
int LockConfirmation_HandleMenu(void *controller);
int LockConfirmation_HandleSelect(void *controller);
void Lock_Acquire(void *lock);
void Lock_Destroy(void *lock);
void Lock_Init(void *lock);
void Lock_Release(void *lock);
void LowBatteryTask_Run(void);
int MMC_InitCard(void);
int MMC_SendCommand(uint32_t command, uint32_t argument, uint32_t *out_response, uint32_t timeout_us);
int MMU_InvalidateTlb(void);
void MMU_MapSections(uint32_t virtual_first, uint32_t virtual_last, uint32_t physical, uint32_t flags);
void MMU_Setup_thunk(void);
int MP3Parser_CheckNextFrame(void *parser, uint32_t header);
int MP3Parser_Close(void *parser);
void *MP3Parser_Construct(void *parser);
void MP3Parser_Delete(void *parser);
void *MP3Parser_Destroy(void *parser);
int MP3Parser_FindFrameInBuffer(void *parser, uint8_t **inout_data, uint32_t *out_bytes, uint32_t scan_bytes, uint32_t *out_skipped);
int MP3Parser_FrameFits(void *parser, const uint8_t *frame, uint32_t bytes, uint32_t consumed, uint32_t read_bytes, uint32_t at_end);
int MP3Parser_GetFrameSize(void *parser, uint32_t header, uint32_t *out_bitrate, uint32_t *out_bytes);
int MP3Parser_GetGaplessEndMs(void *parser, uint32_t *out_ms);
int MP3Parser_GetInfo(void *parser, void *out_info);
int MP3Parser_HeaderMatches(void *parser, uint32_t header);
int MP3Parser_HeadersMatch(void *parser, uint32_t header, uint32_t other);
int MP3Parser_IndexFrames(void *parser, uint8_t *data, uint32_t bytes, uint32_t *out_count, uint32_t at_end);
int MP3Parser_IsSyncWord(void *parser, uint32_t halfword);
int MP3Parser_NextFrameHeader(void *parser, const uint8_t *frame, uint32_t bytes, const uint8_t **out_next, uint32_t *out_header);
int MP3Parser_Open(void *parser, const char *path);
int MP3Parser_ParseFirstHeader(void *parser, uint32_t header);
int MP3Parser_ParseHeader(void *parser);
int MP3Parser_ProbeFrame(void *parser, uint32_t *out_header, uint32_t *out_bytes, uint32_t *out_bitrate);
int MP3Parser_ReadRaw(void *parser, void *buffer, uint32_t bytes, uint32_t *out_read);
int MP3Parser_ReadSamples(void *parser, void *block, uint32_t bytes, uint32_t flag, const uint8_t *stop, uint32_t first);
int MP3Parser_ReadVBRIHeader(void *parser);
int MP3Parser_ReadXingHeader(void *parser);
int MP3Parser_SeekToTime(void *parser, uint32_t position_ms);
int MP3Parser_SetOptions(void *parser, const uint8_t *options);
int MP3Parser_Sync(void *parser, uint32_t keep_header);
int MP3Parser_VBRISeekOffset(void *parser, uint32_t *out_offset, const uint32_t *position_ms);
int MP3Parser_XingSeekOffset(void *parser, uint32_t *out_offset, const uint32_t *position_ms);
int MP4File_ReadLyrics(void *file, void **out_data, uint32_t *out_bytes);
int MP4Parser_GetInfo(void *parser, void *info);
int MP4Parser_LoadChunkOffsetWindow(void *parser, uint32_t first_index);
void MP4Parser_LoadPrimaryTrackEdit(void *parser);
int MP4Parser_LoadSampleSizeWindow(void *parser, uint32_t first_index);
int MP4Parser_LoadSampleToChunkWindow(void *parser, uint32_t first_index);
void MP4Parser_LoadTrackEdit(void *parser, void *track);
int MP4Parser_ReadBigEndianWords(void *parser, uint32_t *buffer, uint32_t offset_low, uint32_t offset_high, uint32_t count);
int MP4Parser_SeekAudioTrack(void *parser, uint32_t position_ms);
int MP4Parser_SeekPrimaryTrack(void *parser, uint32_t *position_ms, uint32_t flags);
int MP4Parser_SeekToTime(void *parser, uint32_t position_ms);
int MP4_ParseAudioSpecificConfig(const uint8_t *config, int bytes, uint8_t *out);
uint32_t MP4_ParseSampleDescription(void *reader, void *file, uint32_t offset_low, uint32_t offset_high, void **out_description, uint8_t *slot, void *audible_context);
void *MPScrollBarView_Construct(void *view, void *model, void *parent, void *event_target, const void *options);
void MPScrollBarView_DrawImages(void *view);
void MPScrollBarView_FadeIn(void *view);
void MPScrollBarView_FadeOut(void *view);
void MPScrollBarView_GetThumbRect(int32_t *rect, void *view);
void MPScrollBarView_LoadImages(void);
void MacJapanese_AppendUtf16(uint32_t code, void *units);
void *MagnifyTransition_Construct(void *memory, void *old_surface, void *new_surface, void *source_width, void *alpha, uint8_t overlay_is_old);
uint32_t MainMediaMenu_ConfigureLibraryBrowser(void *controller, uint32_t include_kinds, uint32_t exclude_kinds, int reset, uint32_t grouping, uint32_t sort, uint32_t option);
int MainMediaMenu_DispatchCommonAction(void *controller, const char *action, uint32_t argument);
void MainMediaMenu_InvalidateLibraryBrowserCache(void *controller);
int MainMenu_Activate(void *controller, int entering);
void MarqueeTextView_RenderLine(void *view, void *context, const int32_t *bounds, const char *text, uint32_t align, int line_gap, int baseline_shift, const uint8_t *color);
void MarqueeTextView_RenderLines(void *view);
void MarqueeTextView_ScrollTick(void *view);
void MarqueeTextView_SetText(void *view, const char *text);
int MarqueeTextView_UpdateText(void *view, const char *text);
int Md5_Final(uint8_t *digest, void *context);
int Md5_Init(void *context);
int Md5_Update(void *context, const void *data, uint32_t bytes);
void MeCCADecoder_Close(void *decoder);
int MeCCADecoder_CommitEmptyBlock(void *decoder, uint32_t flags);
int MeCCADecoder_Configure(void *decoder, const uint8_t *format);
void *MeCCADecoder_Construct(void *decoder);
int MeCCADecoder_DecodeFrame(void *decoder);
void MeCCADecoder_DeferWake(void *decoder);
void *MeCCADecoder_Get(void);
void MeCCADecoder_Halt(void *decoder);
int MeCCADecoder_HasGaplessInfo(const uint8_t *gapless);
void MeCCADecoder_Pause(void *decoder);
void MeCCADecoder_Resume(void *decoder);
void MeCCADecoder_ScheduleNext(void *decoder);
int MeCCADecoder_Unhalt(void *decoder);
int MeCCADecoder_WaitForWork(void *decoder);
void MeCCAPlayer_Pause(void);
void MeCCAPlayer_PlayIndex(uint32_t index, uint32_t rebuild_queue, uint32_t start_output);
void MeCCAPlayer_Resume(void);
void MeCCAPlayer_Seek(uint32_t position_ms);
void MeCCAPlayer_Start(void);
void MeCCAPlayer_Stop(int drop_streams);
void MeCCA_AdvanceOutputSlot(void);
const void *MeCCA_GetAACImage(void);
const void *MeCCA_GetALACImage(void);
const void *MeCCA_GetCodec5Image(void);
const void *MeCCA_GetDefaultImage(void);
const void *MeCCA_GetHEAACImage(void);
const void *MeCCA_GetMP3Image(void);
void *MeCCA_GetState(void);
void MeCCA_HandlePlayedOut(void *state, uint32_t track);
void MeCCA_HandlePlayedOut_thunk(void *state, uint32_t track);
void MeCCA_SetEndCallback(void *state, void (*callback)(uint32_t value, uint32_t code, uint32_t argument), uint32_t argument);
void MeCCA_SetEndCallback_thunk(void *state, void (*callback)(uint32_t value, uint32_t code, uint32_t argument), uint32_t argument);
void MeCCA_SetEngineActive(int active);
void MeCCA_SetPlayedOutCallback(void *state, void (*callback)(uint32_t argument), uint32_t argument);
void MeCCA_SetPlayedOutCallback_thunk(void *state, void (*callback)(uint32_t argument), uint32_t argument);
void *MeCCA_StartTasks(void **slot);
int MeCCA_SubmitFrame(void **frame, uint32_t bytes);
uint16_t MeCCA_TakeOutputSlot(int16_t **pcm, uint32_t *bytes);
int MeCCA_WaitFrameDone(void);
void *MediaArtworkAlbumSourceRef_Assign(void *destination, void *source);
void *MediaArtworkAlbumSourceRef_Get(void *reference);
void *MediaArtworkAlbumSourceRef_Init(void *reference, void *source, int synchronized);
void MediaArtworkAlbumSourceRef_Release(void *reference);
void MediaArtworkAlbumSource_AddAlbum(void *source, uint32_t slot, uint32_t album_id);
void *MediaArtworkAlbumSource_GetSlot(void *source, uint32_t slot);
void MediaArtworkProvider_ApplyShowcaseBudgets(void *provider, uint32_t slot);
void MediaArtworkProvider_CancelPaging(void *provider);
void *MediaArtworkProvider_Construct(void *provider);
void *MediaArtworkProvider_Get(void);
void *MediaArtworkProvider_GetShowcase(void *provider, uint32_t slot);
uint32_t MediaArtworkProvider_GetSlotArtwork(void *provider, uint32_t slot);
void MediaArtworkProvider_LoadShowcases(void *provider);
void MediaArtworkProvider_PageSlot(void *provider, uint32_t slot, int advance, uint32_t period_ms);
void MediaArtworkProvider_SelectSlot(void *provider, uint32_t slot);
void MediaArtworkProvider_SetAlbumSource(void *provider, void *source_ref);
void MediaArtworkProvider_ShrinkShowcases(void *provider, uint32_t slot);
void MediaArtworkProvider_Stop(void *provider);
void MediaArtworkProvider_StopShowcases(void *provider);
void MediaArtworkProvider_UnloadShowcases(void *provider);
void *MediaArtworkShowcaseWindow_Construct(void *window);
void MediaArtworkShowcaseWindow_Next(void *window);
int MediaArtworkShowcase_HasAlbums(const void *showcase);
void MediaArtworkShowcase_ResizeAlbums(void *albums, uint32_t count, const void *fill);
void MediaBrowser_AcceptAllListEntries(void *browser, struct MediaList *list, uint32_t order_mode, uint32_t reverse);
int MediaBrowser_AccumulateAlbumGroup(void *browser, void *callback, uint32_t field_low, uint32_t field_high, uint32_t index, struct MediaEntry *entry, void *record, int first);
int MediaBrowser_AccumulateArtistGroup(void *browser, void *callback, uint32_t field_low, uint32_t field_high, uint32_t index, struct MediaEntry *entry, void *record, int first);
int MediaBrowser_AddToOnTheGo(void *browser, int row);
uint32_t MediaBrowser_BuildAlbums(void *browser);
uint32_t MediaBrowser_BuildArtists(void *browser);
int MediaBrowser_BuildAudiobooks(void *browser);
uint32_t MediaBrowser_BuildCompilationAlbums(void *browser);
uint32_t MediaBrowser_BuildComposers(void *browser);
uint32_t MediaBrowser_BuildGenres(void *browser);
int MediaBrowser_BuildGroupedValues(void *browser, uint32_t unused, uint32_t field_low, uint32_t field_high, void *callback);
int MediaBrowser_BuildITunesURows(void *browser, uint32_t force);
uint32_t MediaBrowser_BuildMergedAlbums(void *browser);
int MediaBrowser_BuildPodcastRows(void *browser, uint32_t force);
int MediaBrowser_BuildSongs(void *browser);
void MediaBrowser_ClearAlbums(void *browser);
void MediaBrowser_ClearArtists(void *browser);
void MediaBrowser_ClearComposers(void *browser);
void MediaBrowser_ClearGenres(void *browser);
void MediaBrowser_ClearITunesU(void *browser);
void MediaBrowser_ClearPodcasts(void *browser);
void MediaBrowser_ClearSeasons(void *browser);
void MediaBrowser_ClearSeries(void *browser);
void MediaBrowser_ClearSongs(void *browser);
void MediaBrowser_CopyMatchingEntries(void *browser, struct MediaList *source, uint32_t order_mode, uint32_t reverse, struct MediaList *destination, int apply_skip_flags, uint32_t selected_index, struct MediaEntry **selected_out);
void MediaBrowser_CopyMatchingEntry(void *browser, struct MediaList *source, uint32_t order_mode, uint32_t reverse, uint32_t filtered_index, struct MediaList *destination);
uint32_t MediaBrowser_CountAudiobooks(void *browser);
uint32_t MediaBrowser_CountITunesURows(void *browser, uint32_t force);
uint32_t MediaBrowser_CountPodcastRows(void *browser, uint32_t force);
uint32_t MediaBrowser_CountSeasons(void *browser);
uint32_t MediaBrowser_CountSeries(void *browser);
uint32_t MediaBrowser_CountSongs(void *browser);
int MediaBrowser_CreateChild(void *owner, void **out);
int MediaBrowser_CreateRoot(void *system, void **out_browser);
int MediaBrowser_EvaluateEntryFilters(void *browser, struct MediaEntry *entry, struct MediaList *list_override);
void *MediaBrowser_FindArtworkByDbid(void *browser, uint32_t unused, uint32_t dbid_low, uint32_t dbid_high);
void *MediaBrowser_FindArtworkForTrackDbid(void *browser, uint32_t unused, uint64_t dbid);
int MediaBrowser_FindSongRowByDbid(void *browser, uint32_t unused, uint64_t dbid);
struct MediaList *MediaBrowser_GetCurrentList(void *browser);
uint32_t MediaBrowser_GetEntryMatchState(struct MediaEntry *entry, void *browser);
uint8_t MediaBrowser_GetOrderFlag(void *browser);
uint32_t MediaBrowser_GetOrderMode(void *browser);
void *MediaBrowser_GetOwner(void *browser);
uint32_t MediaBrowser_GetRecordArtworkId(void *owner, void *record);
uint32_t MediaBrowser_HasListMatchCache(struct MediaList *list, void *browser);
int MediaBrowser_Initialize(void *browser, uint8_t kind);
int MediaBrowser_InvalidateEntryMatches(void *browser);
int MediaBrowser_IsEntryAccepted(struct MediaEntry *entry, void *browser);
int MediaBrowser_IsEntryRejected(struct MediaEntry *entry, void *browser);
int MediaBrowser_IsSongNowPlaying(void *browser, int index, uint8_t *now_playing);
int MediaBrowser_ReadAlbumJumpLabel(void *browser, int index, uint16_t *counted_out);
int MediaBrowser_ReadAlbumName(void *browser, int index, uint16_t *counted_out);
int MediaBrowser_ReadArtistJumpLabel(void *browser, int index, uint16_t *counted_out);
int MediaBrowser_ReadArtistName(void *browser, int index, uint16_t *counted_out);
int MediaBrowser_ReadComposerName(void *browser, int index, uint16_t *counted_out);
int MediaBrowser_ReadGenreName(void *browser, int index, uint16_t *counted_out);
int MediaBrowser_ReadITunesUEpisodeCount(void *browser, int index, uint32_t *out);
int MediaBrowser_ReadITunesUHasNewEpisodes(void *browser, int index, uint8_t *out);
int MediaBrowser_ReadITunesUHasVideo(void *browser, int index, uint8_t *out);
int MediaBrowser_ReadITunesUName(void *browser, int index, uint16_t *counted_out);
int MediaBrowser_ReadPodcastEpisodeCount(void *browser, int index, uint32_t *out);
int MediaBrowser_ReadPodcastHasNewEpisodes(void *browser, int index, uint8_t *out);
int MediaBrowser_ReadPodcastHasVideo(void *browser, int index, uint8_t *out);
int MediaBrowser_ReadPodcastName(void *browser, int index, uint16_t *counted_out);
int MediaBrowser_ReadReleaseDate(void *browser, int index, struct DateTime *out);
int MediaBrowser_ReadSeasonEpisodeCount(void *browser, int index, uint32_t *out);
int MediaBrowser_ReadSeasonNumber(void *browser, int index, uint32_t *out);
int MediaBrowser_ReadSeriesArtworkId(void *browser, int index, uint32_t *out);
int MediaBrowser_ReadSeriesEpisodeCount(void *browser, int index, uint32_t *out);
int MediaBrowser_ReadSeriesName(void *browser, int index, uint16_t *counted_out);
int MediaBrowser_ReadSeriesSeasonCount(void *browser, int index, uint32_t *out);
int MediaBrowser_ReadSongJumpLabel(void *browser, int index, uint16_t *counted_out);
int MediaBrowser_ReadSongPlayed(void *browser, int index, uint8_t *played);
int MediaBrowser_ReadSongReleaseDate(void *browser, int index, void *date);
int MediaBrowser_ReadSongTitle(void *browser, int index, uint16_t *counted_out);
int MediaBrowser_SelectAlbumIndex(void *browser, int index);
int MediaBrowser_SelectArtistIndex(void *browser, int index);
int MediaBrowser_SelectCompilations(void *browser);
int MediaBrowser_SelectComposerIndex(void *browser, int index);
int MediaBrowser_SelectGenreIndex(void *browser, int index);
int MediaBrowser_SelectITunesU(void *browser);
int MediaBrowser_SelectITunesUIndex(void *browser, int index);
int MediaBrowser_SelectListIndex(void *browser, uint32_t index);
int MediaBrowser_SelectPodcastIndex(void *browser, int index);
int MediaBrowser_SelectPodcasts(void *browser);
int MediaBrowser_SelectSeasonIndex(void *browser, int index);
int MediaBrowser_SelectSeriesIndex(void *browser, int index);
void MediaBrowser_SetEntryMatchState(uint32_t state, struct MediaEntry *entry, void *browser);
void MediaBrowser_SetITunesUActive(void *browser, uint8_t active);
int MediaBrowser_SetKindMasks(void *browser, uint32_t include_kinds, uint32_t exclude_kinds);
void MediaBrowser_SetOrderFlag(void *browser, uint8_t flag);
void MediaBrowser_SetOrderSelector(void *browser, uint32_t selector);
void MediaBrowser_SetPodcastsActive(void *browser, uint8_t active);
void MediaChunkRequest16_Construct(void *request);
void MediaChunkRequest_Construct(void *request);
int MediaDRM_CopyTrackCryptoSlot(void *manager, const void *info, uint32_t slot, uint32_t track);
void MediaDRM_DecryptSlotBuffer(void *manager, const void *input, void *output, uint32_t bytes, uint32_t slot);
int MediaDRM_HasSlotMode(void *manager, uint32_t slot);
int MediaDatabase_RewriteArtistPrefix(void *database, const uint16_t *text, uint32_t units, uint16_t *counted_out);
void *MediaEngine_AllocChannelDescriptor(int16_t engine, uint32_t channel);
int MediaEngine_AppendDescriptor(void *descriptor, uint32_t *node);
uint32_t MediaEngine_ChannelBase(uint32_t base, uint32_t channel);
void MediaEngine_ClearFrameDone(void);
int MediaEngine_DrainFifo(int16_t engine, uint32_t *out, uint32_t count, uint32_t *out_read);
void MediaEngine_EnableFrameInterrupt(void);
uint32_t MediaEngine_GetChannelState(int16_t engine, uint32_t channel);
uint32_t MediaEngine_GetHold(int16_t engine);
int MediaEngine_GetWindow(int16_t engine, uint32_t window, uint32_t *out);
uint32_t MediaEngine_ReadId(int16_t engine);
int MediaEngine_ReadRegisterFile(int16_t engine, uint32_t *out);
int MediaEngine_ReadStatus(int16_t engine, uint32_t index, uint32_t *out);
void MediaEngine_Reset(int16_t engine, uint32_t mode);
int MediaEngine_SetHold(int16_t engine, int hold);
void MediaEngine_SetPowerControl(int16_t engine, uint32_t request);
int MediaEngine_StartChannel(void *descriptor);
void MediaEngine_Write40C(int16_t engine, uint32_t value);
void MediaEngine_Write984(int16_t engine, uint32_t value);
void MediaEngine_Write988(int16_t engine, uint32_t value);
void MediaEngine_Write98C(int16_t engine);
void MediaEngine_WriteMemoryMap(int16_t engine, const uint8_t *table);
int MediaEngine_WriteRegisterFile(int16_t engine, const uint32_t *words);
void MediaEngine_WriteStatusClear(int16_t engine, uint32_t value);
void *MediaEntry_DetachFromRecord(struct MediaEntry *entry, uint32_t release, uint32_t post);
struct MediaEntry *MediaEntry_FindGroupById(struct MediaEntry *entry, uint32_t group_id);
void *MediaEntry_GetRecord(struct MediaEntry *entry);
int MediaEntry_IsAncestorOf(struct MediaEntry *group, struct MediaEntry *entry);
int MediaEntry_IsExcludedByListFlag(struct MediaEntry *entry);
int MediaEntry_IsExcludedByRecordFlag(struct MediaEntry *entry);
int MediaEntry_Remove(struct MediaEntry *entry);
void MediaEntry_RemoveChildren(struct MediaEntry *entry);
int MediaEntry_SetName(struct MediaEntry *entry, const uint16_t *name);
void MediaEntry_Unlink(struct MediaEntry *entry, uint32_t invalidate_all);
int MediaEntry_WalkSubtree(struct MediaEntry *entry, void *callback, void *argument);
int MediaFile_Close(void *file);
void *MediaFile_Construct(void *file, const char *path, uint32_t buffer_bytes, uint32_t flag);
void MediaFile_Delete(void *file);
void *MediaFile_Destroy(void *file);
int MediaFile_Flush(void *file);
uint32_t MediaFile_GetPosition(void *file);
uint32_t MediaFile_GetSize(void *file);
int MediaFile_Open(void *file);
uint32_t MediaFile_Read(void *file, void *buffer, uint32_t bytes, uint32_t mode);
int MediaFile_Seek(void *file, uint32_t unused, int64_t offset, uint32_t whence);
void MediaItem_Assign(struct MediaItem *destination, const struct MediaItem *source);
void MediaItem_Destroy(struct MediaItem *item);
void MediaItem_GetAlbum(struct MediaItem *item, struct NativeString *out);
void MediaItem_GetArtist(struct MediaItem *item, struct NativeString *out);
uint32_t MediaItem_GetArtworkId(struct MediaItem *item);
uint16_t MediaItem_GetBitrateKbps(struct MediaItem *item);
uint32_t MediaItem_GetBookmarkMs(struct MediaItem *item);
void MediaItem_GetCategory(struct MediaItem *item, struct NativeString *out);
uint32_t MediaItem_GetChapterCount(struct MediaItem *item);
int MediaItem_GetChapterIndexAt(struct MediaItem *item, uint32_t position_ms);
uint32_t MediaItem_GetChapterStartMs(struct MediaItem *item, uint32_t index);
int MediaItem_GetChapterTitleAt(struct MediaItem *item, int position_ms, struct NativeString *out);
void MediaItem_GetComment(struct MediaItem *item, struct NativeString *out);
void MediaItem_GetComposer(struct MediaItem *item, struct NativeString *out);
void MediaItem_GetDateAdded(struct DateTime *out, struct MediaItem *item);
void MediaItem_GetDateModified(struct DateTime *out, struct MediaItem *item);
uint64_t MediaItem_GetDbid(struct MediaItem *item);
void MediaItem_GetDescription(struct MediaItem *item, struct NativeString *out);
uint16_t MediaItem_GetDiscNumber(struct MediaItem *item);
uint32_t MediaItem_GetDurationMs(struct MediaItem *item);
uint16_t MediaItem_GetEQSettingsId(struct MediaItem *item);
uint32_t MediaItem_GetFileSizeBytes(struct MediaItem *item);
void MediaItem_GetFileType(struct MediaItem *item, struct NativeString *out);
uint64_t MediaItem_GetGaplessData(struct MediaItem *item);
uint64_t MediaItem_GetGeniusId(struct MediaItem *item);
void MediaItem_GetGenre(struct MediaItem *item, struct NativeString *out);
void MediaItem_GetGrouping(struct MediaItem *item, struct NativeString *out);
void MediaItem_GetLastPlayed(struct DateTime *out, struct MediaItem *item);
void MediaItem_GetLastSkipped(struct DateTime *out, struct MediaItem *item);
void MediaItem_GetPath(struct NativeString *out, struct MediaItem *item);
uint32_t MediaItem_GetPlayCount(struct MediaItem *item);
uint32_t MediaItem_GetPostgap(struct MediaItem *item);
uint32_t MediaItem_GetPregap(struct MediaItem *item);
int32_t MediaItem_GetRating(struct MediaItem *item);
int MediaItem_GetReleaseDate(struct MediaItem *item, struct DateTime *out);
uint64_t MediaItem_GetSampleCount(struct MediaItem *item);
void MediaItem_GetShowName(struct MediaItem *item, struct NativeString *out);
uint32_t MediaItem_GetSkipCount(struct MediaItem *item);
uint32_t MediaItem_GetStartMs(struct MediaItem *item);
uint32_t MediaItem_GetStopMs(struct MediaItem *item);
void MediaItem_GetTitle(struct MediaItem *item, struct NativeString *out);
uint16_t MediaItem_GetTrackNumber(struct MediaItem *item);
uint16_t MediaItem_GetYear(struct MediaItem *item);
uint32_t MediaItem_HasArtwork(struct MediaItem *item);
uint32_t MediaItem_HasChapterArtwork(struct MediaItem *item);
uint32_t MediaItem_HasKind200000(struct MediaItem *item);
uint32_t MediaItem_HasKind8(struct MediaItem *item);
uint32_t MediaItem_HasKind8062(struct MediaItem *item);
uint32_t MediaItem_HasLyrics(struct MediaItem *item);
uint32_t MediaItem_HasRecordFlag8F01(struct MediaItem *item);
struct MediaItem *MediaItem_InitFromRecord(struct MediaItem *item, void *record, uint8_t flags);
uint32_t MediaItem_IsCompilation(struct MediaItem *item);
uint32_t MediaItem_IsPlayed(struct MediaItem *item);
int MediaItem_IsValid(struct MediaItem *item);
void MediaItem_RecordPlay(struct MediaItem *item);
int MediaItem_RecordPlayIfNearEnd(struct MediaItem *item, uint32_t position_ms);
void MediaItem_RecordSkip(struct MediaItem *item);
void MediaItem_RecordSkipIfEarly(struct MediaItem *item, uint32_t position_ms);
uint32_t MediaItem_RemembersPosition(struct MediaItem *item);
void MediaItem_SetBookmarkMs(struct MediaItem *item, uint32_t bookmark_ms);
void MediaItem_SetRating(struct MediaItem *item, int32_t rating);
void *MediaJumpIndex_Allocate(uint32_t capacity);
uint32_t MediaKind_FromGameMediaKind(uint32_t game_kinds);
void MediaListController_AddBrowserToOnTheGo(void *controller, int row, int save);
int MediaListController_AddSelectionToOnTheGo(void *controller);
int MediaListController_DispatchAction(void *controller, const char *action, uint32_t argument);
int MediaListController_GetVisibleRow(void *controller, int index);
int MediaListController_HandleEvent(void *controller, void *event);
int MediaListController_HandleHilite(void *controller);
int MediaListController_HandlePlayPause(void *controller);
int MediaListController_HandleSelect(void *controller);
void MediaListController_HandleShowContextualMenu(void *controller);
void *MediaListController_InitList(void *controller, void *model_reference, uint32_t category, uint32_t list_option, uint32_t reset_selection, uint32_t argument);
void MediaListController_InvalidateOnTheGoCounts(void *controller);
int MediaListController_LayoutShown(void *controller, int restoring);
int MediaListController_MapVisibleRow(void *controller, int row);
void MediaListController_PlayRow(void *controller, int row, int mode, uint32_t shuffle);
int MediaListController_RemoveFlashedRow(void *controller, void *event);
int MediaListController_SelectRow(void *controller, int index, int reset_selection);
int MediaListController_ShowContextMenuDefault(void *controller, int row);
void MediaListSelection_BuildPlaylistOrder(void *selection);
void MediaListSelection_Delete(void *selection);
void *MediaListSelection_Destroy(void *selection);
int MediaListSelection_GetCurrentRow(void *selection);
int MediaListSelection_GetIndexedProperty(void *selection, uint32_t type, uint32_t property, int row, uintptr_t *out);
void *MediaListSelection_GetInstance(void);
void MediaListSelection_GetPlaylist(void *out, void *selection, int index);
int MediaListSelection_GetProperty(void *selection, uint32_t type, uint32_t property, uintptr_t *out);
struct NativeString *MediaListSelection_GetTitle(void *selection);
int MediaListSelection_MapVisibleRow(void *selection, int row);
void MediaListSelection_NotifyPlaylists(void);
uint32_t MediaListSelection_SelectArtworkSource(void *selection, uint32_t category);
void MediaListSelection_SetCurrentRow(void *selection, int row);
void MediaListSelection_SetList(void *selection, void *model_reference, uint32_t category, uint32_t list_option, uint8_t extra);
void MediaListSelection_SetRowArtworkEnabled(void *selection, uint8_t enabled);
void *MediaListSelection_SetTitle(void *selection, const struct NativeString *title);
void MediaListSelection_SetTitleResource(void *selection, uint32_t service, uint32_t string_id);
void MediaListSelection_StartArtwork(void *selection);
void MediaListSelection_StopArtwork(void *selection);
int MediaListView_AddItem(void *list_view, struct MediaItem *item);
void MediaListView_GetChild(void *out, void *list_view, uint32_t index);
uint32_t MediaListView_GetChildCount(void *list_view);
uint16_t MediaListView_GetCount(void *list_view);
uint32_t MediaListView_GetMusicCount(void *list_view);
void MediaListView_GetName(struct NativeString *out, void *list_view);
uint32_t MediaListView_GetVideoCount(void *list_view);
void *MediaListView_Init(void *list_view, struct MediaList *list, uint8_t flags);
void *MediaListView_InitFromValue(void *list_view, const void *value, uint8_t flags);
void MediaListView_InvalidateKindCounts(void *list_view);
int MediaListView_IsEntryPlayable(void *list_view, struct MediaEntry *entry, void *browser);
int MediaListView_IsGenius(void *list_view);
int MediaListView_IsOnTheGo(void *list_view);
int MediaListView_IsSmart(void *list_view);
int MediaListView_IsValid(void *list_view);
int MediaListView_Refresh(void *list_view);
int MediaListView_RemoveEntryAtIndex(void *list_view, uint32_t index, int order_mode, uint32_t reverse);
struct MediaEntry *MediaList_AddGroupEntry(struct MediaList *list, const uint16_t *name, void *cursor);
struct MediaEntry *MediaList_AddRecordEntry(struct MediaList *list, void *record, void *cursor);
struct MediaEntry *MediaList_AddRecordFromPath(struct MediaList *list, void *path, void *cursor, uint32_t flags);
struct MediaEntry *MediaList_AllocateEntry(struct MediaList *list);
int MediaList_AppendSelection(void *destination_view, void *browser, int row, void *source_list, uint32_t order_mode, uint32_t reverse);
int MediaList_BuildEntryOrderIndex(struct MediaList *list, uint32_t order);
int MediaList_BuildOrderIndex(struct MediaList *list, uint32_t order);
int MediaList_BuildShuffleOrder(struct MediaList *list, struct MediaEntry *first, int force);
void MediaList_ClearGroupIds(struct MediaList *list);
int MediaList_CompareEntriesBySortFields(void *left, void *right, void *context);
void *MediaList_CopyEntryAtPosition(void *source, void *destination, void *cursor, uint32_t flags);
void *MediaList_CopyEntryTree(struct MediaEntry *entry, struct MediaList *destination, void *cursor, uint32_t argument);
void *MediaList_CopyOrderIndex(struct MediaList *list, uint32_t order_mode);
int MediaList_Create(void *track_data, uint32_t kind, uint32_t flags, uint32_t argument, struct MediaList **out_list);
void MediaList_Destroy(struct MediaList *list, uint32_t flags);
int MediaList_DestroyEntryCallback(struct MediaEntry *entry, const uint8_t *argument);
struct MediaEntry *MediaList_FindRecordEntryInSubtree(struct MediaEntry *subtree, void *record);
void MediaList_FreePositionMap(void *map);
struct MediaEntry *MediaList_GetEntryByEntryOrderIndex(struct MediaList *list, uint32_t order_mode, uint32_t reverse, uint32_t index);
struct MediaEntry *MediaList_GetEntryByOrderIndex(struct MediaList *list, int order_mode, uint32_t reverse, uint32_t index);
int MediaList_GetEntryOrderIndex(void *entry, uint32_t order_mode, uint32_t reverse);
uint32_t MediaList_GetMusicTrackCount(struct MediaList *list, uint32_t force);
const uint64_t *MediaList_GetOrderSortFields(struct MediaList *list, uint32_t order_mode);
uint32_t MediaList_GetVideoTrackCount(struct MediaList *list, uint32_t force);
int MediaList_InitializeStorage(struct MediaList *list);
void MediaList_InvalidateAllOrderCaches(struct MediaList *list);
void MediaList_InvalidateOrderCache(struct MediaList *list, uint32_t order_mode);
void MediaList_InvalidateOrderCacheIfMode(struct MediaList *list, uint32_t order_mode);
int MediaList_IsValid(const struct MediaList *list);
void MediaList_LinkEntryAfterCursor(struct MediaEntry *entry, void *cursor, uint32_t invalidate_all);
void MediaList_NotifyChanged(struct MediaList *list);
void MediaList_PostAdded(struct MediaList *list);
void MediaList_ReadName(struct MediaList *list, uint16_t *counted_out);
int MediaList_RebuildMediaKinds(struct MediaList *list);
void MediaList_RenumberShuffleRanks(struct MediaList *list);
void MediaList_ResolveOrderMode(struct MediaList *list, uint32_t *order, uint8_t *reverse);
void MediaList_SetRepeatMode(struct MediaList *list, uint32_t mode);
void MediaList_SetShuffle(struct MediaList *list, uint32_t shuffle, uint32_t flag);
void MediaList_SetSmartSettings(struct MediaList *list, const void *settings);
void MediaList_SortOrderIndex(struct MediaList *list, void *index, uint32_t order_mode);
uint32_t MediaObject_AllocateId(void);
void *MediaOrder_Allocate(uint32_t capacity);
int MediaOrder_AppendEntryCallback(struct MediaEntry *entry, void *order);
void *MediaOrder_Copy(const void *order);
void MediaOrder_Free(void *order);
int MediaParserFactory_Create(void *factory, const char *path, void **out_parser);
uint32_t MediaParser_LoadFairPlaySampleEntry(void *file, uint32_t unused, uint32_t offset_low, int32_t offset_high, uint32_t entry_bytes, uint32_t format, uint8_t *slot);
int MediaParser_TypeFromPath(const char *path, uint8_t *out_type);
void *MediaPlaybackSource_Construct(void *source);
int MediaPlaybackSource_GetItem(void *source, uint32_t index, struct MediaItem **out_item);
int MediaPlaybackSource_GetNextIndex(void *source, uint32_t index, int *out_index);
const char *MediaPlaybackSource_GetPath(void *source, struct MediaItem *item);
uint32_t MediaPlaybackSource_GetStartMs(void *source, struct MediaItem *item);
uint32_t MediaPlaybackSource_GetStopMs(void *source, struct MediaItem *item);
void MediaPlaybackSource_SetPendingStart(void *source, uint32_t index, uint32_t start_ms);
void MediaPlaybackSource_SetPendingStop(void *source, uint32_t index, uint32_t stop_ms);
int MediaPlayer_AdvanceTrack(void *player, uint32_t mode);
int MediaPlayer_AppendPlaybackSelection(void *player, int row, void *source_list, uint32_t order_mode, uint32_t reverse, void *browser);
int MediaPlayer_ApplyAudiobookSpeed(void *player, int8_t speed);
void MediaPlayer_ApplyEQSettingsId(void *player, uint8_t settings_id);
int MediaPlayer_ClearPreparedTrack(void *player);
struct MediaItem *MediaPlayer_CopyCurrentItem(void *player);
int MediaPlayer_CreatePlaybackList(void *player, void *browse_context, void **out_list);
struct MediaEntry *MediaPlayer_FindNextPlayableEntry(void *player, uint32_t entry_id, uint32_t mode, uint8_t *out_order_changed);
struct MediaEntry *MediaPlayer_FindPreviousPlayableEntry(void *player, uint32_t entry_id, uint32_t mode, uint8_t *out_order_changed);
int MediaPlayer_FinishCurrentTrack(void *player);
void MediaPlayer_FollowPlayedOutTrack(void *player);
uint8_t MediaPlayer_GetAudiobookSpeedPreference(void *player);
void MediaPlayer_GetCurrentArtwork(void *player, void *out_image, uint8_t *out_available, int format);
int MediaPlayer_GetCurrentItem(void *player, struct MediaItem *item);
uint32_t MediaPlayer_GetEQMenuIndex(void *player);
uint8_t MediaPlayer_GetEQSettingsId(void *player);
void *MediaPlayer_GetInstance(void);
int MediaPlayer_GetItemAtIndex(void *player, uint32_t index, struct MediaItem *item);
void *MediaPlayer_GetItemInterface(void);
int MediaPlayer_GetNextPlayableIndex(void *player, uint32_t index);
uint32_t MediaPlayer_GetPlaybackOrder(void *player);
uint32_t MediaPlayer_GetPosition(void *player);
uint32_t MediaPlayer_GetReadAheadBytes(void *player);
uint32_t MediaPlayer_GetRemainingPosition(void *player);
uint32_t MediaPlayer_GetRepeatMode(void *player);
uint32_t MediaPlayer_GetRepeatPreference(void *player);
uint32_t MediaPlayer_GetShufflePreference(void *player);
int MediaPlayer_HandlePlaybackEvent(void *player, void *event);
void MediaPlayer_HandlePlayedOut(uint32_t argument);
void MediaPlayer_HandlePositionTimer(void *player);
void MediaPlayer_HandleStreamEnd(uint32_t value, uint32_t code);
void MediaPlayer_InitializePlaybackList(void *player, uint32_t shuffle, uint32_t repeat);
int MediaPlayer_IsPaused(void *player);
int MediaPlayer_IsPlaying(void *player);
int MediaPlayer_IsPlayingOnTheGo(void *player);
int MediaPlayer_IsRepeatAll(void *player);
int MediaPlayer_IsRepeatOne(void *player);
int MediaPlayer_IsShuffleEnabled(void *player);
int MediaPlayer_IsStopped(void *player);
void MediaPlayer_Pause(void *player);
int MediaPlayer_PlayIndex(void *player, int index, uint8_t flag, uint32_t start_ms, uint32_t param_5);
int MediaPlayer_PostEvent(void *player, uint32_t event);
void MediaPlayer_PostPlaybackEvent(uint32_t event);
void MediaPlayer_PrepareNextTrack(void *player);
int MediaPlayer_RebuildArtwork(void *player);
void MediaPlayer_ReleaseLists(void *player);
void MediaPlayer_RemoveEntryAtIndex(void *player, uint32_t index);
void MediaPlayer_ResetPlaybackList(void *player);
int MediaPlayer_RestoreLists(void *player);
void MediaPlayer_Resume(void *player);
int MediaPlayer_Seek(void *player, uint32_t position_ms);
int MediaPlayer_SetArtworkFormats(void *player, int format, int second_format);
void MediaPlayer_SetAudiobookSpeedPreference(void *player, int speed);
void MediaPlayer_SetCurrentIndex(void *player, int index, int restart);
void MediaPlayer_SetEventRecipient(void *player, void *recipient);
void MediaPlayer_SetPlaybackOrder(void *player, uint32_t order);
void MediaPlayer_SetPlayedOutCallback(void *callback, uint32_t argument);
void MediaPlayer_SetRepeatMode(void *player, uint32_t mode);
void MediaPlayer_SetRepeatPreference(void *player, uint32_t mode);
void MediaPlayer_SetShufflePreference(void *player, uint32_t mode);
void MediaPlayer_SetSpeed(void *player, uint32_t speed);
void MediaPlayer_SetStreamEndCallback(void *callback, uint32_t argument);
int MediaPlayer_SkipBackward(void *player, uint32_t mode);
int MediaPlayer_SkipForward(void *player, uint32_t mode);
int MediaPlayer_SkipToNextChapter(void *player);
int MediaPlayer_SkipToPreviousChapter(void *player);
void MediaPlayer_Stop(void *player);
void MediaPlayer_TogglePlayback(void *player);
int MediaPlayer_UpdateChapter(void *player);
int MediaRecordPath_Set(const void *legacy_path, char *out_path, int in_music);
void *MediaStreamRef_Construct(void *ref, void *engine, uint32_t id);
void *MediaStreamRef_Destroy(void *ref);
void *MediaStreamRef_GetStream(void *ref);
int MediaStreamTable_Close(void *table, uint32_t id);
int MediaStreamTable_OpenStream(void *table, const char *path, uint32_t *out_id, const void *params);
int MediaStreamTable_Register(void *table, void *stream, uint32_t *out_id);
int MediaStreamTable_Release(void *table, uint32_t id);
int MediaStream_AllocateTrackBlocks(void *stream);
int MediaStream_CopyChunkDescriptor(void *stream, uint32_t block, void *request);
int MediaStream_CountFileBlocks(void *stream, uint32_t *out_blocks);
void *MediaStream_Create(const char *path, void *block_pool, void *lock_context);
int MediaStream_Fill(void *stream);
int MediaStream_FreeTrackBlocksFrom(void *stream, int track, uint32_t block, int *out_count);
int MediaStream_GetInfo(void *stream, void *out);
int MediaStream_GetPath(void *stream, const char **out_path);
int MediaStream_Open(void *stream, const char *path, const void *params);
int MediaStream_ReadBlockTimes(void *stream, uint32_t block, uint32_t *out_start_ms, uint32_t *out_length_ms);
int MediaStream_ReleaseChunk(void *stream, int track);
int MediaStream_ReserveBlocks(void *stream);
int MediaStream_Seek(void *stream, uint32_t position_ms);
int MediaStream_TrimTrackBlocks(void *stream, int track);
void MediaTrack_AdvanceLoadState(struct MediaTrack *track);
void MediaTrack_ApplyAudiobookSpeed(struct MediaTrack *track);
void MediaTrack_ApplyEQ(struct MediaTrack *track);
void MediaTrack_ApplyPlaybackSettings(struct MediaTrack *track);
void MediaTrack_ApplyVolumeAdjustment(struct MediaTrack *track);
int MediaTrack_IsReady(struct MediaTrack *track);
void MediaTrack_RecordCompletedPlay(struct MediaTrack *track);
void MediaTrack_RecordStop(struct MediaTrack *track, uint32_t position_ms);
void MediaTrack_Start(struct MediaTrack *track, int start_ms, int stop_ms);
void MediaTrack_StartIfNew(struct MediaTrack *track);
void MediaTrack_StartPaused(struct MediaTrack *track, int start_ms, int stop_ms);
void MemoryController_SetPowerMode(uint32_t mode);
void MemoryController_SetRefreshClock(uint32_t mhz);
void MemoryStream_Destroy(void *stream);
void *MemoryStream_Init(void *stream, const void *data, uint32_t bytes);
void *MemoryWindowOwner_Get(void);
void MemoryWindowOwner_GiveBack(void *owner, uint32_t token);
int MemoryWindowOwner_IsTaken(void *owner);
void *MemoryWindowOwner_Take(void *owner, uint32_t *out_token);
void MemoryWindow_Map(void *window);
void MemoryWindow_Reserve(uint32_t heap_base, uint32_t *heap_bytes);
void MemoryWindow_Restore(void);
void Memory_Zero(void *destination, int32_t bytes);
void *Memory_ZeroAligned(void *destination, uint32_t bytes);
void *Memory_ZeroAligned_thunk(void *destination, uint32_t bytes);
uint32_t MenuItemPreference_Bit(uint32_t preference);
uint32_t MenuItemPreference_Group(uint32_t preference);
int MenuItem_SetVisible(uint32_t item_id, uint32_t visible);
int MenuItem_SetVisible_thunk(uint32_t item_id, uint32_t visible);
void MenuItems_RegisterAll(void);
void MenuItems_RegisterResourceType(uint32_t type);
int MenuList_GetRowProperty(void *list_model, uint32_t type, uint32_t property, int index, void *out);
int MenuList_QueryProperty(void *menu_list, uint32_t type, uint32_t property, uint32_t *out);
void MenuList_RebuildVisibleItems(void *menu_list, void *view, int refresh_subscriptions);
void MenuList_SaveState(void *state, void *list);
int MenuList_SetItemTable(void *menu_list, uint32_t table_id, void *view);
void MenuRowBitmapView_Draw(void *view, void *draw_argument, const int32_t *clip);
void *MenuRowModel_Construct(void *row, uint32_t style, uint32_t view_id, uint32_t cell_count, int height, int submenu);
void *MessageQueue_Create(int32_t entries);
int MessageQueue_FindPending(void *queue, int (*match)(void *node, void *argument), void *argument);
int MessageQueue_ReceiveWait(void *queue, void *out, void **out_node);
int MessageQueue_ReleaseNode(void *node);
int MessageQueue_Send(void *source, void *destination, void *message, int wait_for_node, int synchronous, int drop_when_pending);
int MessageQueue_TryReceive(void *queue, void *out, void **out_node);
void MessageThread_Run(void *thread);
int MicrophoneManager_AttachDock(void *manager);
int MicrophoneManager_AttachHeadset(void *manager, uint32_t input, uint32_t type);
int MicrophoneManager_DetachDock(void *manager);
int MicrophoneManager_DetachHeadset(void *manager, uint32_t input);
void *MicrophoneManager_Get(void);
uint32_t MicrophoneManager_GetActiveInput(void *manager);
int MicrophoneManager_GetRecordingPath(void *manager, char *out);
int MicrophoneManager_HasMicrophone(void *manager);
void MicrophoneManager_PrepareRecording(void *manager, const char *name, uint32_t channels, uint32_t rate, uint32_t sample_bytes, uint8_t continues);
int MicrophoneManager_SetActiveInput(void *manager, uint32_t input);
int MicrophoneManager_StartRecording(void *manager);
int MicrophoneManager_StopRecording(void *manager, int keep_input);
int MicrophoneManager_TogglePause(void *manager);
void MikeyTask_Run(void);
uint32_t Mikey_IdentifyHeadset(void);
void Mikey_Init(void);
void Mikey_PostButtonChange(uint32_t button, uint32_t state, uint32_t previous);
int Mikey_ReadRegister(uint8_t reg, uint8_t *out);
int Mikey_RequestSetup(int settle);
int Mikey_SetActivity(uint32_t type, uint32_t activity);
int Mikey_SetInterruptMask(uint32_t mask);
int Mikey_SetMode(uint32_t mode);
void Mikey_UpdateButtons(int initial);
int Mikey_WriteRegister(uint8_t reg, uint8_t value);
int MockupMode_CreateScreen(void *service);
void *MockupMode_Get(void);
void Model_Notify(void *model, uint32_t type, uint32_t property);
int Movies_DispatchAction(void *controller, const char *action, uint32_t argument);
void Mpeg4Decoder_Close(void *decoder);
void *Mpeg4Decoder_Construct(void *decoder);
int Mpeg4Decoder_DecodeFrame(void *decoder, const uint8_t *data, uint32_t size, void *surface);
void Mpeg4Decoder_EnableInterrupt(void);
void *Mpeg4Decoder_Get(void);
void Mpeg4Decoder_OnInterrupt(void);
int Mpeg4Decoder_Open(void *decoder, void *info);
void Mpeg4Decoder_PrepareFrame(const void *stream_header, const void *frame_header, const uint8_t *data);
void Mpeg4Decoder_SetPicture(int output, uint32_t luma, uint32_t chroma);
void Mpeg4Decoder_SetSize(uint32_t x, uint32_t columns, uint32_t y, uint32_t rows);
int MruCache_Create(uint32_t value_bytes, uint32_t count, void **out_cache);
void MruCache_Drop(void *cache, void *entry);
int MruCache_Find(uint32_t key, void *cache, void **out_value);
int MruCache_FindOrReplace(uint32_t key, void *cache, void **out_value);
void MruCache_MoveToFront(void *cache, void *entry);
void MruCache_Set(void *cache, uint32_t key, const void *value);
void MultiAppDataLoader_LoadAll(void *task);
int MultiAppDataLoader_Run(void *task);
void *MusicLoadingTask_Create(void *memory);
int MusicLoadingTask_Run(void *task);
int MusicMenu_Activate(void *controller, int entering);
int MusicNowPlaying_DispatchAction(void *controller, const char *action, uint32_t argument);
void MusicNowPlaying_ShowDefaultLayout(void *controller);
void *Mutex_Init(void *mutex);
void Mutex_InitRecursiveCore(void *mutex, void *attributes);
int Mutex_Lock(void *mutex);
int Mutex_Unlock(void *mutex);
struct NativePath *NativePath_Destroy(struct NativePath *path);
struct NativePath *NativePath_InitEmpty(struct NativePath *path);
struct NativePath *NativePath_InitFromString(struct NativePath *path, const struct NativeString *string);
struct NativePath *NativePath_InitUtf8(struct NativePath *path, const char *utf8);
void NativeString_AppendUtf8(struct NativeString *string, const char *text);
struct NativeString *NativeString_Assign(struct NativeString *string, const struct NativeString *source);
void NativeString_AssignCharacters(struct NativeString *string, const char *text, int characters);
void NativeString_AssignUtf16(struct NativeString *string, const uint16_t *text, int characters);
void NativeString_AssignUtf8(struct NativeString *string, const char *text);
int NativeString_CompareUtf8(const struct NativeString *string, const char *utf8);
void NativeString_Compose(struct NativeString *string);
void NativeString_DecodePercent(struct NativeString *text, struct NativeString *out);
struct NativeString *NativeString_Destroy(struct NativeString *string);
int NativeString_Equals(const struct NativeString *left, const struct NativeString *right);
int NativeString_Find(const struct NativeString *string, const char *text, int start);
int NativeString_FindCharacter(const struct NativeString *string, uint32_t character, int start);
int NativeString_FindIgnoreCase(const struct NativeString *string, const char *text, int start);
int NativeString_Format(struct NativeString *string, const char *format, ...);
uint32_t NativeString_GetCharacter(const struct NativeString *string, int index);
char *NativeString_GetUtf8(struct NativeString *string);
void NativeString_InitConcat(struct NativeString *out, const struct NativeString *left, const struct NativeString *right);
struct NativeString *NativeString_InitCopy(struct NativeString *string, const struct NativeString *source);
struct NativeString *NativeString_InitEmpty(struct NativeString *string);
void NativeString_InitFirst(struct NativeString *out, const struct NativeString *source, int count);
void NativeString_InitLast(struct NativeString *out, const struct NativeString *source, int count);
void NativeString_InitSubstring(struct NativeString *out, const struct NativeString *source, int index, int count);
struct NativeString *NativeString_InitUtf8(struct NativeString *string, const char *utf8);
void NativeString_InsertUtf8(struct NativeString *string, int index, const char *text);
int NativeString_IsEmpty(const struct NativeString *string);
int NativeString_NotEquals(const struct NativeString *left, const struct NativeString *right);
void NativeString_Remove(struct NativeString *string, int index, int count);
int NativeString_RemoveCharacter(struct NativeString *string, uint32_t character);
int NativeString_ReplaceCharacter(struct NativeString *string, uint32_t from, uint32_t to);
void NativeString_ToUpper(struct NativeString *string);
int NativeString_TrimEnd(struct NativeString *string);
void NativeString_Truncate(struct NativeString *string, int characters);
void NavigatorProperties_Commit(void *properties);
int NavigatorProperties_GetInteger(void *properties, void *key);
void *NavigatorProperties_GetPointer(void *properties, void *key);
int NavigatorProperties_Has(void *properties, void *key);
void NavigatorProperties_Keep(void *properties, void *key);
int NavigatorProperties_Remove(void *properties, void *key);
int NavigatorProperties_RemoveLasting(void *properties, void *key);
void NavigatorProperties_SetInteger(void *properties, void *key, const uint32_t *value);
void NavigatorProperties_SetPointer(void *properties, void *key, void *value);
void *NavigatorProperties_SetString(void *properties, void *key, void *value);
int Navigator_CountAboveScreen(void *navigator, uint32_t screen_id);
int Navigator_CountControllers(void *navigator);
void *Navigator_Get(void);
int Navigator_HasScreen(void *navigator, uint32_t screen_id);
void Navigator_PopControllers(void *navigator, int after_first, uint32_t stop_key, uint32_t stop_screen_id);
void Navigator_PopToMainScreen(void);
void Navigator_PopToMainScreenOnly(void);
void Navigator_PopToPixoMainScreen(void);
void Navigator_PopToScreen(uint32_t screen_id, uint32_t push_history, uint32_t skip_history);
void Navigator_PopTop(uint32_t flags);
void Navigator_PopUntilScreen(void *navigator, uint32_t screen_id, int count);
void Navigator_Push(void *navigator, void *controller, uint32_t flags);
int NestedPlaylistsController_LayoutShown(void *controller, int restoring);
int NestedPlaylistsController_SelectRow(void *controller, int index, int reset_selection);
int NestedPlaylists_DispatchAction(void *controller, const char *action, uint32_t argument);
int NestedPlaylists_MapVisibleRow(void *controller, int row);
int NestedVideoPlaylists_DispatchAction(void *controller, const char *action, uint32_t argument);
int NoteLinks_HighlightNext(void *links);
int NoteLinks_HighlightPrevious(void *links);
void NoteParser_DecodeRot13(void *parser, void *start_tag, void *end_tag);
void NoteParser_HandleTag(void *parser, void *start_tag, void *end_tag);
int Note_GetHighlightedLink(void *service, void *note, const struct NativeString **target, uint8_t *now_playing, uint8_t *full_screen, uint8_t *push_history, uint8_t *pop_all, uint32_t *start, uint32_t *end);
void Note_Load(void *note, void *context);
int NotesService_FindAnchor(void *service, void *note, const struct NativeString *name);
int NotesService_FollowLink(void *service, void *note, uint32_t *start, uint32_t *end);
void *NotesService_Get(void);
void *NotesService_GetCurrentNote(void *service);
int NotesService_GetResource(void *service, uint32_t type, uint32_t property, void **out);
int NotesService_HandleEvent(void *service, void *event);
void NotesService_Load(void *service, void *task);
void NotesService_PushHistory(void *service, void *object);
void NotesService_ScrollToAnchor(void *service);
int NotificationCenter_AddObserver(void *center, void *observer, uint32_t topic);
int NotificationCenter_Broadcast(void *center, uint32_t topic, uint32_t arg, const void *data, uint32_t bytes);
void *NotificationCenter_Get(void);
void NotificationCenter_Post(uint32_t topic, uint32_t arg, const void *data, uint32_t bytes);
int Notifier_AddReceiver(void *notifier, void *receiver);
int Notifier_Init(void *notifier);
void Notifier_Post(void *notifier, uint32_t code, void *a, void *b, void *c);
int NowPlayingModel_AdjustRating(void *model, int delta);
void NowPlayingModel_AllowIdleJump(void *model);
void NowPlayingModel_BlockIdleJump(void *model);
void *NowPlayingModel_Get(void);
int NowPlayingModel_GetProperty(void *model, uint32_t type, uint32_t property, uintptr_t *out);
void NowPlayingModel_HandleIdleTimer(void *model, int flag);
void NowPlayingModel_HandlePlayState(void *model);
void NowPlayingModel_NotifyPlayStateImages(void *model);
int NowPlayingModel_RefreshCurrentItem(void *model);
void NowPlayingModel_RestartIdleTimer(void *model);
int NowPlayingTVOutAsk_HandleSelect(void *controller, const void *event);
int NowPlaying_BuildAndShowContextualMenu(void *controller, uint32_t argument);
int NowPlaying_CommitShuffleSlider(void *controller);
void NowPlaying_EmitLayoutEvent(void *controller, const void *event);
int NowPlaying_HandleControlTimeout(void *controller);
int NowPlaying_HandleNextTrack(void *controller);
int NowPlaying_HandlePreviousTrack(void *controller);
int NowPlaying_HandleSelectGenius(void *controller);
int NowPlaying_HandleSelectProgress(void *controller);
int NowPlaying_HandleSelectRating(void *controller);
int NowPlaying_HandleSelectScrub(void *controller);
int NowPlaying_HandleSelectShuffleSlider(void *controller);
int NowPlaying_HandleStartGenius(void *controller);
int NowPlaying_HandleWheelGenius(void *controller, void *event);
int NowPlaying_HandleWheelRating(void *controller, void *event);
int NowPlaying_HandleWheelShuffleSlider(void *controller);
void NowPlaying_RestartTimer(void *controller);
void *Object_GetInterface(void *object, uint32_t interface);
void Observer_AddSubscription(void *subject, void *observer);
int Observer_Notify(void *subject, void *event, int other_contexts, int no_wait, uint32_t wait_for_node);
int Observer_NotifyAndDelete(void *subject, void *event, uint32_t wait_for_node);
void Observer_RemoveFromAllSubjects(void *observer);
void Observer_RemoveSubscription(void *subject, void *observer, int remove_all);
int OnTheGo_AddBrowserSelection(void *otg, int row, void *browser, int save);
int OnTheGo_AddSelection(void *browser, int row, void *source_list);
int OnTheGo_RemoveEntry(void *browser, uint32_t row);
int OnTheGo_RestoreFromFile(void *track_data, struct MediaList *list, uint32_t unused, uint32_t db_time, const uint16_t *path);
int OnTheGo_SaveAsPlaylist(void *browser, const void *name, uint32_t index);
int OnTheGo_WritePlaylistInfo(void *browser, const char *path);
int OnTheGo_WriteSavedPlaylistInfo(void *browser, uint32_t index);
void OptionBarView_Draw(void *view, void *draw_argument, const int32_t *clip);
void OptionBarView_DrawThumb(void *view, void *context, const int32_t *rect);
void OptionBarView_DrawWell(void *view, void *context, const int32_t *rect);
void OptionBarView_SetSelected(void *bar, uint32_t index);
void PCMDecoder_Close(void *decoder);
int PCMDecoder_Configure(void *decoder, const uint8_t *format);
void PCMDecoder_Construct(void *decoder);
int PCMDecoder_DecodeFrame(void *decoder);
void *PCMDecoder_Get(void);
void PCMDecoder_Halt(void *decoder);
void PCMDecoder_Pause(void *decoder);
void PCMDecoder_Resume(void *decoder);
void PCMDecoder_ScheduleNext(void *decoder);
int PCMDecoder_Unhalt(void *decoder);
int PCMDecoder_WaitForWork(void *decoder);
void *PCMParser_Construct(void *parser);
void PCMParser_Delete(void *parser);
int PCMParser_GetInfo(void *parser, void *out_info);
uint32_t PMU_DecodeInterrupts(const uint8_t *bytes);
int PMU_IsAdapterPresent(void);
int PMU_IsBatteryLow(void);
int PMU_IsSystemVoltageLow(void);
int PMU_IsUsbHostPresent(void);
int PMU_IsUsbPowerPresent(void);
int PMU_Lock(void);
int PMU_MeasureAdcInput(uint32_t input, uint32_t flags, uint32_t *out_raw);
int PMU_ReadAdc(uint32_t kind, uint32_t *out_raw);
int PMU_ReadAdcMillivolts(uint32_t kind, uint32_t *out);
int PMU_ReadInterrupts(uint8_t *bytes);
int PMU_ReadMemory(uint32_t offset, uint32_t count, void *buffer);
int PMU_ReadRegisters(uint8_t reg, uint32_t count, uint8_t *bytes);
int PMU_ReadRtc(uint32_t bank, uint8_t *bcd);
int PMU_RequestShutdown(uint32_t bit);
void PMU_SelectUsbSupply(int usb_active);
int PMU_SetAccessoryBias(int on);
void PMU_SetBacklightEnabled(int enabled);
void PMU_SetBacklightLevel(uint32_t level);
int PMU_SetBacklightPercent(uint32_t percent);
void PMU_SetCodecSupply(uint32_t millivolts);
void PMU_SetDiskSupply(int on);
void PMU_SetHcldo(uint32_t millivolts);
void PMU_SetUsbSupply(uint32_t millivolts);
void PMU_ShutdownAndWait(void);
int PMU_Unlock(void);
int PMU_WriteInterruptMasks(const uint8_t *bytes);
int PMU_WriteLdo(uint32_t index, uint8_t out, uint32_t enable);
int PMU_WriteMemory(uint32_t offset, uint32_t count, const void *buffer);
int PMU_WriteRegisters(uint8_t reg, uint32_t count, const uint8_t *bytes);
int PMU_WriteRtc(uint32_t bank, const uint8_t *bcd);
int Partition_FindData(void *device, uint8_t *out_scheme, uint32_t *out_start, uint32_t *out_count, uint32_t *out_apm, int flag);
int Partition_FindFirmware(void *device, uint32_t *out_start, uint32_t *out_count);
int Partition_MountData(void *device, int flag);
int Partition_QueryFirmwareExtent(void *block_buffer, uint32_t *out_start, uint32_t *out_count);
int Partition_WriteFirmwareLayout(uint32_t start, uint32_t count, void *block_buffer, uint32_t *out_free_start, uint32_t *out_free_count);
int PhotoAlbum_CopyName(void *album, char *out, int bytes);
void *PhotoAlbum_Create(void *database, uint32_t id);
void *PhotoAlbum_FindImageById(void *album, uint32_t artwork_id);
void *PhotoAlbum_GetImageAt(void *album, uint32_t index);
void PhotoAlbum_GetName(struct NativeString *out, void *const *album_ref);
void *PhotoAlbum_GetNext(void *album);
int PhotoAlbum_IsValid(const void *album);
int PhotoAlbum_ReleaseImages(void *album, uint32_t first, uint32_t last);
void PhotoBrowseService_Attach(void *service);
void *PhotoBrowseService_Get(void);
int PhotoBrowseService_GetAlbumPhotoCount(void *service, uint32_t album);
void PhotoBrowseService_Release(void *service);
void PhotoBrowseService_SetAlbum(void *service, int album);
void PhotoBrowseService_SetPhoto(void *service, int photo);
void PhotoBrowseService_SetSlidePeriod(void *service, int milliseconds);
void PhotoBrowseService_StartGrid(void *service);
void PhotoBrowseService_StartPreview(void *service);
void *PhotosMenuController_Construct(void *memory, const char *name);
void *PhotosMenuController_CreateNamed(const char *name);
void *PhotosMenuController_CreateScreen(const char *name, uint32_t screen_id, uint32_t layout_id, uint32_t transition);
int PhotosMenu_DispatchAction(void *controller, const char *action, uint32_t argument);
void *PickerView_CreateFromDescriptor(void *owner, void *parent, void *event_target, const void *descriptor);
void *PictureTransition_Construct(void *memory, void *old_surface, void *new_surface, uint8_t overlay_is_old, uint8_t try_window);
void Piezo_PlayToneBlocking(uint32_t hertz, uint32_t microseconds);
void Pixel_BlendOver(uint8_t *out, const uint8_t *destination, const uint8_t *source);
void Pixel_Mix(uint8_t *out, const uint8_t *destination, const uint8_t *source, uint32_t alpha);
void Pixel_Unpack(uint32_t pixel, uint32_t format, uint8_t *out_rgba);
uint64_t Platform_GetFireWireGuid(void);
const void *Platform_GetFireWireGuidBytes(void);
int Platform_InitMicrosecondCounter(void);
int PlayCounts_Read(void *browser);
int PlayCounts_Write(void *browser);
struct MediaEntry *PlaybackList_GetEntryByIndex(void *list, uint32_t index);
int PlaylistsController_Activate(void *controller, int entering);
int PlaylistsController_SelectRow(void *controller, int index, int reset_selection);
int PlistCursor_FindKey(void *cursor, void *key);
int PlistCursor_GetArray(void *cursor, int index, void *out_cursor);
uint32_t PlistCursor_GetCount(void *cursor);
int32_t PlistCursor_GetInteger(void *cursor, int index, int32_t fallback);
int64_t PlistCursor_GetInteger64ByKey(void *cursor, void *key, int64_t fallback);
void PlistCursor_GetString(void *out, void *cursor, int index, const char *fallback);
void PlistCursor_Init(void *cursor);
void PlistDocument_Destroy(void *document);
void *PlistDocument_Load(void *document, struct NativePath *path, uint32_t volume);
void PlistWriter_AddInteger64(void *writer, int64_t value, uint32_t indent);
void PlistWriter_AddUnsigned(void *writer, uint32_t value, uint32_t indent);
void PlistWriter_Append(void *writer, const char *text);
void PlistWriter_Begin(void *writer);
void PlistWriter_CloseArray(void *writer, uint32_t indent);
void PlistWriter_CloseDict(void *writer, uint32_t indent);
void *PlistWriter_Construct(void *writer, char *buffer, uint32_t bytes, uint32_t indent_kind);
void PlistWriter_End(void *writer);
void PlistWriter_OpenArray(void *writer, const char *key, uint32_t indent);
void PlistWriter_OpenBareDict(void *writer, uint32_t indent);
void PlistWriter_OpenDict(void *writer, const char *key, uint32_t indent);
void PlistWriter_Reset(void *writer);
void PlistWriter_WriteBool(void *writer, const char *key, uint32_t value, uint32_t indent);
void PlistWriter_WriteData(void *writer, const char *key, const char *value, uint32_t indent);
void PlistWriter_WriteInteger(void *writer, const char *key, int32_t value, uint32_t indent);
void PlistWriter_WriteInteger64(void *writer, const char *key, int64_t value, uint32_t indent);
void PlistWriter_WriteReal(void *writer, const char *key, const char *value, uint32_t indent);
void PlistWriter_WriteString(void *writer, const char *key, const char *value, uint32_t indent);
void PlistWriter_WriteUnsigned(void *writer, const char *key, uint32_t value, uint32_t indent);
int PodcastEpisodes_BuildAndShowContextualMenu(void *controller);
int PodcastEpisodes_DispatchAction(void *controller, const char *action, uint32_t argument);
int Podcasts_AddRowToOnTheGo(void *controller, int row);
int Podcasts_BuildAndShowContextualMenu(void *controller);
int Podcasts_DispatchAction(void *controller, const char *action, uint32_t argument);
int Podcasts_PlayRow(void *controller, int row);
int Podcasts_SelectRow(void *controller, int row, int changed);
void PowerController_ApplyBacklight(void *controller, uint32_t backlight, uint32_t mode);
void PowerController_CloseScreen(void *controller);
void PowerController_ForgetScreen(void *controller);
void *PowerController_Get(void);
void PowerController_HandleBacklightOff(void *controller);
void PowerController_HandleBacklightOn(void *controller);
void PowerController_HandleCharging(void *controller);
void PowerController_HandleEnteringSleep(void *controller);
void PowerController_HandleGameStarted(void *controller);
void PowerController_HandleIdleClock(void *controller);
void PowerController_HandleIdleTimeout(void *controller);
void PowerController_HandlePlayingBacklightOff(void *controller);
void PowerController_NotifyGameStarted(void *controller);
void PowerController_NotifyPlaybackStarted(void *controller);
void PowerController_NotifyPlaybackStopped(void *controller);
void PowerController_NotifyRecordingClosed(void *controller);
void PowerController_NotifyRecordingOpened(void *controller);
void PowerController_PostEvent(void *controller, uint32_t event);
void PowerController_PostSleepEvent(void *controller);
void PowerController_RestartIdleTimer(void *controller, uint32_t milliseconds);
void PowerController_RunNextEvent(void *controller);
void PowerController_SetSleepAfterWake(void *controller);
void PowerController_WaitAwake(void);
int PowerStatusView_GetLevelChild(void *view);
int PowerStatusView_GetStateChild(void *view);
void PowerStatusView_Refresh(void *view);
void PowerStatusView_ShowChildren(void *view, int first, int second);
void PowerStatusView_UpdateAll(void *view);
void Power_CheckAfterUnplug(void);
uint32_t Power_EnterLightSleep(int mode);
uint32_t Power_GetChargeState(void);
uint32_t Power_GetSource(void);
uint8_t Power_IsExternalPowerConnected(void);
void Power_RestartForLowBattery(void);
uint32_t Power_RestoreSleepWake(void);
void Power_UpdateChargeBlock(void);
void *PreferencesService_Get(void);
uint32_t PreferencesService_Get60BC(void *service);
int PreferencesService_GetAudiobookSpeed(void *service);
uint32_t PreferencesService_GetBrightness(void *service);
void PreferencesService_GetRadioRecord(void *out, void *service);
int PreferencesService_GetResource(void *service, uint32_t type, uint32_t id, void **out);
uint32_t PreferencesService_GetSortBy(void *service);
int PreferencesService_GetTimeInTitle(void *service);
int PreferencesService_IsMenuItemVisible(void *service, uint32_t preference);
int PreferencesService_IsMusicMenuItemVisible(void *service, uint32_t preference);
void PreferencesService_ReconcileTimeZone(void *service);
void PreferencesService_SetAudiobookSpeed(void *service, int speed);
void PreferencesService_SetBrightness(void *service, uint32_t brightness);
void PreferencesService_SetMenuItemVisible(void *service, uint32_t preference, int visible);
void PreferencesService_SetMusicMenuItemVisible(void *service, uint32_t preference, int visible);
void PreferencesService_SetRadioRecord(void *service, const void *record);
int PreferencesService_SetResource(void *service, uint32_t type, uint32_t id, const void *value, uint32_t bytes);
void PreferencesService_SetTimeZone(void *service, uint32_t zone_id);
void PreferencesService_Start(void *service);
void PreferencesService_StoreSlideshow(void *service);
void PreferencesService_SyncFromFile(void *service);
void Preferences_ClearPlayCountsDirty(void *preferences);
void Preferences_FlushIfDirty(void *preferences);
uint32_t Preferences_GetClickerRoute(void *browser);
uint32_t Preferences_GetLanguage(void);
int32_t Preferences_GetLanguageIndex(void *browser);
uint8_t Preferences_GetPlayCountsDirty(void *preferences);
int Preferences_GetRadioRegion(void *browser);
uint32_t Preferences_GetRepeatMode(void *browser);
uint32_t Preferences_GetShuffleMode(void *browser);
uint32_t Preferences_GetSortBy(void *browser);
uint32_t Preferences_GetTimeZoneId(void *browser);
void Preferences_LoadFile(void *preferences);
void Preferences_MarkDirty(void *preferences);
void Preferences_MarkPlayCountsDirty(void *preferences);
void Preferences_SetAudiobookSpeed(void *browser, int speed);
void Preferences_SetBacklightTimer(void *browser, int32_t index);
void Preferences_SetBrightness(void *browser, uint32_t brightness);
void Preferences_SetClickerRoute(void *browser, uint32_t route);
int Preferences_SetDaylightSaving(void *browser, uint32_t enabled);
void Preferences_SetLanguageIndex(void *browser, int32_t index);
void Preferences_SetRadioRegion(void *browser, int code);
void Preferences_SetRepeatMode(void *browser, uint32_t mode);
void Preferences_SetShuffleMode(void *browser, uint32_t mode);
int Preferences_SetSortBy(void *browser, uint32_t index);
void Preferences_SetSoundCheck(void *browser, uint32_t enabled);
void Preferences_SetTimeFlags(void *browser, uint32_t flags);
int Preferences_SetTimeZoneId(void *browser, uint32_t zone_id);
void Preferences_SetVolumeLimit(void *browser, uint32_t limit);
void Preferences_StoreClockOffset(void *browser);
void *PrimaryDatabase_Get(void);
const char *PrimaryDatabase_GetPath(void *database);
void *Process_GetCurrent(void);
void *Process_GetCurrentContext(void);
void *Process_Spawn(const char *name, int (*main)(int argc, char **argv), const char *arguments, uint32_t priority, uint32_t stack_bytes, int with_queue, uint32_t queue_entries);
void *Process_SpawnLevel(const char *name, int (*main)(int argc, char **argv), uint32_t stack_bytes, uint32_t level);
void *Process_SpawnTaskLevel(const char *name, int (*main)(int argc, char **argv), uint32_t stack_bytes, uint32_t level);
void ProgressBarStyle8_Draw(void *view, void *draw_argument, const int32_t *clip);
int ProgressBar_ComputeFillWidth(void *view, int minimum, int maximum, int value, const int32_t *bar);
void ProgressBar_Draw(void *view, void *draw_argument, const int32_t *clip);
void ProgressBar_DrawMarkers(void *view, void *context, const int32_t *bar);
int ProgressBar_FillWidthForValue(void *view, int value, const int32_t *bar);
void ProgressBar_InitOptionsFromDescriptor(const void *descriptor, void *options);
void ProgressBar_LoadBitmapCaches(void *view);
void ProgressBar_RefreshFromModel(void *view);
int QuickScrollList_IsActive(void *list);
void QuickScrollList_PrepareWheel(void *list);
void QuickScrollList_ScrollByWheel(void *list, int steps, uint32_t speed);
void QuickScrollList_SetState(void *list, uint32_t state);
int QuickScrollList_ShouldStart(void *list, int steps, uint32_t speed, int start_row);
int QuickScrollList_StepGroup(void *list, int direction);
int QuickScrollModel_AddGlyphs(void *model, uint32_t property, void *glyph_set);
void QuickScrollModel_SetText(void *model, int visible, const struct NativeString *text);
void QuickScrollModel_ShowDigitsImage(void *model, int visible, int suppress);
uint32_t QuickScroll_ClassifyLabel(const struct NativeString *label);
void RGB565_BlendDownLeft_Quarter(const uint16_t *source, uint16_t *target, int width, int height);
void RGB565_BlendDownLeft_ThreeQuarters(const uint16_t *source, uint16_t *target, int width, int height);
void RGB565_BlendDownRight_Quarter(const uint16_t *source, uint16_t *target, int width, int height);
void RGB565_BlendDownRight_ThreeQuarters(const uint16_t *source, uint16_t *target, int width, int height);
void RGB565_BlendDown_Quarter(const uint16_t *source, uint16_t *target, int width, int height);
void RGB565_BlendDown_ThreeQuarters(const uint16_t *source, uint16_t *target, int width, int height);
uint32_t RGB565_BlendFixed(uint32_t first, uint32_t second, int weight);
void RGB565_BlendRight_Quarter(const uint16_t *source, uint16_t *target, int width, int height);
void RGB565_BlendRight_ThreeQuarters(const uint16_t *source, uint16_t *target, int width, int height);
void RGB565_ToYuv420(int width, int height, const void *pixels, uint8_t *y, uint8_t *u, uint8_t *v);
int RTC_ApplyDateTime(uint32_t bank, const void *date);
int RTC_GetClockOffset(uint32_t *first, uint32_t *second);
int RTC_GetRawTime(uint32_t *day, uint32_t *second_of_day);
int RTC_GetZoneOffsets(int16_t *zone_minutes, uint8_t *dst_minutes);
void RTC_ReadClock(void *clock);
int RTC_ReadDateTime(struct DateTime *out);
int RTC_ReadFields(void *record);
int RTC_SetDateTime(const struct DateTime *date);
void RTC_SetTimeHook(void (*hook)(void));
void RTC_SetZoneHook(void (*hook)(void));
int RTC_SetZoneOffsets(int zone_minutes, int dst_minutes);
void RTC_WriteClock(const void *clock);
void RTC_WriteFields(const void *record, uint32_t mask);
void RTXCbug_MainMenu(void);
void RTXCbug_Run(void);
void RadioModel_ApplyRegion(void *model, uint32_t code);
void *RadioModel_Get(void);
int RadioModel_GetProperty(void *model, uint32_t type, uint32_t property, void **out);
int RadioModel_HandleEvent(void *model, void *event);
int RadioModel_IsPaused(void *model);
int RadioModel_IsPlaying(void *model);
int RadioModel_IsTunerAttached(void *model);
void RadioModel_NextPreset(void *model);
void RadioModel_Pause(void *model);
void RadioModel_PreviousPreset(void *model);
void RadioModel_SaveFile(void);
void RadioModel_SeekDown(void *model);
void RadioModel_SeekUp(void *model);
void RadioModel_SelectRegion(void *model, uint32_t row);
void RadioModel_SetFrequency(void *model, uint32_t kilohertz, int force);
void RadioModel_Start(void *model);
int RadioModel_StepFrequency(void *model, int steps);
void RadioModel_Stop(void *model);
void RadioModel_TogglePreset(void *model);
void *RadioPreset_Init(void *preset, uint32_t kilohertz, const char *name);
void *RadioPresets_Find(void *presets, uint32_t kilohertz);
void *RadioPresets_GetAt(void *presets, int index);
int RadioPresets_Remove(void *presets, void *preset);
int RadioScreenController_Activate(void *controller, int first);
int RadioScreenController_Deactivate(void *controller, int last);
int RadioScreenController_HandleAction(void *controller, const char *action, void *event);
void RadioScreenController_StopScan(void *controller);
void *RadioStations_Find(void *stations, uint32_t kilohertz);
int RadioStations_Has(void *stations, uint32_t kilohertz);
void RadioStations_Set(void *stations, uint32_t kilohertz, int on);
void *RadioTuner_Get(void);
uint32_t RadioTuner_GetFrequency(void *tuner);
void RadioTuner_GetRdsText(void *out, void *tuner, uint32_t kind);
uint32_t RadioTuner_GetRegion(void *tuner);
void RadioTuner_HandleAccessoryEvent(void *tuner, const uint8_t *event);
int RadioTuner_IsAttached(void *tuner);
void RadioTuner_OnPacket(void *observer, uint32_t topic, uint32_t arg, const uint8_t *data, uint32_t bytes);
int RadioTuner_Seek(void *tuner, int direction, uint32_t threshold);
int RadioTuner_SetFrequency(void *tuner, uint32_t kilohertz);
void RadioTuner_SetPower(void *tuner, int on);
void RadioTuner_SetRegion(void *tuner, uint32_t code);
int RadioTuner_StoreFrequency(void *tuner, uint32_t kilohertz);
int RadioTuner_StoreRdsRecord(void *tuner, const void *packet);
int Receiver_Init(void *receiver, void *callback, void *context);
void *Recorder_Get(void);
void Recorder_Pause(void *recorder);
int Recorder_RunTask(void);
void Recorder_Start(void *recorder, const char *path, uint32_t channels, uint32_t rate, uint32_t bits, uint32_t headset, uint32_t continues);
void Recorder_Stop(void *recorder, int keep_input);
void Recorder_WakeWriter(void);
void Recorder_WritePending(void *recorder);
uint32_t RecordingBuffer_Append(void *buffer, uint32_t bytes, const void *samples);
void RecordingBuffer_FreeBlock(void *buffer);
void *RecordingBuffer_Get(void);
uint32_t RecordingBuffer_PeekBlock(void *buffer, uint32_t block_bytes, void **out_data, int partial);
void RecordingBuffer_Release(void *buffer);
int RecordingBuffer_Reserve(void *buffer);
void RecordingBuffer_Reset(void *buffer, int keep_count);
void Rect_Intersect(int32_t *rect, const int32_t *other);
int Rect_IsEmpty(const int32_t *rect);
void Rect_Offset(int32_t *rect, int dx, int dy);
void Rect_SetEmpty(int32_t *rect);
void Rect_Union(int32_t *rect, const int32_t *other);
void *RefreshMenuRow_Initialize(void *row, int submenu);
int RemoteUI_Activate(void *controller, int entering);
void RemoteUI_ApplyState(void *remote_ui_service, int active, int remote_ui, int argument);
void *RemoteUI_Get(void);
int RemoteUI_HandleAction(void *controller, const char *action, void *argument);
int RemoteUI_HandleEvent(void *remote_ui_service, void *event);
void RemoteUI_SetActive(void *remote_ui_service, int active, int remote_ui, int argument);
void RemoteUI_SetImage(void *remote_ui_service, void *image);
void RemoteUI_SwitchToDefault(void *controller);
void RemoteUI_SwitchToDisplayImage(void *controller);
uint32_t RentalInfoModel_GetDaysLeft(void *model);
void *RentalInfoModel_GetInstance(void);
int RentalInfoModel_GetSecondsLeft(void *model);
int RentalInfoModel_SetItem(void *model, const void *item);
int RentalsController_HiliteRow(void *controller, int row);
int RentalsController_SelectRow(void *controller, int row, int changed);
void *RentalsScreenController_Create(void *context, uint32_t screen_id, uint32_t layout_id, uint32_t argument);
void ResetSocAndWait(void);
int ResistorAccessory_IsPresent(void);
int ResistorAccessory_IsValidId(int id);
int ResistorAccessory_ReadId(void);
void *ResourceBank_ConstructRom(void *bank, const void *image, uint32_t bytes);
void *ResourceBank_Destroy(void *bank);
const void *ResourceBank_FirstResource(void *bank, uint32_t type, uint32_t *id, uint32_t *bytes);
void *ResourceBank_GetResource(void *bank, uint32_t type, uint32_t id, uint32_t *out_bytes);
void ResourceBank_InitOverrides(void *bank);
const void *ResourceBank_NextResource(void *bank, uint32_t *id, uint32_t *bytes);
void ResourceBank_RemoveHeapResource(void *bank, uint32_t type, uint32_t id);
void ResourceBank_SetResource(void *bank, uint32_t type, uint32_t id, const void *data, uint32_t bytes);
void ResourceBlockList_AppendBorrowedBlock(void *list, const void *data, uint32_t bytes, uint32_t metadata);
void ResourceDtTm_CopyDefault(void *out_date);
uint32_t ResourceName_GetId(void *name);
uint32_t *ResourceNames_FindOrInsertSlot(void *map, const void *name);
int ResourceOverrides_EraseEntry(void *map, uint32_t type, const uint32_t *entry);
int ResourceOverrides_Find(void *map, uint32_t type, uint32_t id, uint32_t **entry);
uint32_t ResourceScreen_Activate(void *controller, uint32_t entering);
uint32_t ResourceScreen_Deactivate(void *controller, uint32_t leaving);
int ResourceScreen_HandleEvent(void *controller, void *event);
void *ResourceService_FindResource(void *service, uint32_t type, uint32_t id, uint8_t *out_found);
void *ResourceService_GetBitmap(void *service, uint32_t id);
void *ResourceService_GetIndexedResource(void *service, uint32_t type, uint32_t property, uint32_t index);
void *ResourceService_GetResource(void *service, uint32_t type, uint32_t id);
char *ResourceService_GetString(void *service, uint32_t id);
void ResourceService_SetResource(void *service, uint32_t type, uint32_t id, const void *value, uint32_t bytes);
void *RomResourceIndex_Find(void *index, uint32_t resource_type, uint32_t resource_id, uint32_t *out_length);
void RootView_RunLayout(void *root);
void Runtime_Abort(void);
void *Runtime_Bsearch(const void *key, const void *base, uint32_t count, uint32_t size, int (*compare)(const void *, const void *));
void Runtime_Free(void *allocation);
int64_t Runtime_IDiv64(int64_t numerator, int64_t divisor);
uint64_t Runtime_IDivMod(int32_t numerator, int32_t divisor);
void *Runtime_Malloc(uint32_t byte_count);
int Runtime_Memcmp(const void *left, const void *right, uint32_t bytes);
void Runtime_Memcpy(void *destination, const void *source, uint32_t bytes);
void Runtime_Memcpy_thunk(void *destination, const void *source, uint32_t bytes);
void Runtime_Memmove(void *destination, const void *source, uint32_t bytes);
void Runtime_Memset(void *destination, uint32_t bytes, uint32_t value);
void Runtime_OperatorDelete(void *allocation);
void *Runtime_OperatorNew(uint32_t byte_count);
void *Runtime_OperatorNewChecked(uint32_t byte_count);
void Runtime_Panic(uint32_t *frame, uint32_t kind);
void Runtime_Qsort(void *base, uint32_t count, uint32_t size, int (*compare)(const void *, const void *));
void Runtime_QsortArm(void *base, uint32_t count, uint32_t size, int (*compare)(const void *, const void *));
void *Runtime_Realloc(void *allocation, uint32_t byte_count);
void Runtime_ReportUncaughtException(int kind, const char *what);
int Runtime_Snprintf(char *out, uint32_t size, const char *format, ...);
void Runtime_SortPairs(void *pairs, uint32_t count, int (*compare)(const void *left, const void *right, uint32_t context), uint32_t context);
void Runtime_SortWords(uint32_t *words, uint32_t count, int (*compare)(uint32_t left, uint32_t right, uint32_t context), uint32_t context);
int Runtime_Sprintf(char *out, const char *format, ...);
uint32_t Runtime_SquareRootQ8(uint32_t value);
uint32_t Runtime_Strlen(const char *text);
uint64_t Runtime_UDiv64(uint64_t numerator, uint64_t divisor);
uint64_t Runtime_UDivMod(uint32_t numerator, uint32_t divisor);
int Runtime_Vsnprintf(char *out, uint32_t size, const char *format, void *arguments);
int Runtime_Vsprintf(char *out, const char *format, void *arguments);
void SCSIResult_SetSense(void *result, uint32_t status, uint32_t sense_key, uint32_t asc_ascq);
void SCSI_AcquireMedium(void *out_result, void *context, int set_sense);
void SCSI_BeginFirmwareTransfer(void *out_result, void *context);
void SCSI_CheckMedium(void *out_result, void *context, int wait);
void SCSI_DispatchCommand(void *out_result, void *context, void *transport);
void SCSI_FinishFirmwareTransfer(void *out_result, void *context);
void SCSI_HandleCommandD5(void *out_result, void *context, void *transport);
void SCSI_HandleInquiry(void *out_result, void *context, void *transport);
void SCSI_HandleReadBuffer(void *out_result, void *context, void *transport);
void SCSI_HandleReceiveDiagnostic(void *out_result, void *context, void *transport);
void SCSI_HandleSendDiagnostic(void *out_result, void *context, void *transport);
void SCSI_HandleStartStopUnit(void *out_result, void *context, void *transport);
void SCSI_HandleWriteBuffer(void *out_result, void *context, void *transport);
void SCSI_RequestMedium(void *context);
void SCSI_RestartIfUpdatePending(void *context);
void SCSI_WriteFirmwareBlocks(void *out_result, void *context, void *transport);
int SbitFont_BuildGlyphs(void *font, uint32_t kind, uint32_t *count);
int SbitFont_BuildStrike(void *font, void *glyph_indices, uint32_t kind);
uint32_t SbitFont_GetBuiltGlyph(void *font, uint32_t character);
void *SbitFont_GetGlyphSet(void *font);
int ScalableFont_BuildGlyphs(void *font, uint32_t kind, uint32_t *count);
uint32_t ScalableFont_GetBuiltGlyph(void *font, uint32_t character);
uint32_t ScalableFont_GetGlyphIndex(void *font, uint32_t character);
int ScalableFont_GetGlyphMetrics(void *font, uint32_t index, void *out);
void *ScalableFont_GetGlyphSet(void *font);
int ScalableFont_Init(void *font, void *entry);
int ScalableFont_RenderGlyph(void *font, uint32_t unused, uint32_t index, uint8_t *dest, uint32_t stride);
void *ScaleMoveTransition_Construct(void *memory, void *old_surface, void *new_surface, void *width, void *alpha, void *center_x, void *center_y, uint8_t overlay_is_old);
void *ScaleTransition_Construct(void *memory, void *old_surface, void *new_surface, void *width, void *alpha, uint8_t overlay_is_old);
void Scheduler_YieldOrDelay(uint32_t delay);
void ScreenController_BuildEventName(void *out, void *controller, void *event);
void *ScreenController_Construct(void *controller, const char *name);
uint32_t ScreenController_Cover(void *controller);
void *ScreenController_CreateNamed(const char *name, uint32_t screen_id, uint32_t layout_id, uint32_t transition);
int ScreenController_DispatchNamedEvent(void *controller, void *event);
uint32_t ScreenController_Enter(void *controller);
const char *ScreenController_GetName(void *controller);
int ScreenController_HandleEvent(void *controller, void *event);
uint32_t ScreenController_Leave(void *controller);
int ScreenController_PopSelf(void *controller, uint32_t flags);
void ScreenController_RestartTimer(void *controller);
void ScreenController_StartTimer(void *controller, uint32_t milliseconds);
void ScreenController_StopTimer(void *controller);
void ScreenController_SwitchLayoutDefault(void *controller);
void *ScreenDefinition_Destruct(void *definition);
void *ScreenDefinition_GetOrInsertLayout(void *definition, uint32_t layout_id);
void ScreenLockService_BeginVolumeEntry(void *service);
int ScreenLockService_CheckVolumeCombination(void *service, int check_only);
void ScreenLockService_DecrementDigit(void *service);
void ScreenLockService_EndVolumeEntry(void *service);
void *ScreenLockService_Get(void);
int ScreenLockService_GetFocusedDigit(void *service);
int ScreenLockService_GetLockState(void *service);
int ScreenLockService_GetProperty(void *service, uint32_t type, uint32_t property, uintptr_t *out);
void ScreenLockService_IncrementDigit(void *service);
void ScreenLockService_LoadLockFile(void *service, void *combination);
void ScreenLockService_Lock(void *service);
int ScreenLockService_SaveLockFile(void *service, int lock);
int ScreenLockService_SelectDigit(void *service);
int ScreenLockService_SelectVolumeDigit(void *service);
int ScreenLockService_SetLockState(void *service, int state);
int ScreenLockService_Unlock(void *service, int check_only);
void *ScreenState_Init(void *state);
void *ScsiDiskClient_Create(void *memory, void *scsi_context);
void ScsiDiskClient_Request(void *client);
int ScsiDiskMedia_HandlePowerEvent(void *media, uint32_t event);
int SearchController_AddRowToOnTheGo(void *controller, int row);
void *SearchController_Construct(void *memory, void *argument);
uint32_t SearchController_Deactivate(void *controller, uint32_t leaving);
int SearchController_HandleBusy(void *controller);
int SearchController_HandleEvent(void *controller, void *event);
int SearchController_HandleKeyboard(void *controller, void *event);
int SearchController_HandleResults(void *controller);
int SearchController_HideKeyboard(void *controller);
int SearchController_PlayRow(void *controller, int row);
int SearchController_SelectRow(void *controller, int row, int changed);
int SearchController_SortRows(void *controller, void *event);
void SearchResultsList_Clear(void *list);
void SearchResultsList_PushFront(void *list, const void *reference);
int SearchResults_CountHits(void *results);
void *SearchResults_Create(void *memory, uint32_t songs, uint32_t artists, uint32_t albums);
void SearchResults_FreeScores(void *results);
int SearchResults_HasAllScores(void *results);
void *SearchResults_InitCopy(void *memory, const void *source);
void SearchResults_Reserve(void *results, uint32_t items, int query_length);
void SearchRows_AppendNew(void *rows);
void SearchRows_Assign(void *rows, void *results_reference);
int SearchRows_Compare(const struct SearchRow *a, const struct SearchRow *b, struct NativeString *title_b);
int SearchRows_GetCount(void *rows);
struct SearchRow *SearchRows_GetRow(void *rows, int index);
int SearchRows_IsComplete(void *rows);
void SearchRows_Sort(void *rows, uint32_t milliseconds);
void SearchRows_SortNext(void *rows);
void SearchRows_Update(void *rows);
void SearchService_CancelQuery(void *service);
void SearchService_CopyBrowserRef(void *reference_out, void *service);
void SearchService_CopyQuery(void *service, uint16_t **text_out, uint8_t *flag_out);
void SearchService_CopyRowDetail(struct NativeString *out, void *service, const struct SearchRow *row);
void SearchService_CopyRowTitle(struct NativeString *out, void *service, const struct SearchRow *row);
int SearchService_CountResults(void *service);
void *SearchService_Create(void *memory);
int SearchService_GetProperty(void *service, uint32_t type, uint32_t property, void **out);
struct SearchRow *SearchService_GetRow(void *service, int index);
int SearchService_HandleEvent(void *service, void *event);
int SearchService_HandlePollTimer(void *service);
void SearchService_HelperThread(void *service);
int SearchService_IsBusy(void *service);
void SearchService_NotifyProgress(void *service);
void SearchService_NotifyTopResults(void *service, int first);
void SearchService_Prepare(void *service);
int SearchService_PublishResults(void *service);
void SearchService_ReadRowTitle(void *service, const struct SearchRow *row, struct NativeString *out);
int SearchService_RejectsItem(void *service, void *item);
int SearchService_RequestQuery(void *service);
void SearchService_RequestStop(void *service);
void SearchService_ResetBrowser(void *service);
int SearchService_RowsComplete(void *service);
int SearchService_RunFullQuery(void *service);
int SearchService_RunQuery(void *service);
int SearchService_ScoreMatch(void *service, const struct NativeString *text, const uint16_t *query, uint32_t unused);
int SearchService_ScoreWord(void *service, const struct NativeString *text, const uint16_t *word, int length);
void SearchService_SelectAlbum(void *value_out, void *service, int row);
void SearchService_SelectArtist(void *value_out, void *service, uint32_t number);
void SearchService_SetKindMode(void *service, uint32_t mode);
int SearchService_SetProperty(void *service, uint32_t type, uint32_t property, const char *text);
int SearchService_ShowsAlbums(void *service);
int SearchService_ShowsArtists(void *service);
int SearchService_ShowsSongs(void *service);
int SearchService_ShowsVideos(void *service);
int SearchService_SortRows(void *service, uint32_t milliseconds);
void SearchService_StopPollTimer(void *service);
void *SelectionGradient_GetBitmap(void);
void *SelectionModel_FindView(void *model, uint32_t view_id);
void SelectionModel_FlashRow(void *model, int row);
int SelectionModel_GetCurrentIndex(void *model);
int SelectionModel_GetResource(void *model, uint32_t type, uint32_t property, void **out);
int SelectionModel_GlyphsReady(void *model);
void SelectionModel_MarkAlarmWaiting(void *model);
int SelectionModel_ScrollView(void *model, uint32_t view_id, int delta);
int SelectionModel_ScrollViewInLayout(void *model, void *layout, uint32_t view_id, int delta);
void SelectionModel_ShowTriggeredAlarm(void *model);
void SelectionModel_StartGlyphPreload(void *model, int deferred);
void *Semaphore_Create(void);
void Semaphore_Destroy(void *semaphore);
void Semaphore_Post(void *semaphore);
void Semaphore_PostFromInterrupt(void *semaphore);
void Semaphore_PostHandle(void **handle, int from_interrupt);
void Semaphore_Wait(void *semaphore);
int Semaphore_WaitTimeout(void *semaphore, uint32_t ticks);
void Semihost_DebugPrintf(char *format, ...);
void Semihost_DebugVPrintf(char *format, const uint32_t *arguments);
int Semihost_Dispatch(void *frame);
void Semihost_ReadConsoleLine(char *buffer, uint32_t bytes);
void Semihost_WriteChar(uint32_t character);
void Semihost_WriteSpan(char *text, uint32_t bytes);
void SerialAccessory_ParseRing(void *context);
void SerialAccessory_Run(void *context);
void SerialContext_Init(void);
void *SerialRing_Init(void *ring);
int SerialRing_IsEmpty(void *ring);
uint8_t SerialRing_Pop(void *ring);
int SerialRing_Push(void *ring, uint8_t value);
void *SerialTransport_Create(void *memory, int iap_port);
void SerialTransport_DeliverFrame(uint8_t transport_id, const uint8_t *payload, uint32_t bytes);
void SerialTransport_ForwardEvent(void *transport, uint32_t event, int32_t value);
void SerialTransport_PostEvent(uint32_t event, int32_t value);
int SerialTransport_ReceiveFrame(void *transport, const uint8_t *payload, uint32_t bytes);
int SerialTransport_Send(void *transport, void *packet, uint32_t flags);
int Serial_HandleInterrupt(void *context);
int Serial_StorePort1Byte(int logical_port, const uint8_t *value);
int Serial_WritePort1(int logical_port, const uint8_t *bytes, uint32_t count, int wait);
char *SetWarmBootModeTag(uint32_t mode);
int SettingsBacklight_HandleAction(void *controller, const char *action, uint32_t argument);
int SettingsBacklight_Save(void *controller);
int SettingsBacklight_ShowPreview(void *controller);
int SettingsEQ_ApplySelection(void *controller);
int SettingsEQ_HandleAction(void *controller, const char *action, uint32_t argument);
int SettingsEQ_HandleEvent(void *controller, void *event);
int SettingsEQ_SelectCurrentRow(void *controller, uint32_t show_reason);
int SettingsEQ_ShowPreview(void *controller);
int SettingsMainMenu_HandleAction(void *controller, const char *action, uint32_t argument);
uint32_t SettingsMenuListScreenController_Activate(void *controller, uint32_t entering);
uint32_t SettingsMenuListScreenController_Deactivate(void *controller, uint32_t leaving);
void SettingsModel_AdjustBrightness(void *model, int delta);
void SettingsModel_AdjustScrollingSpeed(void *model, int delta);
void SettingsModel_AdjustVolumeLimit(void *model, int delta);
void SettingsModel_ApplyLanguage(void *model, uint32_t preference);
void *SettingsModel_ApplyMainMenuPreferences(void *model);
void *SettingsModel_ApplyMusicMenuPreferences(void *model);
const char *SettingsModel_FormatBytes(void *model, uint64_t bytes);
void *SettingsModel_GetBacklightPreviewBitmap(void *model, uint32_t index);
void *SettingsModel_GetBacklightPreviewText(void *model, uint32_t index);
void *SettingsModel_GetEQPresetName(void *model, uint32_t menu_index);
void *SettingsModel_GetEQPresetPreview(void *model, uint32_t menu_index);
int SettingsModel_GetIndexedProperty(void *model, uint32_t type, uint32_t property, uint32_t index, uintptr_t *out);
void *SettingsModel_GetInstance(void);
int SettingsModel_GetLanguageIndex(void *model);
char *SettingsModel_GetLanguageName(void *model, uint32_t index);
int SettingsModel_GetPackedLanguageCode(void *model);
int SettingsModel_GetProperty(void *model, uint32_t type, uint32_t property, uintptr_t *out);
int SettingsModel_GetSlideshowRepeat(void *model);
int SettingsModel_GetSlideshowShuffle(void *model);
int SettingsModel_GetSlideshowTransition(void *model);
int SettingsModel_GetTVOut(void *settings);
int SettingsModel_GetTVSignal(void *settings);
void SettingsModel_InitMainMenuRows(void *model);
void SettingsModel_InitMusicMenuRows(void *model);
int SettingsModel_IsTVWideScreen(void *settings);
int SettingsModel_IsVideoFit(void *settings);
void SettingsModel_NotifyBrightness(void *model);
void SettingsModel_NotifyClicker(void *model);
void SettingsModel_NotifyRepeat(void *model);
void SettingsModel_NotifyShuffle(void *model);
void SettingsModel_NotifySortBy(void *model);
void SettingsModel_NotifySoundCheck(void *model);
void SettingsModel_NotifyVolumeLimit(void *model);
void SettingsModel_ResetAllSettings(void *model);
void *SettingsModel_ResetMainMenu(void *model);
void *SettingsModel_ResetMusicMenu(void *model);
void SettingsModel_SelectEQMenuIndex(void *model, uint32_t menu_index);
void SettingsModel_SetBacklightPreviewIndex(void *model, uint32_t index);
void SettingsModel_SetBacklightTimer(void *model, uint32_t value);
void SettingsModel_SetLanguage(void *model, uint32_t menu_index);
void SettingsModel_SetPreviewIndex(void *model, uint32_t index);
void SettingsModel_SetSlideshowTransition(void *model, int kind);
void SettingsModel_ToggleClicker(void *model);
void SettingsModel_ToggleMainMenuItem(void *model, uint32_t index);
void SettingsModel_ToggleMusicMenuItem(void *model, uint32_t index);
void SettingsModel_ToggleRepeat(void *model);
void SettingsModel_ToggleShuffle(void *model);
void SettingsModel_ToggleSortBy(void *model);
void SettingsModel_ToggleSoundCheck(void *model);
int SettingsMusicMenu_HandleAction(void *controller, const char *action, uint32_t argument);
int SettingsReset_HandleAction(void *controller, const char *action, uint32_t argument);
int SettingsReset_HandleLanguage(void *controller);
int SettingsVolumeLimit_Activate(void *controller, uint32_t entering);
int SettingsVolumeLimit_Finish(void *controller);
int SettingsVolumeLimit_HandleCenter(void *controller, void *event);
int SettingsVolumeLimit_HandleEvent(void *controller, void *event);
int SettingsVolumeLimit_HandleMenu(void *controller, void *event);
int SettingsVolumeLimit_HandlePlay(void *controller, void *event);
int SettingsVolumeLimit_HandleWheel(void *controller, void *event);
void Settings_FormatByteCount(uint32_t unused0, uint32_t unused1, uint64_t bytes, struct NativeString *out);
uint8_t Settings_GetEUVolumeLimit(void *browser);
int Settings_HandleAction(void *controller, const char *action, uint32_t argument);
int Settings_HandleLanguage(void *controller);
int Settings_OpenVolumeLimitOrLock(void *controller);
int Settings_OpenVolumeLimitOrLockOrEU(void *controller);
int Settings_SetEQPreset(void *browser, uint32_t menu_index);
void Settings_SetEUVolumeLimit(void *browser, uint32_t enabled);
int Settings_ShowBacklightTimer(void *controller);
int Settings_ToggleRecommendedVolumeLimit(void *controller, uint32_t argument);
int Settings_UpdateRadioItems(void);
int Sha1HwStream_Create(void **out_stream);
int Sha1HwStream_Finish(void *stream, uint8_t *digest);
int Sha1HwStream_Update(void *stream, const void *data, uint32_t bytes);
int Sha1Hw_Process(void *state, const void *data, uint32_t bytes);
uint8_t *Sha1_Digest(const void *data, uint32_t bytes, uint8_t *digest);
int Sha1_Final(uint8_t *digest, void *context);
int Sha1_Init(void *context);
int Sha1_Update(void *context, const void *data, uint32_t bytes);
void SilverGlobalController_HandleMikeyCenterDoubleClick(void *controller);
void SilverGlobalController_HandleMikeyCenterTripleClick(void *controller);
int SilverGlobalController_HandleNext(void *controller);
int SilverGlobalController_HandlePrevious(void *controller);
int SingleAppDataLoader_Run(void *task);
void *SlideTransition_Construct(void *memory, void *old_surface, void *new_surface, void *x, uint8_t overlay_is_old);
int SlideshowLCD_ShowPhoto(void *controller, int kind, const void *old_image, const void *new_image);
void *SlideshowModel_Get(void);
void SlideshowModel_OpenScreen(void *model, int from_question);
int Slideshow_PickTransition(void *controller);
int SmallFormat_Snprintf(char *out, uint32_t size, const char *format, ...);
int SmallFormat_Vsnprintf(char *out, uint32_t size, const char *format, void *arguments);
int SmallFormat_Vsprintf(char *out, const char *format, void *arguments);
int SmallFormat_Write(void (*write)(uint32_t character, void *context), void *context, uint32_t limit, const char *format, void *arguments);
int SocClock_Configure(uint32_t clock, uint32_t source, uint32_t divider);
uint32_t SocClock_GetMHz(uint32_t clock);
int SocClock_SetEnabled(uint32_t clock, uint32_t on);
void SocTimer_ClearHandler(uint32_t timer, uint32_t kind);
void SocTimer_HandleInterrupt(void);
uint32_t SocTimer_ReadCounter_thunk(void);
void SocTimer_SetHandler(uint32_t timer, uint32_t kind, void (*handler)(void));
void SocTimer_SetMilliseconds(uint32_t timer, uint32_t milliseconds);
void SocTimer_SetRate(uint32_t timer, uint32_t hertz);
void SocTimer_Start(uint32_t timer);
void SocTimer_Stop(uint32_t timer);
void *SongArtworkProvider_Create(uint32_t source_kind, uint32_t selector);
uint32_t SongArtworkProvider_GetArtworkId(void *provider, int index);
uint32_t SongArtworkProvider_GetCount(void *provider);
int SongList_DispatchAction(void *controller, const char *action, uint32_t argument);
int SongList_ViewAlbum(void *controller);
int SongList_ViewArtist(void *controller);
int SongRecord_CompareField(void *collation, void *left, void *right, uint64_t field_mask);
int SongRecord_CopyStrings(void *source, void *destination, uint32_t skip_empty);
void *SongRecord_CopyToTrackData(void *record, void *track_data);
void SongRecord_Destroy(void *record);
int SongRecord_EnsurePrivateExtension(void *record);
struct MediaEntry *SongRecord_FindEntryInList(void *record, struct MediaList *list);
int SongRecord_GetAlbumView(void *record, void **data, uint32_t *units);
int SongRecord_GetArtistView(void *record, void **data, uint32_t *units);
int SongRecord_GetCategoryView(void *record, void **data, uint32_t *units);
int SongRecord_GetCommentView(void *record, void **data, uint32_t *units);
int SongRecord_GetComposerView(void *record, void **data, uint32_t *units);
int SongRecord_GetDisplayArtistView(void *record, void **data, uint32_t *units);
int SongRecord_GetEQView(void *record, void **data, uint32_t *units);
int SongRecord_GetEpisodeNumberView(void *record, void **data, uint32_t *units);
int SongRecord_GetFullPath(const char *stored_path, uint16_t *out_counted);
int SongRecord_GetGenreView(void *record, void **data, uint32_t *units);
int SongRecord_GetGroupingView(void *record, void **data, uint32_t *units);
int SongRecord_GetKindView(void *record, void **data, uint32_t *units);
int SongRecord_GetSeriesNameView(void *record, void **data, uint32_t *units);
int SongRecord_GetTitleView(void *record, void **data, uint32_t *units);
int SongRecord_IsInList(void *record, struct MediaList *list);
int SongRecord_IsValid(const void *record);
void SongRecord_PostChanged(void *record, uint32_t unused, uint32_t mask_low, uint32_t mask_high);
int SongRecord_ReadAlbumUtf16(void *record, uint16_t *counted_out);
int SongRecord_ReadArtistUtf16(void *record, uint16_t *counted_out);
int SongRecord_ReadCategoryUtf16(void *record, uint16_t *counted_out);
int SongRecord_ReadCommentUtf16(void *record, uint16_t *counted_out);
int SongRecord_ReadComposerUtf16(void *record, uint16_t *counted_out);
int SongRecord_ReadEQUtf16(void *record, uint16_t *counted_out);
int SongRecord_ReadGenreUtf16(void *record, uint16_t *counted_out);
int SongRecord_ReadGroupingUtf16(void *record, uint16_t *counted_out);
int SongRecord_ReadKindUtf16(void *record, uint16_t *counted_out);
int SongRecord_ReadTitleUtf16(void *record, uint16_t *counted_out);
void SongRecord_ReleaseStrings(void *record);
int SongRecord_SetTitle(void *record, const uint16_t *name);
int SongRecord_StorePath(void *record, const char *path, int32_t bytes);
int SongRecord_UpdateDerivedDisplayArtist(void *record);
int SongText_CompareByWeight(uint32_t options, const uint16_t *left, uint32_t left_units, const uint16_t *right, uint32_t right_units, uint8_t *equal, int32_t *order);
int SongText_CompareUtf16(void *collation, const uint16_t *left, uint32_t left_units, const uint16_t *right, uint32_t right_units);
int SongText_CompareUtf16WithOptions(void *collation, const uint16_t *left, uint32_t left_units, const uint16_t *right, uint32_t right_units, uint32_t options);
int SongText_CompareWeights(const uint16_t *left, uint32_t left_units, const uint16_t *right, uint32_t right_units, const void *weights, uint32_t levels, uint32_t level);
uint32_t SongText_GetWeight(const void *weights, int character, uint32_t level);
void *Source_LoadDescriptors(uint32_t resource_id);
void *SpeakersMenu_Get(void);
void SpeakersMenu_HandleEvent(void *menu, void *event);
int SpeakersMenu_Hide(void *menu, void *event);
int SpeakersMenu_Show(void *menu, void *event);
int Speakers_CycleBacklight(void);
int Speakers_CycleLargeAlbumArt(void);
int Speakers_HandleAction(void *controller, const char *action, void *argument);
void *SpriteView_CreateFromDescriptor(void *owner, void *parent, void *event_target, const void *descriptor);
int SqliteDatabase_BindInt64(void *database, struct sqlite3_stmt *stmt, int index, int64_t value);
int SqliteDatabase_Close(void *database);
void *SqliteDatabase_Construct(void *database);
int SqliteDatabase_Finalize(void *database, struct sqlite3_stmt *stmt);
int SqliteDatabase_Open(void *database, int read_only);
int SqliteDatabase_Prepare(void *database, struct sqlite3_stmt **out, const char *sql);
int SqliteDatabase_Reset(void *database, struct sqlite3_stmt *stmt);
int SqliteDatabase_Run(void *database, struct sqlite3_stmt *stmt, void *row_reader);
int SqliteVfs_Access(struct sqlite3_vfs *vfs, const char *path, int flags);
int SqliteVfs_FullPathname(struct sqlite3_vfs *vfs, const char *path, int bytes, char *out);
int SqliteVfs_Open(struct sqlite3_vfs *vfs, const char *path, void *file, int flags, int *out_flags);
int Sqlite_BindBlob(struct sqlite3_stmt *stmt, int index, const void *data, int bytes, void (*destructor)(void *data));
int Sqlite_BindDouble(struct sqlite3_stmt *stmt, int index, double value);
int Sqlite_BindInt(struct sqlite3_stmt *stmt, int index, int value);
int Sqlite_BindInt64(struct sqlite3_stmt *stmt, int index, int64_t value);
int Sqlite_BindNull(struct sqlite3_stmt *stmt, int index);
int Sqlite_BindParameterCount(struct sqlite3_stmt *stmt);
int Sqlite_BindParameterIndex(struct sqlite3_stmt *stmt, const char *name);
int Sqlite_BindText(struct sqlite3_stmt *stmt, int index, const char *text, int bytes, void (*destructor)(void *data));
int Sqlite_BlobBytes(struct sqlite3_blob *blob);
int Sqlite_BlobClose(struct sqlite3_blob *blob);
int Sqlite_BlobOpen(struct sqlite3 *db, const char *database, const char *table, const char *column, int64_t rowid, int flags, struct sqlite3_blob **out);
int Sqlite_BlobRead(struct sqlite3_blob *blob, void *out, int bytes, int offset);
int Sqlite_BlobWrite(struct sqlite3_blob *blob, const void *data, int bytes, int offset);
int Sqlite_BusyHandler(struct sqlite3 *db, int (*handler)(void *arg, int count), void *arg);
int Sqlite_BusyTimeout(struct sqlite3 *db, int milliseconds);
int Sqlite_Changes(struct sqlite3 *db);
int Sqlite_ClearBindings(struct sqlite3_stmt *stmt);
int Sqlite_Close(struct sqlite3 *db);
const void *Sqlite_ColumnBlob(struct sqlite3_stmt *stmt, int column);
int Sqlite_ColumnBytes(struct sqlite3_stmt *stmt, int column);
int Sqlite_ColumnCount(struct sqlite3_stmt *stmt);
double Sqlite_ColumnDouble(struct sqlite3_stmt *stmt, int column);
int Sqlite_ColumnInt(struct sqlite3_stmt *stmt, int column);
int64_t Sqlite_ColumnInt64(struct sqlite3_stmt *stmt, int column);
const char *Sqlite_ColumnName(struct sqlite3_stmt *stmt, int column);
const unsigned char *Sqlite_ColumnText(struct sqlite3_stmt *stmt, int column);
int Sqlite_ColumnType(struct sqlite3_stmt *stmt, int column);
int Sqlite_CreateFunction(struct sqlite3 *db, const char *name, int args, int encoding, void *user, void (*function)(struct sqlite3_context *context, int count, struct Mem **values), void (*step)(struct sqlite3_context *context, int count, struct Mem **values), void (*final)(struct sqlite3_context *context));
struct sqlite3 *Sqlite_DbHandle(struct sqlite3_stmt *stmt);
int Sqlite_Errcode(struct sqlite3 *db);
const char *Sqlite_Errmsg(struct sqlite3 *db);
int Sqlite_Exec(struct sqlite3 *db, const char *sql, int (*callback)(void *arg, int columns, char **values, char **names), void *arg, char **error);
int Sqlite_Finalize(struct sqlite3_stmt *stmt);
void Sqlite_Free(void *data);
void Sqlite_FreeTable(char **table);
int Sqlite_GetAutocommit(struct sqlite3 *db);
int Sqlite_GetTable(struct sqlite3 *db, const char *sql, char ***table, int *rows, int *columns, char **error);
void Sqlite_Interrupt(struct sqlite3 *db);
int64_t Sqlite_LastInsertRowid(struct sqlite3 *db);
const char *Sqlite_Libversion(void);
int Sqlite_LibversionNumber(void);
void *Sqlite_Malloc(int bytes);
int64_t Sqlite_MemoryHighwater(int reset);
int64_t Sqlite_MemoryUsed(void);
char *Sqlite_Mprintf(const char *format, ...);
int Sqlite_Open(const char *path, struct sqlite3 **out);
int Sqlite_OpenV2(const char *path, struct sqlite3 **out, int flags, const char *vfs);
int Sqlite_Prepare(struct sqlite3 *db, const char *sql, int bytes, struct sqlite3_stmt **out, const char **tail);
int Sqlite_PrepareV2(struct sqlite3 *db, const char *sql, int bytes, struct sqlite3_stmt **out, const char **tail);
void Sqlite_ProgressHandler(struct sqlite3 *db, int steps, int (*handler)(void *arg), void *arg);
void *Sqlite_Realloc(void *data, int bytes);
int Sqlite_ReleaseMemory(int bytes);
int Sqlite_Reset(struct sqlite3_stmt *stmt);
void Sqlite_ResultDouble(struct sqlite3_context *context, double value);
void Sqlite_ResultInt(struct sqlite3_context *context, int value);
void Sqlite_ResultInt64(struct sqlite3_context *context, int64_t value);
void Sqlite_ResultNull(struct sqlite3_context *context);
void Sqlite_ResultText(struct sqlite3_context *context, const char *text, int bytes, void (*destructor)(void *data));
int Sqlite_Sleep(int milliseconds);
char *Sqlite_Snprintf(int bytes, char *out, const char *format, ...);
void Sqlite_SoftHeapLimit(int bytes);
int Sqlite_Step(struct sqlite3_stmt *stmt);
int Sqlite_Threadsafe(void);
int Sqlite_TotalChanges(struct sqlite3 *db);
void *Sqlite_Trace(struct sqlite3 *db, void (*callback)(void *arg, const char *sql), void *arg);
void *Sqlite_UserData(struct sqlite3_context *context);
int Sqlite_ValueInt(struct Mem *value);
const unsigned char *Sqlite_ValueText(struct Mem *value);
int Sqlite_ValueType(struct Mem *value);
struct sqlite3_vfs *Sqlite_VfsFind(const char *name);
int Sqlite_VfsRegister(struct sqlite3_vfs *vfs, int make_default);
int Sqlite_VfsUnregister(struct sqlite3_vfs *vfs);
void StarView_Draw(void *view, void *draw_argument, const int32_t *clip);
void StarView_InitOptionsFromDescriptor(const void *descriptor, void *options);
int StatusBarLock_GetBitmapProperty(void *model, uint32_t type, uint32_t property, void **out);
int StopwatchService_AllowDiskMode(void *service);
void StopwatchService_ClearAll(void *service);
void StopwatchService_DeleteSelected(void *service);
int StopwatchService_EndCurrent(void *service, int keep);
void *StopwatchService_Get(void);
void *StopwatchService_GetSelectedSession(void *service);
int StopwatchService_HandleTimer(void *service, void *event);
int StopwatchService_HasCurrent(const void *service);
void StopwatchService_Lap(void *service);
int StopwatchService_PrepareSleep(void *service, uint32_t *result);
void StopwatchService_Resume(void *service);
int StopwatchService_Save(void);
void StopwatchService_SelectSession(void *service, int index);
void StopwatchService_StartNew(void *service);
void StopwatchService_Stop(void *service);
int StopwatchService_SyncFile(void *service, int save);
uint32_t StopwatchSession_GetLap(void *session, int index);
void StopwatchSession_Update(void *session);
void *StopwatchSessions_Get(void *sessions, int index);
void StorageArbiter_Activate(void *arbiter, void *owner);
void *StorageArbiter_Get(void);
void StorageArbiter_Release(void *arbiter, void *client);
void StorageArbiter_Request(void *arbiter, void *client);
void StorageArbiter_SetOwner(void *arbiter, void *client);
int StreamBlockPool_CountFree(void *pool, int *out_count);
int StreamBlockPool_FreeChain(void *pool, uint32_t first, uint32_t stop, int *out_count);
int StreamBlockPool_GetBlock(void *pool, void **out_block, uint32_t index, uint32_t owner);
int StreamBlockPool_GetNext(void *pool, uint32_t index, uint32_t *out_next);
int StreamBlockPool_Take(void *pool, int count, int *out_taken, uint32_t *out_first, uint32_t *out_last, uint32_t owner);
int StreamCache_RunReadPass(void *state);
int StreamController_FetchFrame(void *controller, uint32_t stream_id, int track, uint32_t unused, uint32_t *out_bytes, void **out_data, uint32_t *out_start_ms, uint32_t *out_flags);
void *StreamController_Get(void);
int StreamController_ReleaseFrame(void *controller, uint32_t stream_id, int track);
int StreamController_Seek(void *controller, uint32_t unused, uint32_t position_ms);
void *StreamEngine_Get(void);
int StreamEngine_GetStreamInfo(void *holder, uint32_t id, void *info);
int StreamEngine_OpenStream(void *engine, const char *path, uint32_t *out_id, const void *params);
int StreamEngine_WakeReadTask(void *engine);
int StringCacheEntry_IsUsed(const void *entry);
int StringCache_AcquireReadAccess(void *cache);
void StringCache_Compact(void *cache, int force);
int StringCache_CopyCountedUtf16(void *cache, uint32_t token, uint16_t *counted_out);
int StringCache_CopyToken(void *source_cache, uint32_t token, void *destination_cache, uint32_t *out_token);
int StringCache_Destroy(void *cache);
int StringCache_FinalizeAll(void);
int StringCache_GetTokenView(void *cache, uint32_t token, void **data, uint32_t *bytes);
int StringCache_GetTokenViewWithPolicy(void *cache, uint32_t token, int unlocked, void **data, uint32_t *bytes);
uint32_t StringCache_GetUsedBytes(const void *cache);
int StringCache_Initialize(void *cache, uint32_t flags, const char *name);
int StringCache_Insert(void *cache, const void *data, uint32_t bytes, uint32_t *out_token);
int StringCache_IsValid(const void *cache);
int StringCache_PeekTokenView(void *cache, uint32_t token, void **data, uint32_t *bytes);
int StringCache_ReadToken(void *cache, uint32_t token, void *destination, uint32_t *bytes, uint32_t maximum_bytes);
int StringCache_ReleaseReadAccess(void *cache);
int StringCache_ReleaseToken(void *cache, uint32_t token);
int StringCache_ReplaceCountedUtf16(void *cache, const uint16_t *counted, uint32_t *token);
int StringCache_ReplaceToken(void *cache, const void *data, uint32_t bytes, uint32_t *token);
int StringCache_TrimData(void *cache);
void StringInputStream_Destroy(void *stream, uint32_t flags, void *storage);
void StringInputStream_Init(void *stream, void *string, uint32_t mode);
int String_CompareCString(const char *left, const char *right);
int String_CompareUtf8(const char *left, const char *right);
int String_CompareUtf8IgnoreCase(const char *left, const char *right);
int String_CompareUtf8IgnoreCaseBounded(const char *left, const char *right, int characters);
uint32_t String_ConvertCountedUtf16(const uint16_t *counted, char *out, uint32_t out_bytes);
void Surface_CopyRect(void *source, void *destination, const int32_t *source_rect, const int32_t *rect, const uint8_t *color, const uint8_t *background_color, uint32_t mode, const int32_t *clip, uint32_t alpha, const int32_t *fade_rect);
int Surface_DrawCharacters(void *surface, const char *text, int count, const uint32_t *font, uint32_t font_flags, const uint8_t *color, const uint8_t *background_color, uint32_t mode, int x, int y, const int32_t *clip, uint32_t unused, void *layout);
void Surface_DrawGlyph(uint32_t character, const uint32_t *font, void *state, uint32_t upper_case, void *surface, const uint8_t *color, const uint8_t *background_color, uint32_t mode, const int32_t *clip, int *pen_x, int *pen_y, uint32_t unused);
void Surface_DrawLine(void *surface, int x0, int y0, int x1, int y1, int width, const uint8_t *rgba, uint32_t mode, const int32_t *clip, int smooth);
void Surface_DrawSmoothLine(void *surface, int x0, int y0, int x1, int y1, int width, const uint8_t *rgba, uint32_t mode, const int32_t *clip);
int Surface_DrawUtf8(void *surface, const char *text, const uint32_t *font, uint32_t font_flags, const uint8_t *color, const uint8_t *background_color, uint32_t mode, int x, int y, const int32_t *clip);
void Surface_FillRect(void *surface, const int32_t *rect, const uint8_t *rgba, uint32_t mode, void *clip);
void Surface_FillRows(const void *fill);
void SysInfo_BuildExtendedXml(void *info);
void SysInfo_PopulateDeviceCapabilities(void *info);
void *SystemEvent_Construct(void *memory, uint32_t code, const void *data, uint32_t bytes);
void SystemInput_EmitEvent(void *input, uint32_t code, const void *data, uint32_t bytes, void *source_queue);
int SystemUI_HandleEvent(void *system, void *event);
void SystemUI_HandleHoldChange(void *system, int locked);
int System_Create(void **out_state);
void System_PrepareDiskMode(void *system);
void System_QueueTone(uint32_t hertz, uint32_t milliseconds);
void System_ReleaseVolumesForDiskMode(void);
void System_SaveAll(void *browser);
int TT_Load_Glyph(void *size, void *glyph, unsigned glyph_index, int load_flags);
int TVEpisodes_DispatchAction(void *controller, const char *action, uint32_t argument);
int TVOutSlideshowAsk_HandleSelect(void *controller, const void *event);
void TVOutSlideshow_Enter(void *controller);
void TVOutSlideshow_FinishFade(void *controller);
void TVOutSlideshow_Leave(void *controller);
void TVOut_ApplyPictureSettings(void *manager, uint32_t standard, uint32_t fit, uint32_t full_screen);
int TVOut_ConfigureWindow(void *display, uint32_t window, void *config);
void TVOut_DisableFieldInterrupt(void);
void TVOut_EnableFieldInterrupt(void);
void *TVOut_Get(void);
int TVOut_GetWindowPlanes(void *display, uint32_t window, uint32_t *planes);
void TVOut_OnFieldInterrupt(void);
void TVOut_ResetScaler(void);
void TVOut_ResetWindows(void *display);
int TVOut_SetBackgroundColor(void *display, uint32_t color);
int TVOut_SetConnection(void *display, uint32_t connection);
int TVOut_SetCopyLevel(void *display, uint8_t level);
int TVOut_SetPower(void *display, int on);
int TVOut_SetScan(void *display, uint32_t scan);
int TVOut_SetStandard(void *display, uint32_t standard);
int TVOut_SetVideoFit(void *display, uint32_t fit);
int TVOut_SetWideScreen(void *display, uint32_t wide);
int TVOut_SetWindowBlendMode(void *display, uint32_t window, uint32_t mode);
int TVOut_SetWindowEnable(void *display, uint32_t window, int enable);
int TVOut_SetWindowFormat(void *display, uint32_t format);
int TVOut_SetWindowPosition(void *display, uint32_t window, uint32_t x, uint32_t y);
int TVOut_SetWindowPriority(void *display, uint32_t window, uint32_t priority);
int TVOut_SetWindowRect(void *display, uint32_t window, uint32_t x, uint32_t y, uint32_t width, uint32_t height);
int TVOut_SetWindowSource(void *display, uint32_t window, const uint32_t *planes);
int TVOut_Start(void *display, uint8_t standard, uint8_t unused, uint8_t connection);
int TVOut_Stop(void *display);
void TVOut_WriteSignalling(void);
void TaskMessage_PostBegin(uint32_t client, uint32_t flag);
void TaskMessage_PostBeginFlagged(uint32_t client);
int TaskMessage_PostBeginIfPowered(uint32_t client);
void TaskMessage_PostEndAfter(uint32_t client, int milliseconds);
void TaskMessage_PostKind3(uint32_t client);
void TaskMessage_PostKind4(void);
void TaskMessage_PostKind5(void);
void TaskMessage_PostKind6(void);
void TemplateView_DrawClipped(void *view, void *draw_argument, const int32_t *clip);
int TemplateView_HandleInput(void *view, void *event);
int TemplateView_HandleWheel(void *view, void *wheel_event);
int TemplateView_ScrollParent(void *view, int delta);
void TemplateView_SetShown(void *view, int shown);
void *TextDecoder_Create(uint32_t encoding, void *source);
uint32_t TextEncoding_Choose(int prefer_mac, uint32_t type, uint32_t creator, uint32_t mark);
uint32_t TextEncoding_FromName(const struct NativeString *name);
uint32_t TextEncoding_GetDefault(void);
const char *TextEncoding_GetName(uint32_t encoding);
uint32_t TextEncoding_ReadMark(void *byte_stream);
int TextFilter_Read(void *filter, uint16_t *unit);
void *TextMenuRow_Initialize(void *row, int submenu);
void *TextSource_Create(void *byte_stream, uint32_t *mark);
void *TextView_CreateFromDescriptor(void *owner, void *parent, void *event_target, const void *descriptor);
void TextView_Draw(void *view, void *draw_argument, const int32_t *clip);
void TextView_DrawString(void *view, const char *text, void *argument);
const char *TextView_GetModelText(void *view);
void TextView_InitOptionsFromDescriptor(const void *descriptor, void *options, void *resources);
void TextView_LoadText(void *view);
void TextView_Refresh(void *view);
void TextView_SizeToText(void *view);
void TextView_UpdateCachedText(void *view);
int Text_CountCharacters(const char *text);
int Text_DrawLine(void *context, const char *text, int count, int width, uint32_t align, uint8_t unused, void *layout);
int Text_FitTruncated(void *surface, const char *text, const uint32_t *font, uint32_t font_flags, int width, const char *ellipsis, uint32_t mode, int *head_start, int *head_end, int *tail_start, int *tail_end);
int Text_FitWidth(void *surface, const char *text, int count, const uint32_t *font, uint32_t font_flags, int width, int *out_width, uint32_t unused);
int Text_MeasureCharacters(void *surface, const char *text, int count, const uint32_t *font, uint32_t font_flags, uint32_t unused);
uint32_t Text_ReadCharacter(const char **cursor);
void ThreadRecord_Destroy(void *record);
void *Thread_Create(void (*entry)(void *argument), uint32_t priority_class, uint32_t stack_bytes, void *argument, const char *name);
void *Thread_GetCurrentPthread(void);
void *Thread_GetCurrentRecord(void);
uint32_t Thread_PriorityForClass(uint32_t priority_class);
int Thread_RegisterName(uint32_t task, const char *name);
void Thread_SetContext(void *context);
void TimeManager_Arm(void *timer);
void TimeManager_Disarm(void *timer);
void TimeManager_FinishExpiry(void *timer);
void TimeManager_Unlink(void *timer);
void TimeZone_BuildSortedList(void);
uint32_t TimeZone_FindByCity(uint32_t city);
uint32_t TimeZone_FindSortedRow(uint32_t zone_id);
void TimeZone_FreeSortedList(void);
uint32_t TimeZone_GetCityName(uint32_t zone_id);
int TimeZone_GetOffsetMinutes(uint32_t zone_id);
const void *TimeZone_GetSortedRecord(uint32_t row);
int TimeZone_IsDSTActive(uint32_t zone_id);
void TimerEvent_Init(void *event, void *timer);
int Timer_IsRunning(void *timer);
void Timer_PostExpiry(void *timer);
void Timer_SetPeriod(void *timer, uint32_t milliseconds);
void Timer_Start(void *timer);
void Timer_Stop(void *timer);
void *TitleClock_Construct(void *memory, void *view);
int TitleClock_GetResource(void *clock, uint32_t type, uint32_t property, void **out);
int TitleClock_HandleEvent(void *clock, void *event);
int TitleClock_ObserveInput(void *clock, void *event);
void TitleClock_RefreshTime(void *clock);
void TitleClock_RestartTitleTimer(void *clock);
int TitleClock_SetModel(void *clock, void *model);
void TitleClock_ShowTime(void *clock);
void TitleClock_ShowTitle(void *clock);
void Tone_AddNote(void *tone, uint32_t hertz, uint32_t milliseconds);
void *Tone_InitFromFile(void *memory, const void *path);
void Tone_Play(void *tone);
void TopPlugTask_Run(void);
void TrackData_AcquireStringCaches(void *track_data);
int TrackData_BuildRecordIndex(void *track_data);
void TrackData_ClearImportIds(void *track_data);
void TrackData_ClearTrackIds(void *track_data);
int TrackData_Create(void *database, uint32_t kind, void **out_track_data);
void *TrackData_CreateFileRecord(void *track_data, void *path, uint32_t flags);
void TrackData_DestroyStorage(void *track_data);
void *TrackData_FindRecordByDbid(void *track_data, uint32_t unused, uint64_t dbid);
void *TrackData_FindRecordByGeniusId(void *track_data, uint32_t unused, uint64_t genius_id);
void *TrackData_FindRecordByTrackId(void *track_data, uint32_t track_id);
void *TrackData_FindSongByPath(void *track_data, uint32_t kind, const uint16_t *counted_path);
void TrackData_FreeRecordIndex(void *track_data);
int TrackData_GetRecordIndexByDbid(void *track_data, const void *record);
int TrackData_InitializeStorage(void *track_data);
int TrackData_IsValid(const void *track_data);
void TrackData_LinkRecord(void *record);
void TrackData_NotifyListsChanged(void *track_data);
void TrackData_ReleaseStringCaches(void *track_data);
uint32_t TrackData_SetChanged(void *track_data, uint32_t changed);
int TrainerScreen_HandleAction(void *controller, const char *action, void *argument);
void U32Vector_Append(void *vector, const uint32_t *value);
uint32_t U32Vector_Size(const void *vector);
void UART_EnableInterrupts(uint32_t port);
void UART_Init(uint32_t port);
void UART_ServiceInterrupts(uint32_t port, uint32_t *status);
void UART_SetClockGate(uint32_t port, int clear);
void UART_StartAutobaud(uint32_t port);
void UART_WaitTransmitterEmpty(void *context);
int UART_WriteBytes(void *context, uint32_t count, const uint8_t *bytes);
void *UIEventBinding_Destruct(void *binding);
void *UIEventMap_Assign(void *map, const void *source);
void *UIEventMap_Destruct(void *map);
void UIEventMap_EraseRange(void **result, void *map, void **first, void *const *last);
void *UIEventMap_GetOrInsert(void *map, const void *key);
void UIEventMap_InsertUnique(void *result, void *map, const void *row);
void UIEventMap_Merge(const void *source, void *map);
void UIEventMap_ReadStream(void *stream, void *map);
void UITask_Main(void);
void UI_AddFrameClient(void *client);
uint32_t UI_AddWindowMove(void *manager, void *animation, void *window, const int32_t *point, int unused);
void UI_AnimateInstanceIn(void *manager, void *instance, int entering, int control_slide, uint32_t old_kind, uint32_t new_kind);
void UI_AnimateInstanceOut(void *manager, void *instance, int entering, int control_slide, uint32_t old_kind, uint32_t new_kind);
void UI_AnimateListClips(void *manager, void *linked_view, void *view, uint32_t unused);
int UI_AnimateSharedInstance(void *manager, void *old_instance, void *new_instance, int entering, uint32_t old_kind, uint32_t new_kind, int notify);
int UI_AnimateViewEdge(void *manager, void *view, int from, int to, uint32_t edge, int delayed);
uint32_t UI_ApplyInstanceResources(void *manager, uint32_t screen_id, void *view, void *instance, uint32_t resource_type, int own_views);
void UI_ApplyLinkedViewResources(void *manager);
int UI_BuildFontGlyphs(void *preloader, uint32_t kind, int incremental);
void UI_CallFrameClients(int after);
void UI_ClearLayoutEventTables(void *layout);
void UI_CompositeRoots(void);
void *UI_ConstructLayout(void *layout, uint32_t layout_id, uint8_t kind, const void *screen_list_record);
void *UI_ConstructScreenDefinition(void *definition, uint32_t screen_id, int load_layouts);
void *UI_CreateScreenController(void *registry, uint32_t screen_id, uint32_t layout_id, uint32_t transition);
void *UI_CreateTemplateFromResource(void *context, void *owner, void *event_target, const void *options, uint32_t view_id, uint32_t argument);
void *UI_CreateTransitionAnimation(void *manager, void *view, void *window, uint32_t duration_ms, uint32_t delay_ms, int ease_out);
void UI_DisplayPreparedLayout(void *manager, void *layout);
int UI_DrawStatsBar(uint16_t *pixels, uint32_t stride);
int UI_EmitControllerEvent(void *controller, void *event_name);
void *UI_FindServiceById(uint32_t service_id);
void *UI_FindTemplateView(void *owner, uint32_t template_id);
void UI_FinishRunningAnimations(void *manager);
void UI_FinishTransition(void *manager, uint32_t serial);
void UI_FlashRow(int row);
void *UI_GetCompositorLayer(void *layers, uint32_t index);
void *UI_GetControllerRegistry(void);
void *UI_GetFirstChildList(void *container);
void *UI_GetLayoutEventTable(void *layout);
void *UI_GetLayoutManager(void);
void *UI_GetResourceBank(void);
void *UI_GetResourceService(void);
void *UI_GetRootController(void);
void *UI_GetRootOwner(void);
void *UI_GetRootView(void);
void *UI_GetScreenState(void *manager, uint32_t screen_id, uint32_t key, int create);
void *UI_GetSelectionModel(void);
void UI_HideInstanceView(void *manager, void *view, int after_slides);
void UI_InitGL(void *arg);
void UI_InitializeEventTimer(void *controller, void *timer, uint32_t argument, void *event_queue);
int UI_InstanceEnterStyle(void *manager, void *instance, int control_slide, int other_kind);
int UI_InstanceLeaveStyle(void *manager, void *instance, int control_slide, int other_kind);
uint32_t UI_IsListSliding(void *manager);
void UI_LoadLayoutEventTables(void *layout);
void UI_LoadLayoutInstances(void *layout);
void UI_LoadScreenLayouts(void *definition);
void UI_PostEventKind(uint32_t kind);
void UI_PostRootEvent(void *event);
void UI_PostSystemEvent(uint32_t code);
void UI_PreloadScreenDefinitionGlyphs(void *preloader, uint32_t screen);
int UI_ProcessMessage(int wait, uint8_t *out_quit);
void UI_RegisterBuiltinViewFactories(void);
void UI_RegisterControllerFactories(void *registry, const char *name, void *ordinary_factory, void *resource_factory);
void UI_RegisterService(void *service, uint32_t service_id);
void UI_RegisterViewFactory(uint32_t view_type, void *create);
void UI_RemoveFrameClient(void *client);
void UI_RemovePendingAnimation(void *manager, uint32_t animation_id);
void *UI_ResolveTemplateView(void *manager, uint32_t template_id, uint8_t *out_from_root);
void UI_RestoreScreenState(void *manager, uint32_t screen_id, uint32_t key);
void UI_RunAnimationEndAction(uint32_t animation_id);
void UI_RunMessageLoop(void);
void UI_SaveScreenState(void *manager, uint32_t screen_id, uint32_t key);
void UI_SendEventKind(uint32_t kind);
void UI_SendSystemEvent(uint32_t code);
void UI_SetResourceBank(void *bank);
void UI_SetRootEventHandler(void *root, uint32_t kind, void *handler);
void UI_SetScreenState(void *manager, uint32_t screen_id, uint32_t state0, uint32_t state1, uint32_t state2, uint32_t state3);
void UI_SetScreenStateIndex(void *manager, uint32_t index);
void UI_SetSlideMemoryWindow(void *manager, int enable);
void UI_ShowContextMenuItems(void *controller, void *items);
void UI_ShowInstanceView(void *manager, void *view, int after_slides);
void UI_SlideChildrenIn(void *manager, void *view, int from_left);
void UI_SlideChildrenOut(void *manager, void *view, int to_left);
void UI_SlideLayerIn(void *manager, void *view, uint32_t layer, int from_left, int own_layer);
void UI_SlideLayerOut(void *manager, void *view, uint32_t layer, int to_left, int own_layer, int ease_in);
void UI_SlideScreens(void *manager, int foreground, int entering);
void UI_SlideStatusBarChildren(void *manager, void *view, int from_above, int by_height);
void UI_SlideStatusBarChildrenOut(void *manager, void *view, int upward);
void UI_StartPendingAnimations(void *manager);
void UI_TransitionToLayout(void *manager, void *old_layout, void *new_layout, int entering, uint32_t transition);
void **UIntPointerMap_GetOrInsert(void *map, const uint32_t *key);
int USBAudioStream_Activate(void *stream, uint32_t high_speed);
void USBAudioStream_FillPackets(void *packets);
int USBAudioStream_HandleControlWrite(void *stream, const uint8_t *setup, uint32_t length);
int USBAudioStream_HandleSetInterface(void *stream, const uint8_t *setup);
int USBAudioStream_Start(void);
int USBAudioStream_Stop(void);
void USBAudioTask_Run(void);
void USBController_AbortTransfer(void *controller, uint32_t endpoint);
void USBController_ApplyTestMode(void *controller);
int USBController_AreBothLinesHigh(void);
void USBController_DeactivateEndpoint(void *controller, uint32_t endpoint);
void USBController_DisconnectAndReset(void *controller, uint8_t *out_lines_low);
void USBController_FlushTxFifo(uint32_t fifo, int phase);
uint32_t USBController_GetFrameNumber(void);
void USBController_HandleInterrupt(void);
void *USBController_Init(void *controller);
int USBController_IsEndpointStalled(void *controller, uint32_t endpoint);
int USBController_IsHighSpeed(void);
int USBController_IsSessionValid(void *controller);
int USBController_IsSuspended(void);
uint32_t USBController_PickTxFifo(void *controller, uint32_t endpoint, uint32_t type);
int USBController_QueueIsoPackets(void *controller, uint32_t endpoint, void *packets, uint32_t count, int last);
int USBController_RequestTestMode(void *controller, uint32_t selector);
void USBController_ResetDataToggles(void);
void USBController_SetAddress(void *controller, uint32_t address, int apply);
void USBController_SetEndpointStall(void *controller, uint32_t endpoint, int stall);
void USBController_Shutdown(void *controller);
int USBController_Start(void *controller);
int USBController_StartNextIsoPacket(void);
void USBController_StartPhyClock(void);
int USBController_StartTransfer(void *controller, uint32_t endpoint, void *buffer, uint32_t length);
void USBController_StopInEndpoint(uint32_t endpoint);
void USBController_StopPhyClock(void);
int USBController_TakeReset(void *controller);
int USBController_TakeSetupPacket(void *controller, uint8_t *out_setup);
int USBController_WaitEvent(void *controller, uint32_t timeout);
void *USBDeviceTask_Create(void *task);
int USBDeviceTask_IsPowered(void *task);
int USBDeviceTask_RequestStop(void *task);
int USBDeviceTask_SetState(void *task, uint8_t state);
int USBDeviceTask_Start(void *task);
uint32_t USBHIDTransport_SendFramedBytes(void *transport, const uint8_t *data, uint32_t byte_count, int transfer_mode);
int USBHID_Activate(void *hid, uint32_t high_speed);
int USBHID_CheckLinkControl(void *hid, uint32_t link_control);
void USBHID_Deactivate(void *hid);
void USBHID_FreeBuffers(void *hid);
int USBHID_HandleControlWrite(void *hid, const uint8_t *setup, uint32_t length);
void *USBHID_Init(void *hid);
int USBHID_ReceiveReport(void *hid, const uint8_t *report, uint32_t length);
void USBHID_ResumeReceive(void *hid, int resume);
uint32_t USBHID_SendFramedBytes(void *hid, const uint8_t *data, uint32_t byte_count, int transfer_mode);
int USBMSC_ProcessCommandBlockWrapper(void *msc, uint8_t *cbw);
uint32_t USBMSC_Receive(void *msc, void *buffer, uint32_t bytes);
uint32_t USBMSC_Send(void *msc, const void *buffer, uint32_t bytes);
uint32_t USBPhy_IsSessionValid(void);
void USBPhy_PowerDown(void);
void USBPhy_PowerUp(void);
void USBPhy_SetMode(int mode);
uint16_t USBReportMap_FindInReport(void *map, uint32_t bytes, uint32_t *out_size);
uint32_t USBReportMap_GetLargestReport(void *map, int in);
void USBReportMap_SetSpeed(void *map, uint32_t high_speed);
void *USBRoleClient_Init(void *client, uint8_t role);
int USBRoleManager_Enter(void *manager, uint32_t role);
void *USBRoleManager_Get(void);
uint8_t USBRoleManager_GetRole(void *manager);
void *USBRoleManager_Init(void *manager);
int USBRoleManager_Leave(void *manager, uint32_t role);
int USBRoleManager_Register(void *manager, void *client);
void USB_AbortEndpoint(void *usb, uint32_t endpoint);
void *USB_BuildConfigurationDescriptor(void *usb, uint32_t *inout_length, int other_speed, uint32_t index);
int USB_ConfigureEndpoint(void *usb, uint32_t endpoint, uint32_t type, uint32_t max_packet, uint32_t unknown4, uint32_t unknown5);
void USB_DeactivateConfiguration(void *usb);
void *USB_DispatchControlRead(void *usb, uint32_t *inout_length);
int USB_DispatchNoDataRequest(void *usb);
void USB_EnableEndpoint(void *usb, uint32_t endpoint);
int USB_FindEndpointSlot(void *usb, uint32_t endpoint);
void *USB_FindInterfaceByEndpoint(void *usb, uint32_t endpoint);
void *USB_GetControlWriteBuffer(void *usb, uint32_t length);
int USB_HandleAppleVendorCommand(void *usb, uint32_t setup0, uint32_t setup1);
void *USB_HandleGetDescriptor(void *usb, uint32_t *inout_length);
void USB_HandleSetupPacket(void *usb);
void *USB_HandleStandardDeviceRead(void *usb, uint32_t *inout_length);
void *USB_HandleVendorDeviceRead(void *usb, uint32_t *inout_length);
void *USB_InitDevice(void *usb, void *mass_storage, void *controller);
int USB_IsAccessoryMode(void);
int USB_QueueIsoPackets(void *usb, uint32_t endpoint, uint32_t count, void *packets);
uint32_t USB_ReadLineState(void);
void USB_ReleaseEndpoint(void *usb, uint32_t endpoint);
int USB_RequestStop(void *usb);
int USB_SelectConfigurationOrder(void *usb, uint32_t mode);
void USB_SetClocks(int on);
int USB_SetEndpointStall(void *usb, uint32_t endpoint, int stall);
void USB_SetHostCurrent(void *usb, uint32_t milliamps);
void USB_StartControlTransfer(void *usb, uint32_t endpoint, void *buffer, uint32_t length);
int USB_SubmitInTransfer(void *usb, uint32_t endpoint, void *data, uint32_t bytes, uint32_t *out_sent, int no_wait);
int USB_SubmitOutTransfer(void *usb, uint32_t endpoint, void *data, uint32_t bytes, uint32_t *out_received, int no_wait);
int USB_SubmitTransfer(void *usb, uint32_t endpoint, void *data, uint32_t bytes, uint32_t *out_sent, int no_wait);
int USB_WaitTransfer(void *usb, uint32_t slot, uint32_t *out_residual);
void Unicode_ComposeCounted(uint16_t *counted);
uint32_t Unicode_ComposePair(uint32_t base, uint32_t mark);
int Unicode_ComposeUtf16(const uint16_t *text, int units, uint16_t *out);
uint32_t Unicode_ToUpperLatin1(uint32_t character);
uint8_t UsbPower_DetectCharger(void);
int UsbPower_GetCurrentLevel(void);
void UsbPower_ReduceForSleep(void);
void UsbPower_RestoreAfterSleep(void);
void UsbPower_SetCurrentLevel(int level);
void Utf16Array_Append(void *array, uint32_t unit);
const uint16_t *Utf16Array_GetData(void *array);
void *Utf16Array_Init(void *array);
uint32_t Utf8_CopyBounded(char *out, const char *text, uint32_t out_bytes);
uint32_t Utf8_CountCharacters(const char *text);
int Utf8_FromUtf16(char *out, const uint16_t *text, int units);
uint32_t Utf8_GetCharacterBytes(uint32_t character);
int Utf8_IsValid(const char *text);
int Utf8_IsValidBytes(const char *text, int bytes);
uint32_t Utf8_ReadNext(const char **cursor);
uint32_t Utf8_ReadPrevious(const char **cursor);
int Utf8_ToUtf16Bounded(uint16_t *out, const char *text, int max_units);
void Utf8_Write(char **cursor, uint32_t character);
void VideoCodec_Reset(void);
void VideoCodec_StartUnit(uint32_t unit, uint32_t command);
void *VideoHeap_Allocate(void *heap, uint32_t bytes, uint32_t alignment, uint32_t uncached);
void *VideoHeap_Create(uint32_t bytes, const char *name);
void *VideoHeap_Destruct(void *heap);
void VideoHeap_Free(void *allocation, void *heap);
void *VideoPicturePool_Destruct(void *pool);
void VideoPicturePool_Return(void *pool, void *picture);
void *VideoPicturePool_Take(void *pool);
void VideoPicture_AddReference(void *picture);
void VideoPicture_Release(void *picture);
int VideoPlaylistsController_Activate(void *controller, int entering);
void VideoSession_Close(void *video);
void *VideoSession_Construct(void *video);
int VideoSession_Open(void *video, const void *info);
int VideoSession_Start(void *video);
int VideoSession_Stop(void *video);
int VideosMenu_DispatchAction(void *controller, const char *action, uint32_t argument);
void View_AttachWindow(void *view, void *window);
void View_BindGraphicsContext(void *view, void *context);
void View_BindGraphicsContextToBounds(void *view, void *context);
void View_CenterInParent(void *view);
void *View_Construct(void *view, void *model, void *parent, void *event_target, const void *options);
void View_CreateWindow(void *view, uint32_t format, void *bitmap, uint32_t argument);
void View_DecodeEdgeConstraint(const int32_t *descriptor_edge, int32_t *constraint);
void View_DeleteWindow(void *view);
void View_DetachWindow(void *view);
void View_Draw(void *view, void *draw_argument, const int32_t *clip);
void View_DrawBackgroundAndBorder(void *view);
void View_DrawClipped(void *view, void *draw_argument, const int32_t *clip);
void View_DrawFrame(void *view);
void *View_FindViewById(void *view, uint32_t id);
int View_GetFrameWidth(void *view);
void View_GetLocalBounds(void *view, int32_t *rect);
void View_GetLocalContentRect(void *view, int32_t *rect);
void *View_GetWindow(void *view);
void View_GetWindowBounds(void *view, int32_t *rect);
int View_HandleModelNotification(void *view, void *event);
int View_HeightFollowsContent(void *view);
void View_InitOptionsFromDescriptor(const void *descriptor, void *options);
void View_InvalidateBounds(void *view);
void View_InvalidateBounds_direct(void *view);
void View_InvalidateRect(void *view, const int32_t *rect);
int View_IsVisible(void *view);
void View_Offset(void *view, int dx, int dy);
void View_OffsetBounds(void *view, int dx, int dy, int adjust_offsets);
void View_OffsetChildren(void *view, int dx, int dy);
void View_Reload(void *view);
void View_ReloadTree(void *view);
void View_RequestLayout(void *view);
void View_ResolveBounds(void *view, int32_t *bounds);
void View_ScrollBy(void *view, int dx, int dy, int redraw, void *child);
void View_ScrollChildren(void *view, int dx, int dy, int redraw, void *child);
void View_SetBounds(void *view, const int32_t *rect, int invalidate);
void View_SetEdgeConstraints(void *view, const int32_t *constraints, int relayout);
void View_SetEnabled(void *view, int enabled);
void View_SetHeight(void *view, int height);
void View_SetModel(void *view, void *model);
void View_SetShown(void *view, int shown);
void View_SetWidth(void *view, int width);
void View_UpdatePendingBounds(void *view);
int View_WidthFollowsContent(void *view);
void *VoiceDictionary_Create(void *loader);
int VoiceDictionary_GetPhrase(void *dictionary, uint32_t id, void *out);
int VoiceDictionary_LoadClip(void *dictionary, void *clip);
void VoiceDictionary_LoadNextClip(void *dictionary, int stop);
int VoiceDictionary_ReadClip(void *dictionary, uint32_t path_id, void *path, int volume, int waiting);
void VoiceDictionary_Release(void *dictionary);
int VoiceMemosController_HandleAction(void *controller, const char *action, uint32_t event);
int VoiceMemosController_HandleEvent(void *controller, void *event);
int VoiceMemosController_StartOnShown(void *controller);
int VoiceMemosMainMenu_HandleAction(void *controller, const char *action, uint32_t event);
int VoiceMemosMainMenu_StartRecording(void *controller);
int VoiceMemosMenu_HandleAction(void *controller, const char *action, uint32_t event);
int VoiceMemosMenu_Resume(void *controller);
int VoiceMemosMenu_ResumeNow(void *controller);
int VoiceMemos_AddRecording(void *browser, void *path, const uint16_t *name, uint32_t length_ms);
int VoiceMemos_DiscardRecording(void *memos);
int VoiceMemos_FinishRecording(void *memos, int last);
void *VoiceMemos_Get(void);
uint32_t VoiceMemos_GetRecordingCount(void *memos);
int VoiceMemos_GetState(void *memos);
int VoiceMemos_HasMicrophone(void *memos);
int VoiceMemos_PrepareRecording(void *memos, uint32_t first);
void VoiceMemos_RefreshElapsed(void *memos);
void VoiceMemos_ResetElapsed(void *memos);
void VoiceMemos_ToggleQuality(void *memos);
void VoiceMemos_ToggleRecording(void *memos);
int VoicePromptPlayer_AddClip(void *sound, void *iterator, uint32_t pause_ms);
void *VoicePromptPlayer_Destroy(void *player);
int VoicePromptPlayer_Play(void *player, void *phrases);
int VoicePromptPlayer_ReportEnd(void *sound);
int VoicePromptPlayer_Stop(void *sound);
void *VoicePrompts_Get(void);
void *VoicePrompts_GetFolder(int volume, void *folder);
void VoicePrompts_GetTypeName(uint32_t type, void *name);
int VoicePrompts_HandleEvent(void *prompts, void *event);
int VoicePrompts_LoadVoice(void *prompts, void *request, void *recipient, int post_result, void **out_player);
void VoicePrompts_PlayRequest(void *prompts);
int VoicePrompts_Post(void *recipient, uint32_t code, void *data);
int VoicePrompts_Start(void);
void Voice_PauseRecording(void);
void Voice_ResumeRecording(void);
void Voice_StartRecording(const char *path, uint32_t channels, uint32_t rate, uint32_t bits, uint32_t headset, uint32_t continues);
void Voice_StopRecording(int keep_input);
void *VolumeAccess_Destroy(void *access);
void *VolumeAccess_Init(void *access, uint32_t index);
void VolumePolicy_AcknowledgeWarning(void *volume);
void VolumePolicy_ClearWarningAcknowledgment(void *volume);
uint32_t VolumePolicy_GetWarningThreshold(void);
void VolumePolicy_Save(void *volume);
void VolumePolicy_SaveWarning(void *volume);
void Volume_Apply(void *volume, uint32_t level, int notify);
void *Volume_Get(void);
uint32_t Volume_GetLimit(void *volume);
uint32_t Volume_GetRegionalCeiling(void *volume);
void Volume_LoadPreferences(void *volume);
void Volume_SetLimit(void *volume, uint32_t limit);
uint32_t WAVParser_BytesToMs(void *parser, uint32_t bytes);
int WAVParser_Close(void *parser);
void *WAVParser_Construct(void *parser);
void WAVParser_Delete(void *parser);
void *WAVParser_Destroy(void *parser);
int WAVParser_GetInfo(void *parser, void *out_info);
int WAVParser_Open(void *parser, const char *path);
int WAVParser_ParseHeader(void *parser);
int WAVParser_ReadChunks(void *parser, void *data, uint32_t bytes, uint32_t chunks);
int WAVParser_ReadSamples(void *parser, void *block, uint32_t bytes, uint32_t flag, const uint8_t *stop, uint32_t first);
int WAVParser_SeekToTime(void *parser, uint32_t position_ms);
int WakeAlarm_Clear(uint32_t slot);
int WakeAlarm_FindEarliest(void);
int WakeAlarm_IsDue(void);
int WakeAlarm_ProgramEarliest(void);
int WakeAlarm_Set(uint32_t kind, const void *date);
void WakeAlarm_SetSleepTimeout(uint32_t minutes);
int WakeAlarm_SetSlot(uint32_t slot, const void *record);
int WavWriter_Close(void *writer);
void WavWriter_Construct(void *writer);
int WavWriter_Open(void *writer, const char *path, uint32_t channels, uint32_t rate, uint32_t bits);
int WavWriter_UpdateHeader(void *writer);
int WavWriter_Write(void *writer, const void *pcm, uint32_t *bytes, int update_header);
int WheelAccumulator_AccumulateMotion(void *state, int motion, uint32_t speed);
int WheelAccumulator_ConsumeMotion(void *state, int motion, uint32_t speed);
void *WheelAccumulator_Init(void *state, int threshold, uint8_t accelerate, uint32_t interval);
int WheelAccumulator_IsFastTurn(void *state, uint32_t speed);
int WheelAccumulator_IsSlowTurn(void *state, uint32_t speed);
void WheelAccumulator_Reset(void *accumulator);
void WheelAccumulator_SetMaxMultiplier(void *state, int max_multiplier);
void WheelAccumulator_SetThreshold(void *state, int threshold);
void WheelEvent_DecodeMotion(void *event);
uint32_t WheelEvent_GetSpeed(void *event);
uint32_t WheelEvent_IsTouched(void *event);
int WheelInput_QuantizeMotion(uint32_t motion, int threshold);
uint32_t WheelSpeed_GetMean(void);
void WheelSpeed_RecordStep(void);
int Wheel_DispatchButtonChanges(int force_center);
int Wheel_InitController(void);
uint32_t Wheel_Query(uint32_t command);
uint32_t Wheel_ReadButtons(void);
void Wheel_SendCommand(uint32_t command);
uint32_t Wheel_SetPowerState(uint32_t state);
void WindowManager_DrawDebugText(void);
void WindowManager_PrintDebugText(const char *format, ...);
void WindowManager_SetDebugText(const char *text);
void Window_ApplyDisplayLayer(void *window, uint32_t argument);
void Window_AttachToLayer(void *window, uint32_t compositor_layer, uint32_t argument);
void *Window_Construct(void *window, void *display, void *view, uint32_t format, uint32_t argument, uint8_t composited);
void *Window_ConstructForBitmap(void *window, void *display, void *bitmap, uint8_t composited);
void *Window_ConstructWithBitmap(void *window, void *display, void *bitmap, void *view, uint8_t composited);
void Window_CreateBackBitmap(void *window);
void Window_CreateBitmap(void *window);
void *Window_CreateBitmapSurface(void *window, void *bitmap);
void *Window_Destroy(void *window);
void Window_InvalidateRect(void *window, const int32_t *rect);
void Window_Present(void *window, void *target);
void Window_Redraw(void *window, const int32_t *rect);
void Window_RedrawAndHold(void *window);
void Window_SetHidden(void *window, int hidden);
void Window_SetOrigin(void *window, const int32_t *point);
void Window_SwapBuffers(void *window);
int Window_TakeDirtyRect(void *window, int32_t *out_rect);
void *WipeTransition_Construct(void *memory, void *old_surface, void *new_surface, void *x);
void WordArray_Destroy(void *array);
void *WordArray_Init(void *array);
void *WordArray_InitCopy(void *array, const void *source);
uint32_t Word_BitLength(uint32_t value);
void *WorldClockArray_Get(void *array, int index);
void WorldClockService_Add(void *service, uint32_t zone_id);
void *WorldClockService_Get(void);
int WorldClockService_GetSelectedIndex(const void *service);
void WorldClockService_PushTriggeredAlarm(void *service);
void WorldClockService_Remove(void *service, int index);
int WorldClockService_SaveChanges(void *service);
void WorldClockService_Select(void *service, int index);
void WorldClockService_SetPreviewZone(void *service, uint32_t zone_id);
void WorldClockService_SetSelectedZone(void *service, uint32_t zone_id);
int WorldClockService_SyncFile(void *service, int save);
void *WorldClock_Init(void *clock, uint32_t zone_id);
int WorldClock_IsDSTActive(const void *clock);
void WorldClock_SetZone(void *clock, uint32_t zone_id);
int XmlDocument_LoadFile(void *node, struct NativePath *path, uint32_t volume);
void *XmlFileStream_Construct(void *stream);
int XmlFileStream_Open(void *stream, void *path, int volume);
void *XmlNode_Construct(void *node);
void XmlNode_Destroy(void *node);
uint32_t XmlNode_GetChildCount(void *node);
void Yuv420_Scale(const void *scale);
void Yuv420_ToBgra8888(int width, int height, const uint8_t *y, const uint8_t *cb, const uint8_t *cr, void *pixels);
void Yuv420_ToRgb565(int width, int height, const uint8_t *y, const uint8_t *cb, const uint8_t *cr, void *pixels);
uint32_t Zlib_Adler32(uint32_t adler, const uint8_t *data, uint32_t bytes);
uint32_t Zlib_Crc32(uint32_t crc, const uint8_t *data, uint32_t bytes);
int Zlib_Inflate(struct z_stream_s *stream, int flush);
int Zlib_InflateEnd(struct z_stream_s *stream);
int Zlib_InflateInit(struct z_stream_s *stream, const char *version, int stream_bytes);
int Zlib_InflateInit2(struct z_stream_s *stream, int window_bits, const char *version, int stream_bytes);
int Zlib_InflateReset(struct z_stream_s *stream);
uint32_t eglBindTexImage(void *display, void *surface, int32_t buffer);
uint32_t eglChooseConfig(void *display, const int32_t *attrib_list, void **configs, int32_t config_size, int32_t *num_config);
uint32_t eglCopyBuffers(void *display, void *surface, void *target);
void *eglCreateContext(void *display, void *config, void *share_context, const int32_t *attrib_list);
void *eglCreatePbufferSurface(void *display, void *config, const int32_t *attrib_list);
void *eglCreatePixmapSurface(void *display, void *config, const struct EGLNativeWindow *pixmap, const int32_t *attrib_list);
void *eglCreateWindowSurface(void *display, void *config, const struct EGLNativeWindow *window, const int32_t *attrib_list);
uint32_t eglDestroyContext(void *display, void *context);
uint32_t eglDestroySurface(void *display, void *surface);
uint32_t eglGetConfigAttrib(void *display, void *config, int32_t attribute, int32_t *value);
uint32_t eglGetConfigs(void *display, void **configs, int32_t config_size, int32_t *num_config);
void *eglGetCurrentContext(void);
void *eglGetCurrentDisplay(void);
void *eglGetCurrentSurface(int32_t readdraw);
void *eglGetDisplay(void *display_id);
uint32_t eglGetError(void);
uint32_t eglInitialize(void *display, int32_t *major, int32_t *minor);
uint32_t eglMakeCurrent(void *display, void *draw, void *read, void *context);
uint32_t eglQueryContext(void *display, void *context, int32_t attribute, int32_t *value);
const char *eglQueryString(void *display, int32_t name);
uint32_t eglQuerySurface(void *display, void *surface, int32_t attribute, int32_t *value);
uint32_t eglReleaseTexImage(void *display, void *surface, int32_t buffer);
uint32_t eglSaveSurfaceHM(void *surface);
uint32_t eglSurfaceAttrib(void *display, void *surface, int32_t attribute, int32_t value);
uint32_t eglSwapBuffers(void *display, void *surface);
uint32_t eglSwapInterval(void *display, int32_t interval);
uint32_t eglTerminate(void *display);
uint32_t eglWaitGL(void);
uint32_t eglWaitNative(int32_t engine);
int ft_input_stream_new(void *library, const void *args, void **astream);
void ft_mem_free(void *memory, const void *block);
void *ft_mem_qalloc(void *memory, long size, int *p_error);
int ft_smooth_init(void *renderer);
int ft_smooth_render(void *renderer, void *slot, int mode, const long *origin);
int ft_smooth_render_generic(void *renderer, void *slot, int mode, const long *origin, int required_mode, int hmul, int vmul);
void glActiveTexture(uint32_t texture);
void glAlphaFunc(uint32_t func, float ref);
void glAlphaFuncx(uint32_t func, int32_t ref);
void glBindBuffer(uint32_t target, uint32_t buffer);
void glBindTexture(uint32_t target, uint32_t texture);
void glBlendFunc(uint32_t sfactor, uint32_t dfactor);
void glBufferData(uint32_t target, int32_t size, const void *data, uint32_t usage);
void glBufferSubData(uint32_t target, int32_t offset, int32_t size, const void *data);
void glClear(uint32_t mask);
void glClearColor(float red, float green, float blue, float alpha);
void glClearColorx(int32_t red, int32_t green, int32_t blue, int32_t alpha);
void glClearDepthf(float depth);
void glClearDepthx(int32_t depth);
void glClearStencil(int32_t s);
void glClientActiveTexture(uint32_t texture);
void glClipPlanef(uint32_t plane, const float *equation);
void glClipPlanex(uint32_t plane, const int32_t *equation);
void glColor4f(float red, float green, float blue, float alpha);
void glColor4x(int32_t red, int32_t green, int32_t blue, int32_t alpha);
void glColorMask(uint8_t red, uint8_t green, uint8_t blue, uint8_t alpha);
void glColorPointer(int32_t size, uint32_t type, int32_t stride, const void *pointer);
void glCompressedTexImage2D(uint32_t target, int32_t level, uint32_t internalformat, int32_t width, int32_t height, int32_t border, int32_t image_size, const void *data);
void glCompressedTexSubImage2D(uint32_t target, int32_t level, int32_t xoffset, int32_t yoffset, int32_t width, int32_t height, uint32_t format, int32_t image_size, const void *data);
void glCopyTexImage2D(uint32_t target, int32_t level, uint32_t internalformat, int32_t x, int32_t y, int32_t width, int32_t height, int32_t border);
void glCopyTexSubImage2D(uint32_t target, int32_t level, int32_t xoffset, int32_t yoffset, int32_t x, int32_t y, int32_t width, int32_t height);
void glCullFace(uint32_t mode);
void glDeleteBuffers(int32_t n, const uint32_t *buffers);
void glDeleteTextures(int32_t n, const uint32_t *textures);
void glDepthFunc(uint32_t func);
void glDepthMask(uint8_t flag);
void glDepthRangef(float near, float far);
void glDepthRangex(int32_t near, int32_t far);
void glDisable(uint32_t cap);
void glDisableClientState(uint32_t array);
void glDrawArrays(uint32_t mode, int32_t first, int32_t count);
void glDrawElements(uint32_t mode, int32_t count, uint32_t type, const void *indices);
void glEnable(uint32_t cap);
void glEnableClientState(uint32_t array);
void glFinish(void);
void glFlush(void);
void glFogf(uint32_t pname, float param);
void glFogfv(uint32_t pname, const float *params);
void glFogx(uint32_t pname, int32_t param);
void glFogxv(uint32_t pname, const int32_t *params);
void glFrontFace(uint32_t mode);
void glFrustumf(float left, float right, float bottom, float top, float near, float far);
void glFrustumx(int32_t left, int32_t right, int32_t bottom, int32_t top, int32_t near, int32_t far);
void glGenBuffers(int32_t n, uint32_t *buffers);
void glGenTextures(int32_t n, uint32_t *textures);
void glGetBooleanv(uint32_t pname, uint8_t *params);
void glGetBufferParameteriv(uint32_t target, uint32_t pname, int32_t *params);
void glGetClipPlanef(uint32_t plane, float *equation);
void glGetClipPlanex(uint32_t plane, int32_t *equation);
uint32_t glGetError(void);
void glGetFixedv(uint32_t pname, int32_t *params);
void glGetFloatv(uint32_t pname, float *params);
void glGetIntegerv(uint32_t pname, int32_t *params);
void glGetLightfv(uint32_t light, uint32_t pname, float *params);
void glGetLightxv(uint32_t light, uint32_t pname, int32_t *params);
void glGetMaterialfv(uint32_t face, uint32_t pname, float *params);
void glGetMaterialxv(uint32_t face, uint32_t pname, int32_t *params);
void glGetPointerv(uint32_t pname, void **params);
const uint8_t *glGetString(uint32_t name);
void glGetTexEnvfv(uint32_t env, uint32_t pname, float *params);
void glGetTexEnviv(uint32_t env, uint32_t pname, int32_t *params);
void glGetTexEnvxv(uint32_t env, uint32_t pname, int32_t *params);
void glGetTexParameterfv(uint32_t target, uint32_t pname, float *params);
void glGetTexParameteriv(uint32_t target, uint32_t pname, int32_t *params);
void glGetTexParameterxv(uint32_t target, uint32_t pname, int32_t *params);
void glHint(uint32_t target, uint32_t mode);
uint8_t glIsBuffer(uint32_t buffer);
uint8_t glIsEnabled(uint32_t cap);
uint8_t glIsTexture(uint32_t texture);
void glLightModelf(uint32_t pname, float param);
void glLightModelfv(uint32_t pname, const float *params);
void glLightModelx(uint32_t pname, int32_t param);
void glLightModelxv(uint32_t pname, const int32_t *params);
void glLightf(uint32_t light, uint32_t pname, float param);
void glLightfv(uint32_t light, uint32_t pname, const float *params);
void glLightx(uint32_t light, uint32_t pname, int32_t param);
void glLightxv(uint32_t light, uint32_t pname, const int32_t *params);
void glLineWidth(float width);
void glLineWidthx(int32_t width);
void glLoadIdentity(void);
void glLoadMatrixf(const float *m);
void glLoadMatrixx(const int32_t *m);
void glLogicOp(uint32_t opcode);
void glMaterialf(uint32_t face, uint32_t pname, float param);
void glMaterialfv(uint32_t face, uint32_t pname, const float *params);
void glMaterialx(uint32_t face, uint32_t pname, int32_t param);
void glMaterialxv(uint32_t face, uint32_t pname, const int32_t *params);
void glMatrixMode(uint32_t mode);
void glMultMatrixf(const float *m);
void glMultMatrixx(const int32_t *m);
void glMultiTexCoord4f(uint32_t target, float s, float t, float r, float q);
void glMultiTexCoord4x(uint32_t target, int32_t s, int32_t t, int32_t r, int32_t q);
void glNormal3f(float nx, float ny, float nz);
void glNormal3x(int32_t nx, int32_t ny, int32_t nz);
void glNormalPointer(uint32_t type, int32_t stride, const void *pointer);
void glOrthof(float left, float right, float bottom, float top, float near, float far);
void glOrthox(int32_t left, int32_t right, int32_t bottom, int32_t top, int32_t near, int32_t far);
void glPixelStorei(uint32_t pname, int32_t param);
void glPointParameterf(uint32_t pname, float param);
void glPointParameterfv(uint32_t pname, const float *params);
void glPointParameterx(uint32_t pname, int32_t param);
void glPointParameterxv(uint32_t pname, const int32_t *params);
void glPointSize(float size);
void glPointSizePointerOES(uint32_t type, int32_t stride, const void *pointer);
void glPointSizex(int32_t size);
void glPolygonOffset(float factor, float units);
void glPolygonOffsetx(int32_t factor, int32_t units);
void glPopMatrix(void);
void glPushMatrix(void);
uint32_t glQueryMatrixxOES(int32_t *mantissa, int32_t *exponent);
void glReadPixels(int32_t x, int32_t y, int32_t width, int32_t height, uint32_t format, uint32_t type, void *pixels);
void glRegisterBinaryShaderAPPLE(uint32_t kind, const void *shader);
void glRotatef(float angle, float x, float y, float z);
void glRotatex(int32_t angle, int32_t x, int32_t y, int32_t z);
void glSampleCoverage(float value, uint8_t invert);
void glSampleCoveragex(int32_t value, uint8_t invert);
void glScalef(float x, float y, float z);
void glScalex(int32_t x, int32_t y, int32_t z);
void glScissor(int32_t x, int32_t y, int32_t width, int32_t height);
void glShadeModel(uint32_t mode);
void glStencilFunc(uint32_t func, int32_t ref, uint32_t mask);
void glStencilMask(uint32_t mask);
void glStencilOp(uint32_t fail, uint32_t zfail, uint32_t zpass);
void glTexCoordPointer(int32_t size, uint32_t type, int32_t stride, const void *pointer);
void glTexEnvf(uint32_t target, uint32_t pname, float param);
void glTexEnvfv(uint32_t target, uint32_t pname, const float *params);
void glTexEnvx(uint32_t target, uint32_t pname, int32_t param);
void glTexEnvxv(uint32_t target, uint32_t pname, const int32_t *params);
void glTexImage2D(uint32_t target, int32_t level, int32_t internalformat, int32_t width, int32_t height, int32_t border, uint32_t format, uint32_t type, const void *pixels);
void glTexParameterf(uint32_t target, uint32_t pname, float param);
void glTexParameteri(uint32_t target, uint32_t pname, int32_t param);
void glTexParameterx(uint32_t target, uint32_t pname, int32_t param);
void glTexSubImage2D(uint32_t target, int32_t level, int32_t xoffset, int32_t yoffset, int32_t width, int32_t height, uint32_t format, uint32_t type, const void *pixels);
void glTranslatef(float x, float y, float z);
void glTranslatex(int32_t x, int32_t y, int32_t z);
void glUnregisterBinaryShaderAPPLE(uint32_t kind);
void glVertexPointer(int32_t size, uint32_t type, int32_t stride, const void *pointer);
void glViewport(int32_t x, int32_t y, int32_t width, int32_t height);
int gray_raster_new(void *memory, void **araster);
int gray_raster_render(void *raster, const void *params);
void gray_raster_reset(void *raster, char *pool, long size);
void tt_face_done(void *face);
int tt_face_init(void *stream, void *face, int face_index, int num_params, void *params);
int tt_face_load_cmap(void *face, void *stream);
int tt_face_load_hdmx(void *face, void *stream);
int tt_face_load_hmtx(void *face, void *stream, int vertical);
int tt_face_load_kern(void *face, void *stream);
int tt_face_load_loca(void *face, void *stream);
void *tt_face_lookup_table(void *face, unsigned long tag);
int tt_size_init(void *size);

extern void *const AIFFParser_vtable[];
extern uint8_t ATA_Drive[0x50];
extern uint32_t ATA_DriverState[5];
extern void *const ATA_DriverTable[13];
extern uint16_t ATA_Identify[256];
extern uint32_t AVSManager_frame_counters[3];
extern uint32_t AlarmFrequencies[];
extern uint32_t AlarmLabels[];
extern void *const AlarmTriggeredScreenController_vtable[];
extern void *const AlarmTriggered_vtable[];
extern void *const AlarmsService_vtable[];
extern void *const AlbumsController_vtable[];
extern void *const AlbumsScreenController_vtable[];
extern void *AnimationManager_Instance;
extern void *App;
extern const uint32_t AppDataLoader_ServiceIds[6];
extern void *const AppleKeyboardLayoutView_vtable[];
extern void *const AppleKeyboardView_vtable[];
extern void *const ArtistsController_vtable[];
extern void *const ArtistsScreenController_vtable[];
extern uint8_t ArtworkReflection_FadeToWhite;
extern uint8_t ArtworkRenderer_TextureCoordinates[];
extern void *const AudibleParser_vtable[];
extern void *AudioCodec_ActiveOps;
extern uint8_t AudioMixer[];
extern uint8_t AudioOutputQueue[];
extern const uint32_t AudioVoice_MixMethods[];
extern uint32_t Audio_CurrentStreamId;
extern uint32_t Audio_DecodeCondition[3];
extern uint32_t Audio_DecodeLock[2];
extern int32_t Audio_DecodePending;
extern uint32_t Audio_DecodePendingLock[2];
extern uint8_t Audio_DiscardOutput;
extern int16_t Audio_OutputBuffer0[0x800];
extern int16_t Audio_OutputBuffer1[0x800];
extern int16_t Audio_PCMBuffer0[0x2000];
extern int16_t Audio_PCMBuffer1[0x2000];
extern void *Audio_StreamLoader;
extern void *const AudiobookChaptersController_vtable[];
extern void *const AudiobookChaptersScreenController_vtable[];
extern void *const AudiobooksController_vtable[];
extern void *const AudiobooksScreenController_vtable[];
extern uint8_t Backlight_state;
extern void *const BankResourceService_vtable[];
extern uint8_t BatteryGauge_LowOverride;
extern uint8_t BatteryGauge_State[];
extern void *const BatteryGauge_vtable[];
extern uint16_t Battery_StepThresholds[15];
extern uint16_t *BitmapShowcaseView_StepPixels[2];
extern void *const BitmapView_vtable[];
extern void *const Bitmap_vtable[];
extern void *BlockCache;
extern uint8_t BrowserRegistry[];
extern const uint8_t ButtonKeyCodes[5];
extern const uint8_t Byte_BitLengths[256];
extern uint8_t CEATA_Drive[0x50];
extern uint32_t CEATA_DriverState[11];
extern void *const CEATA_DriverTable[13];
extern uint16_t CEATA_IdentifyData[256];
extern void *CalendarService_Instance;
extern int32_t CalendarZone_local_offset;
extern uint32_t ClickSounds[2][5];
extern uint32_t ClickerRoute;
extern volatile uint32_t ClockRegister_Control0;
extern volatile uint32_t ClockRegister_Control1;
extern volatile uint32_t ClockRegister_Control2;
extern volatile uint32_t ClockRegister_Control3;
extern volatile uint32_t ClockRegister_Control4;
extern volatile uint32_t ClockRegister_Control5;
extern volatile uint32_t ClockRegister_PllMode;
extern volatile uint32_t ClockRegister_PowerGate1;
extern volatile uint32_t ClockRegister_SoftReset;
extern void *const ComposersController_vtable[];
extern void *const ComposersScreenController_vtable[];
extern const uint32_t CompositorLayer_DisplayLayers[];
extern uint8_t ContactPicturePaths[0x18];
extern void *ContactsModel_Instance;
extern uint8_t ContactsModel_Loading;
extern void *const CoverFlowView_vtable[];
extern uint8_t CoverFlow_CenterEaseExponent[];
extern uint8_t CoverFlow_EaseExponent[];
extern uint32_t CpuSpeed_dividers[4][4];
extern uint32_t CpuSpeed_level;
extern uint32_t CpuSpeed_state[6];
extern uint32_t Crc32Msb_Table[256];
extern uint32_t DMA_ChannelEvents[16];
extern uint8_t DMA_ChannelInUse[2][8];
extern const uint32_t DMA_DestinationBurstBits[13];
extern const uint32_t DMA_DestinationWidthBits[3];
extern const uint32_t DMA_PeripheralAddresses[29];
extern const uint8_t DMA_PeripheralControllers[29];
extern const uint32_t DMA_PeripheralRequests[29][2];
extern const uint32_t DMA_SourceBurstBits[13];
extern const uint32_t DMA_SourceWidthBits[3];
extern void *const DaisyView_vtable[];
extern uint8_t DebugOptions[];
extern uint8_t DiskClient[];
extern void *const DiskClient_vtable[];
extern void *DiskDevice_shared_lock;
extern volatile uint8_t DiskHoldTask_held[61];
extern volatile uint32_t DiskHoldTask_status[2];
extern void *DiskModeController_Instance;
extern void *const DiskModeController_vtable[];
extern void *DiskModeModel_Instance;
extern void *const DiskModeModel_vtable[];
extern void *const DiskModeScreenController_vtable[];
extern void *DiskReader_instance;
extern void *const *Disk_Driver;
extern void *Disk_Handle;
extern volatile uint32_t Disk_PowerBlocked;
extern const uint32_t DisplayBlendRegisters[];
extern const uint8_t DisplayLayerOrders[];
extern uint8_t DisplayPipe_instance[];
extern const uint32_t DisplayPipe_register_ranges[14];
extern uint32_t DisplayPipe_saved_registers[0x5d0];
extern const uint8_t EGL_ProcedureTable[];
extern const uint32_t EQ_PresetIds[];
extern const uint32_t EQ_PresetNameIds[];
extern const uint8_t EQ_Presets[];
extern void *const EULimitConfirmationScreen_vtable[];
extern void *const EULimitConfirmation_vtable[];
extern void *EventLog_Instance;
extern uint8_t EventManager[];
extern void *const ExtrasMenuController_vtable[];
extern void *const ExtrasMenuScreenController_vtable[];
extern void *const FadingTextView_vtable[];
extern uint32_t FairPlay_StorageHandle;
extern void *const FatVolume_vtable[];
extern uint32_t Fat_drive_lock_resources[4];
extern uint32_t Fat_lock_resource;
extern void *Fat_open_nodes;
extern void *Fat_sector_buffers;
extern uint32_t Fat_sector_clock;
extern uint8_t Fat_task_contexts[8][0x38];
extern void *FileVolumeTable_Instance;
extern uint32_t FontCache_Instance[3];
extern const uint32_t FontFallback_GlyphIndexTest[];
extern const uint32_t FontFallback_Table[];
extern const uint32_t *FontFallback_TablePointer;
extern void *FontFile_slots[3];
extern void *FontScaler_Engine;
extern void *const GLAlbumArtView_vtable[];
extern volatile uint32_t GPIO_PCON14;
extern volatile uint32_t GPIO_PDAT6;
extern const uint8_t GameAPI_AsyncFileIO_Module[];
extern const uint8_t GameAPI_Audio_Module[];
extern const uint8_t GameAPI_DebugUtil_Module[];
extern const uint8_t GameAPI_InputEvents_Module[];
extern const uint8_t GameAPI_MemoryAlloc_Module[];
extern const uint8_t GameAPI_Metadata_Module[];
extern const uint8_t GameAPI_MiscTBD_Module[];
extern const uint8_t GameAPI_ModuleRegistry[];
extern const uint8_t GameAPI_OpenGLES_Module[];
extern const uint8_t GameAPI_Settings_Module[];
extern const uint8_t GameAPI_SoundEffect_Module[];
extern const uint8_t GameAPI_Users_Module[];
extern void *const GameArtworkProvider_vtable[];
extern uint8_t GameBacklight[];
extern const char GameImport_EndOfListName[];
extern void *const GameList_vtable[];
extern void *const GameScreenController_vtable[];
extern const uint8_t GameSettings_LanguageTable[];
extern const uint8_t GameSettings_Table[];
extern const uint8_t GameSettings_TimeFormatTable[];
extern void *const GamesMenuController_vtable[];
extern void *const GamesMenuScreenController_vtable[];
extern void *const GeniusMixesScreenController_vtable[];
extern void *const GeniusSliderView_vtable[];
extern void *Genius_Instance;
extern void *const GenresController_vtable[];
extern void *const GenresScreenController_vtable[];
extern volatile uint32_t GpioInterruptRegister_Enable[7];
extern volatile uint32_t GpioInterruptRegister_Level[7];
extern volatile uint32_t GpioInterruptRegister_Pending[7];
extern volatile uint32_t GpioInterruptRegister_Polarity[7];
extern volatile uint32_t GpioPorts[];
extern volatile uint32_t GpioRegister_Command;
extern const uint32_t Gpio_SleepConfig[16][2];
extern const uint32_t Gpio_State6Config[16][2];
extern int (*HardwareEvent_handler)(uint32_t index, uint32_t *argument);
extern uint8_t HeadphoneJack_state[];
extern void *const HfsVolume_vtable[];
extern volatile uint32_t I2C0Controller[];
extern uint32_t I2C0_LastTransferTime;
extern uint8_t IAPDigitalAudioState[];
extern void *const IAPIncomingThread_vtable[3];
extern uint8_t IAPManagerState[];
extern const uint32_t IAPModelLingoes[][3];
extern uint8_t IAPStorage_files[3][16][0x210];
extern uint8_t IAP_AuthRecords[];
extern uint8_t IRQ_Nesting;
extern uint8_t IRQ_NestingPeak;
extern const uint8_t ITunesDB_HashKeyPrefix[18];
extern const uint8_t ITunesDB_HashKeyTables[512];
extern void *const ITunesUController_vtable[];
extern void *const ITunesUEpisodesController_vtable[];
extern void *const ITunesUEpisodesScreenController_vtable[];
extern void *const ITunesUScreenController_vtable[];
extern const char *const InputEventNameWords[14];
extern uint8_t InterruptController[];
extern uint32_t JpegDecoder_output[];
extern uint8_t JpegDecoder_state[];
extern const int32_t JpegNaturalOrder[64];
extern const uint32_t JpegStdChrominanceQuant[64];
extern const uint32_t JpegStdLuminanceQuant[64];
extern const int32_t JpegZigzagOrder[64];
extern const char Kernel_ResourceNames[][17];
extern const char Kernel_SemaphoreNames[][17];
extern void *Kernel_active_timers;
extern const uint32_t Kernel_boot_task_count;
extern void *volatile Kernel_current_task;
extern void *Kernel_free_tasks;
extern void *Kernel_free_timers;
extern uint8_t Kernel_mailboxes[];
extern uint32_t Kernel_pending_signals[32];
extern uint8_t Kernel_queues[];
extern uint8_t Kernel_resources[][0x20];
extern int32_t Kernel_semaphores[];
extern const uint32_t Kernel_spare_task_count;
extern uint32_t Kernel_task_count;
extern uint8_t Kernel_tasks[][0x34];
extern volatile uint32_t Kernel_tick_count;
extern const uint32_t Kernel_tick_milliseconds;
extern const uint32_t Kernel_ticks_per_step;
extern uint8_t Kernel_timers[];
extern uint8_t KeyRepeat[];
extern uint8_t KeyRepeat_modes[0x7f];
extern const uint8_t LanguageBankImages[];
extern void *LanguageBanks_Instance;
extern void *const LanguageResourceService_vtable[];
extern void *LayoutManager_Instance;
extern const uint8_t LcdPanelDcs0_off_sequence[10];
extern const uint8_t LcdPanelDcs0_on_sequence[0x14];
extern const uint8_t LcdPanelDcs_off_sequence[8];
extern const uint8_t LcdPanelDcs_on_sequence[0xb9];
extern const uint8_t LcdPanelDcs_wake_sequence[0xb];
extern const uint8_t LcdPanelReg_off_sequence[0x36];
extern const uint8_t LcdPanelReg_on_sequence[0x179];
extern uint8_t LcdPanel_descriptor_type0[0x28];
extern uint8_t LcdPanel_descriptor_type1[0x28];
extern uint8_t LcdPanel_descriptor_type23[0x28];
extern uint32_t LcdPanel_state[4];
extern uint32_t LcdPanel_type;
extern uint32_t Lcd_powered_off;
extern void *const LibraryBrowser_vtable[];
extern const uint16_t LineBreak_Classes[544][2];
extern const uint8_t LineBreak_PairActions[29][29];
extern void *const ListChildView_vtable[];
extern int32_t ListRow_TextHeights[18];
extern void *const ListViewEx_vtable[];
extern void *const ListView_vtable[];
extern void *LoadProgress_Instance;
extern const uint8_t LocaleDateTime_English[];
extern void *const LockConfirmationScreenController_vtable[];
extern void *const LockScreenController_vtable[];
extern void *const LockediPodScreenController_vtable[];
extern const uint32_t MP3Parser_BitrateTableMPEG1[45];
extern const uint32_t MP3Parser_BitrateTableMPEG2[45];
extern void *const MP3Parser_vtable[];
extern void *const MP4Parser_vtable[];
extern void *MPScrollBarView_Images[3];
extern void *const MPScrollBarView_vtable[];
extern void *MainHeap;
extern uint32_t MainMenuSettingsRows[];
extern int32_t MeCCADecoder_MuteFrames;
extern uint8_t MeCCADecoder_instance[];
extern void *const MeCCADecoder_vtable[];
extern uint8_t MeCCAPlayer_state[];
extern void *const MeCCATrackLoader_vtable[];
extern const uint32_t MeCCA_CodecImage_AAC[2];
extern const uint32_t MeCCA_CodecImage_ALAC[2];
extern const uint32_t MeCCA_CodecImage_Codec5[2];
extern const uint32_t MeCCA_CodecImage_Default[2];
extern const uint32_t MeCCA_CodecImage_HEAAC[2];
extern const uint32_t MeCCA_CodecImage_MP3[2];
extern void *MeCCA_DecoderSlotRef;
extern uint8_t MeCCA_EndCode;
extern void *MeCCA_EndOfStreamSemaphore;
extern uint8_t MeCCA_EngineBackup[];
extern volatile uint16_t MeCCA_EngineConfig[];
extern uint8_t MeCCA_EngineState[0x28];
extern volatile uint16_t MeCCA_EngineStatus[];
extern void *MeCCA_FrameDoneSemaphore;
extern void *MeCCA_FrameSemaphore;
extern uint8_t MeCCA_InputBuffer[0x6000];
extern uint32_t MeCCA_InputChain[4];
extern uint32_t MeCCA_InputDescriptor[5];
extern const uint8_t MeCCA_MemoryMapTemplate[0x120];
extern volatile int16_t MeCCA_OutputPCM[];
extern volatile uint16_t MeCCA_OutputSlots[];
extern uint8_t MeCCA_State[];
extern uint32_t MeCCA_UnreadWord;
extern void *MediaArtworkProvider;
extern const int32_t MediaArtworkShowcaseAlbumLimit[4];
extern const int32_t MediaArtworkShowcaseAlbumsPerBlock[4];
extern void *const MediaChunkRequest16_vtable[];
extern void *const MediaChunkRequest_vtable[];
extern uint8_t MediaEngine_Objects[];
extern volatile uint32_t MediaEngine_Registers[];
extern const uint32_t MediaEngine_WindowBase;
extern void *const MediaFile_vtable[];
extern uint8_t MediaGroupAccumulator[];
extern const char *const MediaListNavigatorKeys[5];
extern void *MediaListNavigatorModel;
extern void *const MediaListView_vtable[];
extern uint32_t MediaObject_next_id;
extern const uint64_t MediaOrder_TitleSortFields[];
extern void *const MediaPlaybackSource_vtable[];
extern void *MediaPlayer_Instance;
extern void *const MediaPlayer_ListenerList_vtable[];
extern void *const MediaPlayer_vtable[];
extern void *const MediaStream_vtable[];
extern volatile uint32_t MemoryController[];
extern volatile uint32_t MemoryControllerRegister_VideoSelect;
extern uint8_t MemoryWindow[16];
extern void *const MenuListModel_vtable[];
extern void *const MenuList_vtable[];
extern void *const MenuRowBitmapView_vtable[];
extern const uint32_t MenuRowHolder_Descriptor[23];
extern void *MenuRowModels[32];
extern const int32_t MenuRow_RightOffsets[2];
extern const int32_t MenuRow_ScrollingTitleRightOffsets[2];
extern void *const MenuViewQuickScrollModel_vtable[];
extern void *const MenuView_vtable[];
extern void *MicrophoneManager_instance;
extern void *const MicrophoneManager_vtable[];
extern void *const MoviesController_vtable[];
extern void *const MoviesScreenController_vtable[];
extern void *const MusicLoadingTask_vtable[];
extern uint32_t MusicMenuSettingsRows[];
extern void *const MusicNowPlayingScreenController_vtable[];
extern void *const NativeString_vtable[];
extern uint8_t Navigator[];
extern const char NavigatorKey_InVideoHierarchy[];
extern const char NavigatorKey_LibraryToUse[];
extern const char NavigatorKey_PlaylistPtr[];
extern const char NavigatorKey_ResetSelection[];
extern const char NavigatorKey_ShowTrackArtwork[];
extern uint8_t NavigatorProperties[];
extern void *const Navigator_vtable[];
extern void *const NestedPlaylistsController_vtable[];
extern void *const NestedPlaylistsScreenController_vtable[];
extern void *const NestedVideoPlaylistsController_vtable[];
extern void *const NestedVideoPlaylistsScreenController_vtable[];
extern const uint32_t NoteTags[][4];
extern void *NowPlayingModel_Instance;
extern void *const OptionBarView_vtable[];
extern void *const PCMDecoder_vtable[];
extern void *const PCMParser_vtable[];
extern uint8_t PMU_BacklightLevel;
extern uint8_t PMU_BacklightMaxLevel;
extern const uint8_t PMU_WakeConfiguration[5];
extern uint8_t Palette_Black[4];
extern uint8_t Palette_DarkGray[4];
extern uint8_t Palette_Gray[4];
extern uint8_t Palette_LightGray[4];
extern uint8_t Palette_White[4];
extern void *const PhotosMenuController_vtable[];
extern void *const PhotosMenuModel_vtable[];
extern void *const PhotosMenuScreenController_vtable[];
extern void *const PlaylistsController_vtable[];
extern void *const PlaylistsScreenController_vtable[];
extern void *const PodcastsController_vtable[];
extern void *const PodcastsScreenController_vtable[];
extern void *PowerController_Instance;
extern const uint32_t PowerController_StateHandlers[];
extern const uint32_t PowerController_Transitions[];
extern uint8_t PowerStatusView_Instances[];
extern void *const PowerStatusView_vtable[];
extern uint32_t Power_ChargeBlocked;
extern void *const PreferencesService_vtable[];
extern void *const ProgressBarStyle8_vtable[];
extern void *const ProgressBar_vtable[];
extern void *const QuickScrollModel_vtable[];
extern void (*RTC_time_hook)(void);
extern void (*RTC_zone_hook)(void);
extern uint32_t RTXCbug_State[6];
extern volatile uint8_t RTXCbug_active;
extern void *RadioModel_instance;
extern void *const RadioModel_vtable[];
extern const uint32_t RadioRegions[5][2];
extern void *const RadioStations_vtable[];
extern void *const RadioTunerService_vtable[];
extern void *RadioTuner_instance;
extern void *const RadioTuner_vtable[];
extern uint8_t Recorder_object[];
extern uint8_t RecordingBuffer_object[];
extern void *const RentalsScreenController_vtable[];
extern uint8_t ResistorAccessoryState[];
extern uint8_t ResourceNameMap[];
extern const uint32_t ResourceNameTable[];
extern const uint8_t ResourceRomImage[];
extern void *const ResourceScreenController_vtable[];
extern void *const RootView_vtable[];
extern uint8_t SQLite_iPod_VFS[];
extern void *const SbitFont_vtable[];
extern void *const ScalableFont_vtable[];
extern uint8_t ScreenBitmap[];
extern void *const ScrollBarView_vtable[];
extern void *const ScsiDiskClient_vtable[];
extern void *const SearchController_vtable[];
extern void *SearchService_Instance;
extern void *const SearchService_vtable[];
extern void *const SelectedRowTextView_vtable[];
extern uint8_t SelectionBar_RamGradientEnd[4];
extern uint8_t SelectionBar_RamGradientStart[4];
extern uint8_t SelectionGradient_Bitmap[];
extern uint8_t SerialContext[];
extern void *const SerialTransport_vtable[];
extern void *SerialTransports[2];
extern const uint32_t SettingsBacklightRows[];
extern void *const SettingsMenuListController_vtable[];
extern void *const SettingsMenuListScreenController_vtable[];
extern const uint8_t Settings_LanguageTable[];
extern const uint8_t SilverGlobalController_Events[];
extern uint32_t SleepTimerChoices[];
extern const int32_t SlideshowRandomTransitions[5];
extern uint8_t SocClock_dividers[17];
extern const uint16_t SocClock_source_mhz[3];
extern uint8_t SocClock_sources[17];
extern volatile uint32_t SocTimerRegister_Status32;
extern volatile uint32_t SocTimers[];
extern void *const SongArtworkProvider_vtable[];
extern uint32_t SongText_CompareOptions;
extern const uint32_t SongText_WeightEntries[256];
extern uint32_t SongText_Weights[3];
extern void *const SongsController_vtable[];
extern void *const SongsScreenController_vtable[];
extern void *const SportTimerChosenDispatcher_vtable[];
extern const void *const SqliteFile_methods[];
extern const void *const Sqlite_apis[150];
extern int Sqlite_auto_extension_count;
extern void **Sqlite_auto_extensions;
extern char *Sqlite_temp_directory;
extern void *const StarView_vtable[];
extern uint8_t StorageArbiter[];
extern void *StreamCache_wake_semaphore;
extern void *const StreamController_vtable[];
extern void *SystemInput_Instance;
extern void *const TVEpisodesController_vtable[];
extern void *const TVEpisodesScreenController_vtable[];
extern uint8_t TVOut_state[0x34];
extern void *const TVSeasonsController_vtable[];
extern void *const TVSeasonsScreenController_vtable[];
extern void *const TVShowsController_vtable[];
extern void *const TVShowsScreenController_vtable[];
extern void *const TemplateView_vtable[];
extern const uint8_t TextEncoding_Names[];
extern const uint32_t TextFade_Weights[6];
extern void *const TextMenuRow_vtable[];
extern void *const TextView_vtable[];
extern uint32_t Thread_names[0x50][2];
extern void *const ThreeBandEQ_vtable[];
extern uint8_t TimeManager_condition[];
extern uint8_t TimeManager_lock[];
extern void *TimeManager_queue;
extern void *TimeManager_semaphore;
extern void *TimeManager_timers;
extern uint32_t TimeManager_wake_us;
extern const uint8_t TimeZoneOffsets[];
extern uint8_t TimeZone_sorted[];
extern uint8_t *TimeZone_sorted_records;
extern const uint8_t TimeZones[];
extern void *const TitleClock_vtable[];
extern void *const TrackLoader_vtable[];
extern const uint8_t UIKeyNames_Audio[];
extern const uint8_t UIKeyNames_Button[];
extern const uint8_t UIKeyNames_Image[];
extern const uint8_t UIKeyNames_Mikey[];
extern const uint8_t UIKeyNames_Remote[];
extern const uint8_t UIKeyNames_Video[];
extern const uint32_t UIMessageHandlers[][3];
extern uint8_t UI_FrameClients[];
extern uint8_t UI_GL[];
extern uint8_t UI_SlideEaseExponent[];
extern int32_t UI_WaitingControllerEvents;
extern uint8_t UI_finishing_animations;
extern uint32_t UI_transition_counter;
extern void *const USBAudioControl_vtable[];
extern uint8_t USBAudioState[];
extern void *const USBAudioStream_vtable[];
extern void (*USBAudio_PcmCallback)(uint32_t frames, void **buffer);
extern volatile uint32_t USBController_Registers[];
extern uint8_t USBDeviceState[];
extern void *const USBDeviceTask_vtable[];
extern uint8_t USBEndpointSlots[];
extern void *const USBHIDTransport_vtable[];
extern void *const USBHID_vtable[];
extern void *const USBMSC_vtable[];
extern volatile uint32_t USBPhy_Registers[];
extern void *const USBRoleClient_vtable[];
extern void *USBRoleManager_instance;
extern const uint8_t *USB_ConfigurationInterfaces[2];
extern uint8_t USB_DeviceDescriptor[18];
extern uint8_t USB_DeviceQualifierDescriptor[10];
extern const uint16_t Unicode_DecompositionUnits[1888];
extern const uint16_t Unicode_Decompositions[970][2];
extern const uint32_t UsbCharger_LineThresholds[3];
extern int8_t UsbPower_CurrentLevel;
extern void *const VariableListView_vtable[];
extern void *const VideoPlaylistsController_vtable[];
extern void *const VideoPlaylistsScreenController_vtable[];
extern void *const View_vtable[];
extern void *VoicePrompts_instance;
extern const char *VoiceTypeNames[2];
extern uint32_t VoiceTypes[2][3];
extern void *const VolumeLimitLockScreenController_vtable[];
extern uint8_t VolumeLockRecord[0x20];
extern void *const WAVParser_vtable[];
extern volatile uint32_t WatchdogRegister_Control;
extern volatile uint32_t WheelController[];
extern uint32_t WheelSpeed_intervals[16];
extern uint32_t WheelSpeed_state[4];
extern uint8_t WheelState[];
extern uint8_t WindowManager[];
extern char WindowManager_debug_text[];
extern void *const XmlFileStream_vtable[];
extern const uint8_t ft_grays_raster[];
extern const uint8_t ft_smooth_renderer_class[];
extern const uint8_t tt_driver_class[];
#endif

#define ADDR_AIFFParser_Close 0x080eb960
#define ADDR_AIFFParser_Construct 0x080eb9f8
#define ADDR_AIFFParser_GetInfo 0x080eb148
#define ADDR_AIFFParser_Open 0x080eb8d0
#define ADDR_ATA_BuildTaskFile 0x08086310
#define ADDR_ATA_BuildTaskFile48 0x08086340
#define ADDR_ATA_Close 0x083626d0
#define ADDR_ATA_EnableInterrupts 0x0836326c
#define ADDR_ATA_EnableReadAhead 0x08362728
#define ADDR_ATA_EnableSmart 0x08363760
#define ADDR_ATA_EnableWriteCache 0x08362798
#define ADDR_ATA_FlushCache 0x08362808
#define ADDR_ATA_GetCommandError 0x083629a0
#define ADDR_ATA_GetPowerState 0x08362a14
#define ADDR_ATA_HandleInterrupt 0x08362cec
#define ADDR_ATA_IdentifyDrive 0x08362a80
#define ADDR_ATA_Init 0x08362c94
#define ADDR_ATA_Open 0x08362d18
#define ADDR_ATA_ReadDataRegister 0x080b9d3c
#define ADDR_ATA_ReadPio 0x080b9cc0
#define ADDR_ATA_ReadRegister 0x080b07e4
#define ADDR_ATA_ReadSectors 0x08362f1c
#define ADDR_ATA_ResetDrive 0x08362a30
#define ADDR_ATA_RunDma 0x08072934
#define ADDR_ATA_SelectDrive 0x080a6cbc
#define ADDR_ATA_SelectTransferMode 0x080c32ac
#define ADDR_ATA_SendCommand 0x083628c0
#define ADDR_ATA_SetPower 0x083632bc
#define ADDR_ATA_SetTiming 0x080d1108
#define ADDR_ATA_SetTransferMode 0x083636f0
#define ADDR_ATA_SetupDma 0x0808748c
#define ADDR_ATA_Standby 0x083637d8
#define ADDR_ATA_WaitInterrupt 0x083638b4
#define ADDR_ATA_WaitNotBusy 0x080ccd48
#define ADDR_ATA_WriteDataRegister 0x080bec18
#define ADDR_ATA_WritePio 0x08362eac
#define ADDR_ATA_WriteRegister 0x080b9d74
#define ADDR_ATA_WriteSectors 0x083638ec
#define ADDR_ATA_WriteTaskFile 0x083630fc
#define ADDR_ATA_WriteTaskFile48 0x08363198
#define ADDR_AVSManager_Drain 0x080ead6c
#define ADDR_AVSManager_Get 0x080ea744
#define ADDR_AVSManager_QueueFrame 0x080ea804
#define ADDR_AVSManager_ReleaseFrame 0x080eacd8
#define ADDR_AVSManager_RunFrames 0x080eab00
#define ADDR_AVSManager_SetOutput 0x080ea7a4
#define ADDR_AVSManager_ShowFrame 0x080ea9d4
#define ADDR_AVSManager_StartWorker 0x080eae14
#define ADDR_AVSManager_TakeFrame 0x080ea94c
#define ADDR_AVSManager_UpdateClock 0x080eab9c
#define ADDR_AVSManager_WorkerMain 0x080ea710
#define ADDR_AboutAccessory_HandleEvent 0x081bea30
#define ADDR_AccessoryEqualizer_Get 0x0824fef0
#define ADDR_AccessoryEqualizer_GetPresetCount 0x0824f72c
#define ADDR_AccessoryEqualizer_GetPresetName 0x0824f740
#define ADDR_AccessoryEqualizer_OnNotification 0x082a09d0
#define ADDR_AccessoryEqualizer_SetPreset 0x0824f7e8
#define ADDR_AccessoryManager_Get 0x082500cc
#define ADDR_AccessoryManager_OnNotification 0x082a0a10
#define ADDR_AccessoryStatus_Get 0x082502b4
#define ADDR_AccessoryStatus_IsVideoAccepted 0x0825079c
#define ADDR_AccessoryStatus_SetTVConnection 0x082502fc
#define ADDR_AccessoryStatus_SetTVStandard 0x08250360
#define ADDR_AccessoryStatus_SetVideoAccepted 0x082507a4
#define ADDR_AccessoryStatus_SetVideoFit 0x0825062c
#define ADDR_AccessoryStatus_SetWideScreen 0x082505c8
#define ADDR_Accessory_SetPowerMode 0x080d7714
#define ADDR_AlarmPropertiesScreen_Activate 0x0839edd4
#define ADDR_AlarmPropertiesScreen_Deactivate 0x0839efec
#define ADDR_AlarmProperties_Activate 0x081eb5f4
#define ADDR_AlarmProperties_Deactivate 0x081eb6a8
#define ADDR_AlarmProperties_DispatchAction 0x081eb410
#define ADDR_AlarmTask_Run 0x083898b4
#define ADDR_AlarmTones_FindByName 0x0819820c
#define ADDR_AlarmTones_GetName 0x08198148
#define ADDR_AlarmTones_Load 0x08198318
#define ADDR_AlarmTones_Play 0x08198510
#define ADDR_AlarmTriggered_HandleLeaveAlarm 0x0818ece0
#define ADDR_Alarm_Advance 0x08267ad8
#define ADDR_Alarm_GetFireTime 0x08267d78
#define ADDR_Alarm_Init 0x08267f90
#define ADDR_Alarm_Serialize 0x08267d94
#define ADDR_AlarmsMenu_HandleHilite 0x081008f8
#define ADDR_AlarmsMenu_HandleSelect 0x08100998
#define ADDR_AlarmsService_AddAlarm 0x080ff924
#define ADDR_AlarmsService_AdvancePastAlarms 0x080fde94
#define ADDR_AlarmsService_CreateAlarm 0x080fda44
#define ADDR_AlarmsService_DeleteAlarmAt 0x080fec50
#define ADDR_AlarmsService_FindNextAlarm 0x080fecbc
#define ADDR_AlarmsService_Get 0x080ff998
#define ADDR_AlarmsService_GetAlarmAt 0x080ff974
#define ADDR_AlarmsService_GetSelectedAlarm 0x080fe918
#define ADDR_AlarmsService_GetSelectedIndex 0x080fdf54
#define ADDR_AlarmsService_HoldSelectedAlarm 0x080ff7bc
#define ADDR_AlarmsService_IsBlocked 0x080feb6c
#define ADDR_AlarmsService_Load 0x080fde5c
#define ADDR_AlarmsService_MoveToTriggered 0x080fe060
#define ADDR_AlarmsService_RearmTriggered 0x080fdd94
#define ADDR_AlarmsService_ReleaseHeldAlarm 0x080fe17c
#define ADDR_AlarmsService_RemoveAlarm 0x080fdb10
#define ADDR_AlarmsService_RemoveCalendarAlarms 0x080fedb0
#define ADDR_AlarmsService_Save 0x08063b00
#define ADDR_AlarmsService_ScheduleNextAlarm 0x080ff2cc
#define ADDR_AlarmsService_SelectAlarm 0x080fdbb4
#define ADDR_AlarmsService_SelectSleepTimer 0x080fdf5c
#define ADDR_AlarmsService_SetProperty 0x080fe898
#define ADDR_AlarmsService_SetSelectedLabel 0x080ff258
#define ADDR_AlarmsService_SetSelectedPlaylist 0x080ff878
#define ADDR_AlarmsService_SetSelectedRepeat 0x080ff8c4
#define ADDR_AlarmsService_SetSelectedTime 0x080fef94
#define ADDR_AlarmsService_SetSelectedTone 0x080ff03c
#define ADDR_AlarmsService_SnoozeTriggered 0x080fdce0
#define ADDR_AlarmsService_SyncFile 0x080ffb18
#define ADDR_AlarmsService_ToggleSelectedAlarm 0x080fee1c
#define ADDR_AlarmsService_Trigger 0x080fed28
#define ADDR_AlbumArtworkProvider_Create 0x08140030
#define ADDR_AlbumArtworkProvider_GetImageLocation 0x0813fdb8
#define ADDR_AlbumGroupVector_Append 0x083d8b74
#define ADDR_AlbumGroupVector_InsertRange 0x083d8954
#define ADDR_AlbumsController_ApplyRequestedAlbum 0x0821b744
#define ADDR_AlbumsController_SelectRow 0x0821bc7c
#define ADDR_AlbumsController_ShowContextMenu 0x0821bfc4
#define ADDR_AnalogClockView_Draw 0x0818e86c
#define ADDR_AnalogClockView_DrawHand 0x0818e698
#define ADDR_AnimationBlend_Bind 0x0815c32c
#define ADDR_AnimationBlend_Construct 0x0815c474
#define ADDR_AnimationBlend_SetProgress 0x0815c418
#define ADDR_AnimationBlend_Update 0x0815c3dc
#define ADDR_AnimationConstant_Construct 0x08147a40
#define ADDR_AnimationEaseIn_Bind 0x0818d0d4
#define ADDR_AnimationEaseIn_Construct 0x0818d1ac
#define ADDR_AnimationEaseIn_Update 0x0818d14c
#define ADDR_AnimationEaseOut_Bind 0x0815d26c
#define ADDR_AnimationEaseOut_Construct 0x0815d358
#define ADDR_AnimationEaseOut_Update 0x0815d2e4
#define ADDR_AnimationEndAction_Construct 0x081d4088
#define ADDR_AnimationEndAction_ConstructWithTemplate 0x081d40d4
#define ADDR_AnimationEndAction_ConstructWithWindow 0x081d4124
#define ADDR_AnimationEndAction_Run 0x081d3d60
#define ADDR_AnimationManager_Get 0x0826a398
#define ADDR_AnimationManager_Link 0x0826a290
#define ADDR_AnimationManager_Unlink 0x0826a2d8
#define ADDR_AnimationManager_Update 0x0826a338
#define ADDR_AnimationNode_Release 0x0826a3d8
#define ADDR_AnimationNode_Retain 0x0826a40c
#define ADDR_AnimationScale_Bind 0x080f3780
#define ADDR_AnimationScale_Update 0x080f37dc
#define ADDR_AnimationScheduler_Add 0x0816390c
#define ADDR_AnimationScheduler_Finish 0x0816387c
#define ADDR_AnimationScheduler_Get 0x0816384c
#define ADDR_AnimationScheduler_ReapFinished 0x08163944
#define ADDR_AnimationScheduler_SetEndFunction 0x08163b0c
#define ADDR_AnimationSequence_Bind 0x081a4d34
#define ADDR_AnimationSequence_Construct 0x081a4eb4
#define ADDR_AnimationTimer_Construct 0x08156118
#define ADDR_AnimationTimer_Start 0x0815609c
#define ADDR_AnimationTimer_Update 0x08155f6c
#define ADDR_Animation_AddNode 0x08173cc8
#define ADDR_Animation_AddProperty 0x08173c20
#define ADDR_Animation_Construct 0x08173d98
#define ADDR_AppDataLoader_LoadService 0x081f8798
#define ADDR_AppDataLoader_StartAll 0x0814aff8
#define ADDR_AppDataLoader_StartService 0x0814b104
#define ADDR_AppDataService_BuildFontGlyphs 0x08122948
#define ADDR_AppDataService_PreloadScreenGlyphs 0x08122adc
#define ADDR_App_ApplyPreferences 0x0810c0f4
#define ADDR_App_ApplyVolume 0x0810c398
#define ADDR_App_BeginMusicLoading 0x08107eec
#define ADDR_App_BeginVolumeLimitEdit 0x0810bdd4
#define ADDR_App_CancelLoadingForDiskMode 0x0810c0a8
#define ADDR_App_CancelVolumeLimitEdit 0x0810bf80
#define ADDR_App_ClickForWheelMotion 0x08109078
#define ADDR_App_CommitVolumeLimitEdit 0x0810bca8
#define ADDR_App_EnterDiskMode 0x08106854
#define ADDR_App_ExitDiskMode 0x0810b5e0
#define ADDR_App_FinishLibraryLoad 0x08109bac
#define ADDR_App_FinishVolumeLimitEdit 0x0810bf38
#define ADDR_App_GetBatteryLevel 0x08106c94
#define ADDR_App_GetChargeState 0x081098c0
#define ADDR_App_HandleDiskGranted 0x08108bf0
#define ADDR_App_HandleDiskModeRequest 0x0810b6e8
#define ADDR_App_HandlePlayStateChanged 0x08108150
#define ADDR_App_HandleReloadTimer 0x081084d0
#define ADDR_App_IsExternalPowerConnected 0x0810ac8c
#define ADDR_App_IsVolumeLimitOff 0x08108114
#define ADDR_App_NotifyPowerStatus 0x0810b4a8
#define ADDR_App_PollDiskModeEntry 0x081089ec
#define ADDR_App_PollMusicLoading 0x0810a514
#define ADDR_App_PrepareDiskMode 0x0810a3c0
#define ADDR_App_PreviewVolumeLimit 0x08108858
#define ADDR_App_RefreshAfterDiskMode 0x0810921c
#define ADDR_App_RefreshLibraryCounts 0x081067cc
#define ADDR_App_RefreshSongCount 0x08106c38
#define ADDR_App_RemoveOnTheGoEntry 0x0810c07c
#define ADDR_App_ResetLibraryRefs 0x08109174
#define ADDR_App_SetChargingMode 0x08107f94
#define ADDR_App_SetDiskModeFlag 0x0810b69c
#define ADDR_App_SetDiskModeState 0x08109cc8
#define ADDR_App_SetVolumeLimit 0x08106bdc
#define ADDR_App_ShowChargingScreen 0x0810b5bc
#define ADDR_App_ShowDiskModeScreen 0x08109684
#define ADDR_App_StartMusicLoading 0x0810b974
#define ADDR_App_StartVolumeLimitTimer 0x0810bd2c
#define ADDR_App_StepVolumeLimitDown 0x08108710
#define ADDR_App_StepVolumeLimitUp 0x08107d20
#define ADDR_App_StoreBrightness 0x081069b0
#define ADDR_App_SyncCurrentItem 0x08108d38
#define ADDR_Array_Clear 0x0826867c
#define ADDR_Array_CopyElement 0x0829b630
#define ADDR_Array_ElementAddress 0x0829b5a4
#define ADDR_Array_ElementAt 0x0829b708
#define ADDR_Array_ElementBytes4 0x0829b3d8
#define ADDR_Array_ElementBytesField 0x08291abc
#define ADDR_Array_Find 0x0829b1c8
#define ADDR_Array_GetAt 0x0829b720
#define ADDR_Array_InsertAt 0x082684d0
#define ADDR_Array_Remove 0x082683f8
#define ADDR_Array_RemoveAt 0x082685e4
#define ADDR_Array_SetAt 0x08268434
#define ADDR_ArtistsController_ApplyRequestedArtist 0x0821f66c
#define ADDR_ArtistsController_SelectRow 0x0821faf8
#define ADDR_ArtistsController_ShowContextMenu 0x0821fe9c
#define ADDR_ArtworkDatabase_AddThumbLocationCache 0x0805313c
#define ADDR_ArtworkDatabase_Create 0x08053298
#define ADDR_ArtworkDatabase_Destroy 0x0803e1dc
#define ADDR_ArtworkDatabase_FindByDbid 0x08045668
#define ADDR_ArtworkDatabase_FindById 0x08045534
#define ADDR_ArtworkDatabase_FindForRecord 0x080457d8
#define ADDR_ArtworkDatabase_GetAlbumAt 0x080476a8
#define ADDR_ArtworkDatabase_GetFirstAlbum 0x08047390
#define ADDR_ArtworkDatabase_Import 0x08059000
#define ADDR_ArtworkDatabase_IsValid 0x0804cd80
#define ADDR_ArtworkDatabase_ReadAlbumList 0x08074aac
#define ADDR_ArtworkDatabase_ReadImageList 0x08074db8
#define ADDR_ArtworkDatabase_ReadImageThumbs 0x0808b578
#define ADDR_ArtworkFormat_Describe 0x080fad38
#define ADDR_ArtworkFormat_DescribeIndex 0x080fad18
#define ADDR_ArtworkFormat_IdForIndex 0x080fac14
#define ADDR_ArtworkImageData_Construct 0x080f36e0
#define ADDR_ArtworkImageData_Load 0x080f33a4
#define ADDR_ArtworkImage_AddThumb 0x08053234
#define ADDR_ArtworkImage_FindThumb 0x08045824
#define ADDR_ArtworkImage_FindThumbAtTime 0x080464d8
#define ADDR_ArtworkImage_IsValid 0x0804cd30
#define ADDR_ArtworkLibrary_Construct 0x0815e378
#define ADDR_ArtworkLibrary_Create 0x0825099c
#define ADDR_ArtworkLibrary_DescribeFormat 0x08134004
#define ADDR_ArtworkLibrary_GetImageLocation 0x08133ec4
#define ADDR_ArtworkLibrary_GetImageSize 0x08133e64
#define ADDR_ArtworkLibrary_GetTrackArtwork 0x0815e318
#define ADDR_ArtworkReflection_GenerateRGB565 0x0826a7c0
#define ADDR_ArtworkRenderer_Draw 0x08271fa0
#define ADDR_ArtworkRenderer_SetLinearFiltering 0x082723d0
#define ADDR_ArtworkSession_Attach 0x0821674c
#define ADDR_ArtworkSession_BindQuery 0x082168b0
#define ADDR_ArtworkSession_Center 0x082221f0
#define ADDR_ArtworkSession_CenterAtTime 0x08216840
#define ADDR_ArtworkSession_Construct 0x08216a90
#define ADDR_ArtworkSession_Delete 0x08222280
#define ADDR_ArtworkSession_Destroy 0x08222298
#define ADDR_ArtworkSession_FillImage 0x08222098
#define ADDR_ArtworkSession_GetImage 0x082168f0
#define ADDR_ArtworkSession_SetCacheLimit 0x08221a48
#define ADDR_ArtworkSession_SetFormat 0x08216a24
#define ADDR_ArtworkSession_SetFormats 0x082167f0
#define ADDR_ArtworkSession_Start 0x08221d80
#define ADDR_ArtworkSession_Stop 0x0820a76c
#define ADDR_ArtworkSource_CreateProvider 0x08138b84
#define ADDR_ArtworkThumb_Destroy 0x0803e16c
#define ADDR_ArtworkThumb_GetNameCache 0x080475cc
#define ADDR_ArtworkThumb_IsValid 0x0804cd58
#define ADDR_ArtworkThumb_ResolveFilePath 0x08047504
#define ADDR_ArtworkValue_GetThumbImage 0x0826627c
#define ADDR_ArtworkValue_IsValid 0x082665a0
#define ADDR_ArtworkValue_ListThumbTimes 0x082663f8
#define ADDR_ArtworkWindow_Center 0x0820b29c
#define ADDR_AsyncPiezoTask_Run 0x0838a328
#define ADDR_AsyncPiezo_OnToneEnd 0x080deaec
#define ADDR_AtomContainer_CountChildren 0x0804f4fc
#define ADDR_AtomContainer_Create 0x0804f25c
#define ADDR_AtomContainer_CreateFromMemory 0x0804f644
#define ADDR_AtomContainer_FindChildById 0x08050018
#define ADDR_AtomContainer_FindChildByIndex 0x08050074
#define ADDR_AtomContainer_GetChildData 0x0804ffbc
#define ADDR_AtomContainer_Insert 0x08050220
#define ADDR_AtomContainer_Release 0x0804f29c
#define ADDR_AudibleParser_Construct 0x0812da18
#define ADDR_AudibleParser_GetInfo 0x0812d680
#define ADDR_AudibleParser_Open 0x0812d89c
#define ADDR_Audible_CodecTagParams 0x0804c0f4
#define ADDR_AudioCodec_GetRateViaOps 0x080b0618
#define ADDR_AudioCodec_Init 0x0809f274
#define ADDR_AudioCodec_InitViaOps 0x080a6bfc
#define ADDR_AudioCodec_ReadRegister 0x0809f234
#define ADDR_AudioCodec_RoundRate 0x080d9370
#define ADDR_AudioCodec_SelectOps 0x0806dbd0
#define ADDR_AudioCodec_SetAnalogPlaybackViaOps 0x080b9c7c
#define ADDR_AudioCodec_SetHeadphoneLevelViaOps 0x080ccd04
#define ADDR_AudioCodec_SetLineLevelViaOps 0x080c325c
#define ADDR_AudioCodec_SetPathViaOps 0x080cccd4
#define ADDR_AudioCodec_SetRate 0x080a78e4
#define ADDR_AudioCodec_SetRateViaOps 0x080b0640
#define ADDR_AudioCodec_SetRecordLevelViaOps 0x080beb10
#define ADDR_AudioCodec_SetRoute 0x08088b00
#define ADDR_AudioCodec_SetRouteViaOps 0x08091c38
#define ADDR_AudioCodec_SetSoundCheckViaOps 0x080b0668
#define ADDR_AudioCodec_UpdateBits 0x080ca33c
#define ADDR_AudioCodec_WriteRegister 0x080a7a68
#define ADDR_AudioDecoderSlot_Pause 0x22005e34
#define ADDR_AudioDecoderSlot_Resume 0x22005d48
#define ADDR_AudioDecoder_SelectForCodec 0x22005d80
#define ADDR_AudioMixer_EnterDiskMode 0x081a661c
#define ADDR_AudioMixer_ExitDiskMode 0x081a667c
#define ADDR_AudioMixer_Get 0x22007490
#define ADDR_AudioMixer_GetMaxOutputFrames 0x22007b50
#define ADDR_AudioMixer_GetMusicLevel 0x081a6b78
#define ADDR_AudioMixer_IsMusicActive 0x2200750c
#define ADDR_AudioMixer_MixOutputBuffer 0x22007d3c
#define ADDR_AudioMixer_ProcessBlock 0x22008088
#define ADDR_AudioMixer_ScaleStereoQ15 0x22007514
#define ADDR_AudioMixer_SetMusicActive 0x220076f0
#define ADDR_AudioMixer_SetOutputLevel 0x220077cc
#define ADDR_AudioMixer_SetOutputRate 0x220076f8
#define ADDR_AudioMixer_SetOutputRate_thunk 0x0802d210
#define ADDR_AudioMixer_SetOutputRoute 0x22007554
#define ADDR_AudioMixer_SetOutputRoute_thunk 0x0802d240
#define ADDR_AudioMixer_SetSoundCheckGain 0x22007c78
#define ADDR_AudioMixer_SetVoiceFormat 0x08118720
#define ADDR_AudioOutStateTask_Run 0x08389a04
#define ADDR_AudioOutputDevice_Construct 0x081eaaa4
#define ADDR_AudioOutputDevice_Get 0x0818d000
#define ADDR_AudioOutputDevice_SetCaptureCallback 0x081ea6d8
#define ADDR_AudioOutputDevice_SetFillCallback 0x081ea6e4
#define ADDR_AudioOutputDevice_SetFormat 0x081ea644
#define ADDR_AudioOutputDevice_SetSoundCheckGain 0x081ea6f0
#define ADDR_AudioOutputDevice_Start 0x081ea7e4
#define ADDR_AudioOutputDevice_Stop 0x081ea72c
#define ADDR_AudioOutputQueue_Get 0x22006ea8
#define ADDR_AudioOutputQueue_GetFreeBytes 0x22006f30
#define ADDR_AudioOutputQueue_GetPlayedMs 0x2200724c
#define ADDR_AudioOutputQueue_Get_thunk 0x0802d100
#define ADDR_AudioOutputQueue_HandlePlayedOut 0x22007280
#define ADDR_AudioOutputQueue_Read 0x22006b84
#define ADDR_AudioOutputQueue_Rebuild 0x220072ec
#define ADDR_AudioOutputQueue_Write 0x22006f60
#define ADDR_AudioOutputQueue_Write_thunk 0x0802d220
#define ADDR_AudioService_Get 0x081a6b14
#define ADDR_AudioService_OutputDecodedBlock 0x220050b4
#define ADDR_AudioService_PlaySound 0x081a6bc8
#define ADDR_AudioService_ReleaseAllSounds 0x081a6bb8
#define ADDR_AudioService_ReleaseSound 0x081a6ba0
#define ADDR_AudioService_SetProperty 0x220050ac
#define ADDR_AudioService_SetSpeed 0x081a6a94
#define ADDR_AudioService_StopSound 0x081a6c64
#define ADDR_AudioVoice_MixMono16 0x0811855c
#define ADDR_AudioVoice_MixMono16Resampled 0x08116cb8
#define ADDR_AudioVoice_MixMono8 0x08116f84
#define ADDR_AudioVoice_MixMono8Resampled 0x08117260
#define ADDR_AudioVoice_MixStereo16 0x08117928
#define ADDR_AudioVoice_MixStereo16Resampled 0x08117ac4
#define ADDR_AudioVoice_MixStereo8 0x08117e0c
#define ADDR_AudioVoice_MixStereo8Resampled 0x0811692c
#define ADDR_AudioVoice_Render 0x08117fb0
#define ADDR_AudioVoice_SelectFormatMixMethod 0x08117848
#define ADDR_AudioVoice_SetSpeed 0x081175bc
#define ADDR_AudioWorkerTask_Run 0x081d5004
#define ADDR_AudioWorker_Get 0x081d4c44
#define ADDR_AudioWorker_IsQueueEmpty 0x08395074
#define ADDR_AudioWorker_QueueLoad 0x081d4c08
#define ADDR_AudioWorker_QueuePause 0x081d50cc
#define ADDR_AudioWorker_QueuePlay 0x081d513c
#define ADDR_AudioWorker_QueueResume 0x081d5104
#define ADDR_AudioWorker_QueueSeek 0x081d5054
#define ADDR_AudioWorker_QueueStop 0x081d5094
#define ADDR_AudioWorker_StartTask 0x081d4ca4
#define ADDR_AudioWorker_WaitUntilIdle 0x081d4c74
#define ADDR_Audio_AcquirePCMReadDescriptor 0x082025fc
#define ADDR_Audio_AcquirePCMWriteBuffer 0x0820250c
#define ADDR_Audio_AssignDecodedStream 0x0815d10c
#define ADDR_Audio_BindPCMDoubleBuffers 0x0820264c
#define ADDR_Audio_CommitPCMWriteBuffer 0x08202564
#define ADDR_Audio_FillOutputBuffer 0x22007840
#define ADDR_Audio_GetDiagnosticWavCapture 0x0813e814
#define ADDR_Audio_GetOutputFrames 0x0818cb68
#define ADDR_Audio_GetOutputRoute 0x0818cfc8
#define ADDR_Audio_GetPCMBufferManager 0x08202454
#define ADDR_Audio_GetVolumeExposureSeconds 0x081a6880
#define ADDR_Audio_InitEffectsChain 0x0818ced8
#define ADDR_Audio_OutputDecodedBlock 0x0815d064
#define ADDR_Audio_ProcessEffectsAndOutput 0x0818cbe0
#define ADDR_Audio_ReleasePCMReadBuffer 0x082026a0
#define ADDR_Audio_RepositionDecoder 0x220054c8
#define ADDR_Audio_ResampleMonoS16 0x081dcf4c
#define ADDR_Audio_ResampleStereoS16 0x081dcd8c
#define ADDR_Audio_SetEQPreset 0x0818ca70
#define ADDR_Audio_SetInputFrames 0x0818ca7c
#define ADDR_Audio_SetOutputFormat 0x0818ca88
#define ADDR_Audio_SetOutputLevel 0x081a66c0
#define ADDR_Audio_SetPlaybackSource 0x081a64c4
#define ADDR_Audio_SetPostEffectsGainQ15 0x0818cec0
#define ADDR_Audio_SetProperty 0x0815cff4
#define ADDR_Audio_SetResamplerRateRatio 0x081dd078
#define ADDR_Audio_SetSourceFormat 0x0818cdf0
#define ADDR_Audio_SetSpeed 0x0818cb4c
#define ADDR_Audio_StartDiagnosticWavCapture 0x0813e89c
#define ADDR_Audio_StartStream 0x220056f0
#define ADDR_Audio_StopDiagnosticWavCapture 0x0813e888
#define ADDR_AudiobookChapters_SelectRow 0x08231bb0
#define ADDR_AudiobookSettings_ApplyChoice 0x0821a9c0
#define ADDR_AudiobookSettings_HandleEvent 0x0821ab1c
#define ADDR_Audiobooks_BuildAndShowContextualMenu 0x0822ac40
#define ADDR_BGRA8888_ToRgb565 0x080bf388
#define ADDR_BGRA8888_ToYuv420 0x080dae84
#define ADDR_BTree_GetNode 0x08048eb4
#define ADDR_BTree_Open 0x080369d4
#define ADDR_BTree_ReleaseNode 0x0805971c
#define ADDR_BTree_SearchRecord 0x08036e70
#define ADDR_BacklightDriver_Enable 0x0813090c
#define ADDR_BacklightDriver_SetLevel 0x081308f4
#define ADDR_Backlight_BrightnessToPercent 0x080db94c
#define ADDR_Backlight_Get 0x08148a74
#define ADDR_Backlight_GetState 0x0814ed04
#define ADDR_Backlight_SetLevel 0x08148b40
#define ADDR_Backlight_SetState 0x0814ed14
#define ADDR_BankResourceService_Construct 0x08193f74
#define ADDR_BankResourceService_GetResource 0x08193ea4
#define ADDR_BankResourceService_RegisterBank 0x08193e6c
#define ADDR_BankResourceService_SelectBank 0x08193f34
#define ADDR_BankResourceService_SetResource 0x08193edc
#define ADDR_Base64_DecodeInPlace 0x0826ae68
#define ADDR_Base64_Encode 0x0826af2c
#define ADDR_BatteryGauge_GetLevel 0x081dc03c
#define ADDR_Battery_AdcToMillivolts 0x082dbf80
#define ADDR_Battery_GetChargeFraction 0x08046624
#define ADDR_Battery_GetMillivolts 0x0825132c
#define ADDR_Battery_IsPmuReg1aBit0Set 0x08047480
#define ADDR_Battery_RawToStep 0x082b2f9c
#define ADDR_Battery_ReadAdc 0x082b33c0
#define ADDR_Battery_ReadStep 0x082b339c
#define ADDR_Big5_AppendUtf16 0x080dbff0
#define ADDR_BitSet_AddUtf8 0x0826b294
#define ADDR_BitSet_Clear 0x0826b1b0
#define ADDR_BitSet_Contains 0x0829b908
#define ADDR_BitSet_Destroy 0x0826b26c
#define ADDR_BitSet_Init 0x0826b22c
#define ADDR_BitSet_Set 0x0826b0ec
#define ADDR_BitmapCache_Draw 0x0828fbb0
#define ADDR_BitmapCache_DrawOnBaseline 0x0828ffac
#define ADDR_BitmapCache_GetRect 0x0828fd74
#define ADDR_BitmapCache_Init 0x08119d54
#define ADDR_BitmapCache_Load 0x0828fdc0
#define ADDR_BitmapDigitsView_CreateFromDescriptor 0x081a92e0
#define ADDR_BitmapShowcaseView_BeforeFrame 0x081d1a60
#define ADDR_BitmapShowcaseView_BeforeFrame_thunk 0x082a010c
#define ADDR_BitmapShowcaseView_CreateStep 0x081d0f34
#define ADDR_BitmapShowcaseView_LoadNext 0x081d124c
#define ADDR_BitmapShowcaseView_SetStepPixels 0x081d1b98
#define ADDR_BitmapShowcaseView_ShowNext 0x081d1838
#define ADDR_BitmapView_Draw 0x0810012c
#define ADDR_BitmapView_InvalidateBitmap 0x081000bc
#define ADDR_BitmapView_LoadBitmap 0x08100020
#define ADDR_BitmapView_SizeToBitmap 0x080fff4c
#define ADDR_Bitmap_AllocatePixels 0x081039c8
#define ADDR_Bitmap_Construct 0x08103e8c
#define ADDR_Bitmap_ConstructWithBounds 0x08103c90
#define ADDR_Bitmap_Destroy 0x08103ee0
#define ADDR_Bitmap_LoadResource 0x08103984
#define ADDR_Bitmap_SetFromArtworkSessionImage 0x08261c34
#define ADDR_Blit_BlendAlpha 0x08073394
#define ADDR_Blit_ConvertFormat 0x080a7c14
#define ADDR_Blit_CopyRows 0x080e160c
#define ADDR_BlockCacheClient_CancelPending 0x081f2988
#define ADDR_BlockCacheClient_ReturnBlock 0x081f2888
#define ADDR_BlockCacheClient_SetDesiredBytes 0x081f1f50
#define ADDR_BlockCacheClients_Get 0x081afe58
#define ADDR_BlockCacheClients_Resume 0x081afb0c
#define ADDR_BlockCacheClients_Suspend 0x081afc18
#define ADDR_BlockCache_AddBlocks 0x081804e8
#define ADDR_BlockCache_CountPendingClients 0x08180840
#define ADDR_BlockCache_DecrementPendingClientCount 0x08180644
#define ADDR_BlockCache_Get 0x08180830
#define ADDR_BlockCache_GetAssignedBlockCount 0x08180690
#define ADDR_BlockCache_GetBlockBytes 0x0817fd4c
#define ADDR_BlockCache_GetTotalBlocks 0x08180628
#define ADDR_BlockCache_Grow 0x080ca238
#define ADDR_BlockCache_IncrementPendingClientCount 0x08180700
#define ADDR_BlockCache_PostClientRequest 0x0817fd9c
#define ADDR_BlockCache_PostRebalance 0x0817fd68
#define ADDR_BlockCache_PostWaitPending 0x0817fdd0
#define ADDR_BlockCache_PushFreeBlock 0x081801a4
#define ADDR_BlockCache_Trim 0x080cd16c
#define ADDR_BlockList_Erase 0x083cc960
#define ADDR_BrightnessController_HandleEvent 0x081ec9d4
#define ADDR_BrightnessController_HandleWheel 0x081ec864
#define ADDR_BrowserValue_Destroy 0x0824f60c
#define ADDR_BrowserValue_InitEmpty 0x0824f5e4
#define ADDR_BufferedFile_GetPosition 0x08037f98
#define ADDR_BuiltinFont_GetFont 0x08294840
#define ADDR_ButtonEvent_GetUIKeyCode 0x0829b978
#define ADDR_CEATA_Close 0x083606d4
#define ADDR_CEATA_EnableInterrupts 0x08361058
#define ADDR_CEATA_FlushCache 0x0836072c
#define ADDR_CEATA_GetCommandError 0x080b9b1c
#define ADDR_CEATA_GetPowerState 0x08360820
#define ADDR_CEATA_HandleInterrupt 0x08360c04
#define ADDR_CEATA_Identify 0x08360848
#define ADDR_CEATA_Init 0x08360afc
#define ADDR_CEATA_Open 0x08360c2c
#define ADDR_CEATA_ReadRegister 0x080cc4e0
#define ADDR_CEATA_ReadRegisters 0x0808e024
#define ADDR_CEATA_ReadSectors 0x08360d38
#define ADDR_CEATA_ResetDrive 0x0836083c
#define ADDR_CEATA_SendCommand 0x080d0d68
#define ADDR_CEATA_SetPower 0x083610d8
#define ADDR_CEATA_SoftReset 0x0809e8b4
#define ADDR_CEATA_Standby 0x083612cc
#define ADDR_CEATA_StartDrive 0x08069e7c
#define ADDR_CEATA_StopTransfer 0x0808dfa4
#define ADDR_CEATA_WaitInterrupt 0x08361384
#define ADDR_CEATA_WaitReady 0x080c3128
#define ADDR_CEATA_WriteRegister 0x080cc52c
#define ADDR_CEATA_WriteRegisters 0x08095e3c
#define ADDR_CEATA_WriteSectors 0x083613c4
#define ADDR_CalendarDates_Contains 0x08193dd0
#define ADDR_CalendarDayCell_Draw 0x081bff58
#define ADDR_CalendarDay_Construct 0x081ed1c8
#define ADDR_CalendarEventArray_Get 0x083ccbfc
#define ADDR_CalendarEvent_FindOccurrence 0x08291ddc
#define ADDR_CalendarEvent_FindRepeat 0x08291f54
#define ADDR_CalendarEvent_OccursOn 0x08291c5c
#define ADDR_CalendarEvent_Repeats 0x08291c30
#define ADDR_CalendarEvent_ToEventZone 0x082921b4
#define ADDR_CalendarEvent_ToLocal 0x08292210
#define ADDR_CalendarRange_ContainsDay 0x08292794
#define ADDR_CalendarRange_Overlaps 0x082927b4
#define ADDR_CalendarService_Get 0x0811cc70
#define ADDR_CalendarService_IsLoading 0x0811bd14
#define ADDR_CalendarService_Load 0x0811b920
#define ADDR_CalendarService_LoadToDos 0x0811bf68
#define ADDR_CalendarService_SelectCalendar 0x0811bda0
#define ADDR_CalendarService_SelectDay 0x0811d4bc
#define ADDR_CalendarService_SelectEvent 0x0811b9e8
#define ADDR_CalendarService_SetStore 0x0811d28c
#define ADDR_CalendarStore_GetCalendar 0x08290724
#define ADDR_CalendarStore_GetCount 0x08290784
#define ADDR_CalendarToDoArray_Get 0x083cd5ac
#define ADDR_CalendarView_DrawClipped 0x081363fc
#define ADDR_CalendarZone_RefreshLocalOffset 0x08135c68
#define ADDR_Calendar_CollectEvents 0x0827b1f8
#define ADDR_Calendar_HasEventOnDay 0x0827b140
#define ADDR_Calendar_IsLeapYear 0x080695d4
#define ADDR_CapacityView_CreateFromDescriptor 0x081d587c
#define ADDR_CapacityView_Draw 0x08137738
#define ADDR_CapacityView_LoadSegments 0x081370f4
#define ADDR_CatalogRecord_Destroy 0x081b55fc
#define ADDR_CatalogRecord_Init 0x081b55cc
#define ADDR_Catalog_Lookup 0x0804671c
#define ADDR_Catalog_ReadFolderEntry 0x08046b64
#define ADDR_CenterWipeTransition_Construct 0x0814e194
#define ADDR_ChapterData_AddChapter 0x08039a1c
#define ADDR_ChapterData_CopyName 0x08039854
#define ADDR_ChapterData_CopyValueAt 0x08039650
#define ADDR_ChapterData_Create 0x08039750
#define ADDR_ChapterData_CreateFromBlob 0x080397c4
#define ADDR_ChapterData_Destroy 0x0809f5dc
#define ADDR_ChapterData_FindChapterAt 0x080cd184
#define ADDR_ChapterData_GetFlags 0x08039954
#define ADDR_ChapterData_ReadHeader 0x080bb01c
#define ADDR_ChapterData_Release 0x08039a28
#define ADDR_ChapterIndex_Build 0x080d8764
#define ADDR_ChapterIndex_FindAt 0x080db8dc
#define ADDR_Charger_GetKind 0x082b303c
#define ADDR_Charger_GetState 0x082b3094
#define ADDR_Charger_SetEnabled 0x082b3414
#define ADDR_ChargingScreen_Create 0x081c05f8
#define ADDR_ClickSounds_Apply 0x081f3720
#define ADDR_Clicker_PlayClick 0x0806364c
#define ADDR_Clicker_PlayClick_thunk 0x081b0d48
#define ADDR_ClockGate_IsOn 0x083618f8
#define ADDR_ClockGate_Set 0x22000318
#define ADDR_ClockGate_Set_thunk 0x0802cf10
#define ADDR_Clock_Add 0x08030ed0
#define ADDR_Clock_BusyWaitMicroseconds 0x22001f78
#define ADDR_Clock_BusyWaitMilliseconds 0x22001f38
#define ADDR_Clock_GetMicroseconds 0x0804b7ac
#define ADDR_Clock_GetMilliseconds 0x08262f74
#define ADDR_Clock_HasElapsed 0x22001ee8
#define ADDR_Clock_HasElapsedMilliseconds 0x22001f04
#define ADDR_Clock_ReadMicroseconds 0x0807bffc
#define ADDR_Clock_SetDayOfYear 0x080cc1ac
#define ADDR_Clock_SetMonthDay 0x080cc204
#define ADDR_ColorFadeTransition_Construct 0x08104014
#define ADDR_ComposersController_SelectRow 0x082288a4
#define ADDR_CompositeView_DrawClipped 0x0814da34
#define ADDR_CompositeView_FitChildren 0x0814d634
#define ADDR_CompositeView_HandleChildLayoutRequest 0x0814d288
#define ADDR_CompositeView_Layout 0x0814cdf0
#define ADDR_CompositeView_LayoutChildren 0x0814d7a0
#define ADDR_CompositeView_SetBounds 0x0814ddcc
#define ADDR_CompositeView_UpdateVisibleBounds 0x0814d5a0
#define ADDR_Compositor_BeginFrame 0x0826df0c
#define ADDR_Compositor_PresentLayers 0x0826e0c0
#define ADDR_Compositor_TakeDirtyWindow 0x0826df20
#define ADDR_Condition_Broadcast 0x08074790
#define ADDR_Condition_Init 0x080e2ba8
#define ADDR_Condition_Signal 0x080bb928
#define ADDR_Condition_Wait 0x080e2bbc
#define ADDR_Condition_WaitTimeout 0x080cde64
#define ADDR_Condition_WaitTimeoutCore 0x08074870
#define ADDR_ContactArray_Get 0x083ccbcc
#define ADDR_ContactFieldRows_GetIndexedResource 0x08222ce0
#define ADDR_ContactFieldRows_GetResource 0x08222c90
#define ADDR_ContactFieldRows_Set 0x08222e80
#define ADDR_ContactPicturePaths_Get 0x083cd778
#define ADDR_Contact_GetIndexedProperty 0x0828f7c8
#define ADDR_Contact_GetPictureLocation 0x0828f33c
#define ADDR_Contact_GetProperty 0x081193cc
#define ADDR_Contact_SetPictureLocation 0x08119330
#define ADDR_ContactsLoader_ReadFile 0x08083658
#define ADDR_ContactsModel_ApplySortPreference 0x081a756c
#define ADDR_ContactsModel_BuildFields 0x081a8070
#define ADDR_ContactsModel_Clear 0x081a6d7c
#define ADDR_ContactsModel_Get 0x081a7c68
#define ADDR_ContactsModel_GetIndexedResource 0x081a7bc4
#define ADDR_ContactsModel_GetResource 0x081a7368
#define ADDR_ContactsModel_Load 0x081a6e1c
#define ADDR_ContactsModel_LoadPicture 0x081a7774
#define ADDR_ContactsModel_Select 0x081a7114
#define ADDR_ContactsModel_SelectNext 0x081a6e94
#define ADDR_ContactsModel_SelectPrevious 0x081a7478
#define ADDR_ContextMenuController_DispatchAction 0x081de6f8
#define ADDR_ContextMenuController_ForwardAction 0x081dea30
#define ADDR_ContextMenuItems_Append 0x08162390
#define ADDR_ContextMenuItems_Destroy 0x0816250c
#define ADDR_ContextMenuItems_Init 0x081624e8
#define ADDR_ContextMenuModel_Get 0x081debd0
#define ADDR_ContextMenuModel_GetIndexedProperty 0x081ded30
#define ADDR_ContextMenuModel_GetProperty 0x081dec28
#define ADDR_ContextMenuModel_GetRememberedIndex 0x081dec00
#define ADDR_ContextMenuModel_SetItems 0x081decd0
#define ADDR_ControllerRegistry_InvokeControllerFactory 0x081d58dc
#define ADDR_ControllerRegistry_InvokeScreenFactory 0x081d5a40
#define ADDR_Controller_AssignEventMap 0x08129d20
#define ADDR_Controller_CommitNavigatorProperties 0x08129ccc
#define ADDR_Controller_DispatchNamedEvent 0x0812a31c
#define ADDR_Controller_DispatchResourceEvent 0x08129df4
#define ADDR_Controller_ExecuteNavigatorAction 0x08129998
#define ADDR_Controller_FindEventBinding 0x08291934
#define ADDR_Controller_InvokeActionHandler 0x08129960
#define ADDR_CoverFlowController_Deactivate 0x08163084
#define ADDR_CoverFlowController_DispatchAction 0x08162928
#define ADDR_CoverFlowController_HandleWheel 0x08162f10
#define ADDR_CoverFlowController_Scroll 0x081628a4
#define ADDR_CoverFlowController_TransitionEnded 0x081632b4
#define ADDR_CoverFlowCover_Draw 0x08147f3c
#define ADDR_CoverFlowCover_InitializeAnimation 0x08147c44
#define ADDR_CoverFlowCover_InitializeBeside 0x0814828c
#define ADDR_CoverFlowCover_MoveBackToNowPlaying 0x081484bc
#define ADDR_CoverFlowCover_MoveOut 0x08147db0
#define ADDR_CoverFlowCover_MoveToNowPlaying 0x081486d0
#define ADDR_CoverFlowCover_Retarget 0x08148060
#define ADDR_CoverFlowCover_SetEndFromPlace 0x081483c0
#define ADDR_CoverFlowCover_StartFromCurrent 0x08147b00
#define ADDR_CoverFlowCover_TurnToBack 0x08148198
#define ADDR_CoverFlowCover_TurnToFront 0x08148344
#define ADDR_CoverFlowEdges_SmoothCenter 0x0826a44c
#define ADDR_CoverFlowEdges_SmoothSide 0x0826a4d0
#define ADDR_CoverFlowList_Draw 0x080ec764
#define ADDR_CoverFlowList_Scroll 0x080ec8ec
#define ADDR_CoverFlowModel_Construct 0x082751f4
#define ADDR_CoverFlowModel_GetIndexedProperty 0x08274fd8
#define ADDR_CoverFlowModel_GetInstance 0x08274e84
#define ADDR_CoverFlowModel_SelectAlbum 0x08274e94
#define ADDR_CoverFlowScreen_HandleEvent 0x0839a920
#define ADDR_CoverFlowView_Draw 0x08138154
#define ADDR_CoverFlowView_RenderFrame 0x081380a0
#define ADDR_CoverFlowView_Scroll 0x08138050
#define ADDR_CoverFlowView_UpdateActiveState 0x0813818c
#define ADDR_CppString_Destroy 0x083cf7d4
#define ADDR_CppString_Init 0x083cf82c
#define ADDR_CppString_InitBytes 0x083cf87c
#define ADDR_CpuSpeed_Apply 0x220029ac
#define ADDR_CpuSpeed_Apply_thunk 0x0802d218
#define ADDR_CpuSpeed_Boost 0x2200443c
#define ADDR_CpuSpeed_Boost_jump 0x08083218
#define ADDR_CpuSpeed_Boost_thunk 0x0802d060
#define ADDR_CpuSpeed_RunGovernor 0x22002a58
#define ADDR_CpuSpeed_SetBusDividers 0x08361724
#define ADDR_CpuSpeed_SetCoreVoltage 0x082dc41c
#define ADDR_CpuSpeed_SetLevel 0x2200284c
#define ADDR_CpuSpeed_SetRequest 0x22004470
#define ADDR_CpuSpeed_SetRequest_thunk 0x0802d110
#define ADDR_CpuSpeed_StepFaster 0x22004538
#define ADDR_CpuSpeed_StepSlower 0x22004454
#define ADDR_Cpu_HaltWithClocksOff 0x22002dcc
#define ADDR_Crc32Msb_BuildTable 0x0806a364
#define ADDR_CrossFadeTransition_Construct 0x0816380c
#define ADDR_DMA_ConfigureChannel 0x22008468
#define ADDR_DMA_ConfigureChannel_thunk 0x0802d120
#define ADDR_DMA_Copy 0x22008580
#define ADDR_DMA_FillWords 0x220081e0
#define ADDR_DMA_HandleInterrupt 0x220027cc
#define ADDR_DMA_PrepareTransfer 0x2200491c
#define ADDR_DMA_ReleaseChannel 0x220086a0
#define ADDR_DMA_StartTransfer 0x22004a40
#define ADDR_DMA_StartTransferCircular 0x22008710
#define ADDR_DMA_StartTransferOnce 0x220086ec
#define ADDR_DMA_StopChannel 0x22008170
#define ADDR_DMA_WaitChannel 0x22008734
#define ADDR_DaisyView_BeforeFrame 0x0819411c
#define ADDR_DaisyView_BeforeFrame_thunk 0x082a00f4
#define ADDR_DaisyView_Construct 0x0819428c
#define ADDR_DaisyView_CreateFromDescriptor 0x081940ac
#define ADDR_DaisyView_Draw 0x0819415c
#define ADDR_DaisyView_HandleVisibleChange 0x0819425c
#define ADDR_DataAbortVector 0x0802dd40
#define ADDR_DataCache_CleanAll 0x0802ce00
#define ADDR_DataCache_CleanInvalidateAll 0x0802ce34
#define ADDR_DataCache_CleanInvalidateRange 0x08039d38
#define ADDR_DataCache_CleanLine 0x0802cdf0
#define ADDR_DataCache_CleanRange 0x08039d70
#define ADDR_DataCache_InvalidateRange 0x0804e940
#define ADDR_DateFormat_AddGlyphs 0x08290ee8
#define ADDR_DateTimeScreen_Activate 0x0818ee44
#define ADDR_DateTimeScreen_Deactivate 0x0818eec0
#define ADDR_DateTimeSettings_CommitDate 0x081f9f4c
#define ADDR_DateTimeSettings_Get 0x081fa208
#define ADDR_DateTimeSettings_SelectTimeZone 0x081f9ec8
#define ADDR_DateTimeSettings_Toggle24HourClock 0x081fa0f8
#define ADDR_DateTimeSettings_ToggleDaylightSaving 0x081fa190
#define ADDR_DateTimeSettings_ToggleTimeInTitle 0x081fa144
#define ADDR_DateTime_Compare 0x08088cbc
#define ADDR_DateTime_FormatEnglish 0x0807beec
#define ADDR_DateTime_FormatEnglishRecent 0x080bfa00
#define ADDR_DateTime_FromDayNumber 0x08073cc0
#define ADDR_DateTime_FromFat 0x0809f90c
#define ADDR_DateTime_FromHfs 0x0809fb30
#define ADDR_DateTime_FromUnixSeconds 0x0808b694
#define ADDR_DateTime_GetCurrent 0x0809ba6c
#define ADDR_DateTime_ToDayNumber 0x08073c2c
#define ADDR_DateTime_ToFields 0x0806b1b4
#define ADDR_DateTime_ToHfsSeconds 0x0809ff40
#define ADDR_DateTime_ToUnixSeconds 0x08088dfc
#define ADDR_DebugMenu_CreateProvider 0x0812b23c
#define ADDR_DebugOptions_Load 0x081c8b48
#define ADDR_DebugOptions_ReadDemoMode 0x081c878c
#define ADDR_DebugOptions_ReadEnableLogging 0x081c9450
#define ADDR_DebugOptions_ReadEnableOptions 0x081c950c
#define ADDR_DebugOptions_ReadLock 0x081c8908
#define ADDR_DebugOptions_ReadPowerPrints 0x081c9048
#define ADDR_DebugOptions_ReadUsbSwapConfigs 0x081c9a0c
#define ADDR_DebugOptions_Reset 0x081c8500
#define ADDR_DemoMode_PlayDemoSong 0x080f3d48
#define ADDR_DigitalAudio_ChooseRate 0x0824fd18
#define ADDR_DirectoryIterator_Destroy 0x081e5928
#define ADDR_DirectoryIterator_Init 0x081e57dc
#define ADDR_DirectoryIterator_Next 0x081e54e8
#define ADDR_Directory_CreateWithParents 0x08090840
#define ADDR_DiskClient_OnGranted 0x081d8248
#define ADDR_DiskClient_Yield 0x081d8258
#define ADDR_DiskDeviceMedia_FlushCache 0x0826fec4
#define ADDR_DiskDeviceMedia_PowerUp 0x0826ff5c
#define ADDR_DiskDevice_FlushCache 0x081433bc
#define ADDR_DiskDevice_Get 0x081e7a7c
#define ADDR_DiskDevice_GetBlockBytes 0x081432b4
#define ADDR_DiskDevice_GetLastBlock 0x08143584
#define ADDR_DiskDevice_PowerDown 0x081432ec
#define ADDR_DiskDevice_PowerUp 0x08143548
#define ADDR_DiskDevice_ReadSectors 0x08143710
#define ADDR_DiskDevice_WriteSectors 0x08143820
#define ADDR_DiskHoldTask_Run 0x08389b1c
#define ADDR_DiskHold_IsAnyHeld 0x0803cfd0
#define ADDR_DiskMedia_ExecuteCommand 0x08279fac
#define ADDR_DiskMedia_ReadBlocks 0x0827a1e8
#define ADDR_DiskMedia_WriteBlocks 0x0827a2b4
#define ADDR_DiskModeController_Activate 0x0814e58c
#define ADDR_DiskModeController_Construct 0x0814e894
#define ADDR_DiskModeController_CreateNamed 0x0814e570
#define ADDR_DiskModeController_CreateScreen 0x0814e7d8
#define ADDR_DiskModeController_Deactivate 0x0814e698
#define ADDR_DiskModeController_Destroy 0x0814e8e4
#define ADDR_DiskModeController_HandleActivity 0x0814e844
#define ADDR_DiskModeController_HandleBusyActivity 0x0814e860
#define ADDR_DiskModeController_HandleEvent 0x0814e880
#define ADDR_DiskModeController_HandleTimer 0x0814e6f8
#define ADDR_DiskModeController_ShouldSync 0x0814e470
#define ADDR_DiskModeController_ShowConnected 0x0814e790
#define ADDR_DiskModeController_ShowDisconnected 0x0814e82c
#define ADDR_DiskModeController_ShowLoading 0x0814e6e0
#define ADDR_DiskModeController_StartSyncing 0x0814e4d0
#define ADDR_DiskModeController_SwitchToConnected 0x0814e5c0
#define ADDR_DiskModeModel_Create 0x0814ebcc
#define ADDR_DiskModeModel_Destroy 0x0814ec50
#define ADDR_DiskModeModel_GetProperty 0x0814e934
#define ADDR_DiskModeModel_IsBusy 0x0814eb6c
#define ADDR_DiskModeModel_NoteActivity 0x0814e6c8
#define ADDR_DiskModeModel_NotifyProgress 0x0814eb54
#define ADDR_DiskModeModel_NotifySyncArrows 0x0814ead0
#define ADDR_DiskModeModel_NotifyText 0x0814eaec
#define ADDR_DiskModeModel_SetProgressMaximum 0x0814ea7c
#define ADDR_DiskModeModel_SetProgressValue 0x0814ea94
#define ADDR_DiskMode_ClientsAllowEntry 0x081c7acc
#define ADDR_DiskMode_ClientsAllowRequest 0x081c79e4
#define ADDR_DiskPort_Init 0x0827a474
#define ADDR_DiskPort_SetPower 0x0827a34c
#define ADDR_DiskPowerTask_Run 0x08389a70
#define ADDR_DiskReaderTask_Run 0x0807bb30
#define ADDR_DiskReader_Construct 0x081489d0
#define ADDR_DiskReader_Get 0x08148924
#define ADDR_DiskReader_SetRunning 0x08251364
#define ADDR_DiskReader_Start 0x081489a4
#define ADDR_DiskReader_Stop 0x08148980
#define ADDR_Disk_CheckBatteryVoltage 0x082b2ee0
#define ADDR_Disk_FlushCache 0x082b3524
#define ADDR_Disk_GetBlockBytes 0x082b358c
#define ADDR_Disk_GetBlockCount 0x082b359c
#define ADDR_Disk_GetCachedFreeBytes 0x0804b14c
#define ADDR_Disk_GetFreeBytes 0x0804b124
#define ADDR_Disk_GetPowerState 0x082b3630
#define ADDR_Disk_GetSectorBytes 0x080dc244
#define ADDR_Disk_GetStorageKind 0x082b31ec
#define ADDR_Disk_GetTotalBytes 0x0804b108
#define ADDR_Disk_HasExternalPower 0x082b3960
#define ADDR_Disk_InitAndOpen 0x082b36b0
#define ADDR_Disk_Open 0x082b3708
#define ADDR_Disk_ReadBlocks 0x082b3820
#define ADDR_Disk_ResetDrive 0x082b3674
#define ADDR_Disk_SelectDriver 0x080d9d40
#define ADDR_Disk_SetPower 0x082b3754
#define ADDR_Disk_Standby 0x082b3874
#define ADDR_Disk_WriteBlocks 0x082b38e0
#define ADDR_DisplayLayerConfig_Init 0x08115920
#define ADDR_DisplayLayer_AllocateSurfaces 0x08115454
#define ADDR_DisplayLayer_Commit 0x08114be4
#define ADDR_DisplayLayer_Configure 0x08115c94
#define ADDR_DisplayLayer_Disable 0x08115c24
#define ADDR_DisplayLayer_Enable 0x08115bd8
#define ADDR_DisplayLayer_GetDrawSurface 0x0811506c
#define ADDR_DisplayLayer_HoldSurface 0x08115a60
#define ADDR_DisplayLayer_Lock 0x08115bc0
#define ADDR_DisplayLayer_PopState 0x081152a8
#define ADDR_DisplayLayer_PushState 0x081157bc
#define ADDR_DisplayLayer_ReleaseHeldSurface 0x08115a1c
#define ADDR_DisplayLayer_ReleaseSurfaces 0x081153b0
#define ADDR_DisplayLayer_SetAlpha 0x081150b4
#define ADDR_DisplayLayer_SetPlanes 0x081151d4
#define ADDR_DisplayLayer_SetRects 0x081150c4
#define ADDR_DisplayLayer_SetSurface 0x08114f68
#define ADDR_DisplayLayer_ShowPlanes 0x08114fe0
#define ADDR_DisplayLayer_Unlock 0x08115c0c
#define ADDR_DisplayLayer_UseLayerAlpha 0x08115b9c
#define ADDR_DisplayLayer_UsePixelAlpha 0x08115bac
#define ADDR_DisplayPipe_ConfigureWindow 0x08143c30
#define ADDR_DisplayPipe_FitVideoWindow 0x08144854
#define ADDR_DisplayPipe_Get 0x0814435c
#define ADDR_DisplayPipe_GetWindowPlanes 0x081444bc
#define ADDR_DisplayPipe_HandleSyncInterrupt 0x08144488
#define ADDR_DisplayPipe_Init 0x08144158
#define ADDR_DisplayPipe_OnSyncInterrupt 0x080cc2b4
#define ADDR_DisplayPipe_Open 0x08144e04
#define ADDR_DisplayPipe_RequestFrame 0x08144d44
#define ADDR_DisplayPipe_RestoreRegisters 0x081443b8
#define ADDR_DisplayPipe_SaveRegisters 0x08143bd8
#define ADDR_DisplayPipe_SetBackgroundColor 0x08144818
#define ADDR_DisplayPipe_SetGammaTables 0x08088abc
#define ADDR_DisplayPipe_SetOrder 0x0814482c
#define ADDR_DisplayPipe_SetSyncInterrupt 0x08144d50
#define ADDR_DisplayPipe_SetVideoFit 0x08144848
#define ADDR_DisplayPipe_SetVideoFullScreen 0x08144db4
#define ADDR_DisplayPipe_SetWindowAlpha 0x08144410
#define ADDR_DisplayPipe_SetWindowBlendMode 0x0814472c
#define ADDR_DisplayPipe_SetWindowEnable 0x081440b8
#define ADDR_DisplayPipe_SetWindowSource 0x081445cc
#define ADDR_DisplayPipe_StartFrame 0x08144d38
#define ADDR_DisplayPipe_WriteBlendRegister 0x080ca2f0
#define ADDR_DisplayPipe_WriteVideoTransform 0x080d6f90
#define ADDR_DisplaySurface_Create 0x080fb888
#define ADDR_DisplaySurface_Fill 0x080fb8fc
#define ADDR_DisplaySurface_GetPlane 0x0828e2c8
#define ADDR_DisplaySurface_SetPlanes 0x080fb7bc
#define ADDR_DisplaySurface_SetReleased 0x080fb85c
#define ADDR_DisplaySurface_WaitReleased 0x080fb8c8
#define ADDR_DmaChannel_Configure 0x080eceb4
#define ADDR_DmaChannel_Construct 0x080ecff8
#define ADDR_DmaChannel_SetBurst 0x080ecfe8
#define ADDR_DmaChannel_SetWidth 0x080ecff0
#define ADDR_Double_Add 0x083e1bfc
#define ADDR_Double_Divide 0x083e1f08
#define ADDR_Double_FromInt 0x083e25d8
#define ADDR_Double_FromUnsigned 0x083e2684
#define ADDR_Double_Multiply 0x083e2718
#define ADDR_Double_Subtract 0x083e2d6c
#define ADDR_Double_ToInt 0x083e24a0
#define ADDR_Duration_Format 0x0810b9bc
#define ADDR_Duration_FormatUtf8 0x0810bae4
#define ADDR_EAppBlockManager_HandleMessage 0x0819d67c
#define ADDR_EAppBlocks_Acquire 0x0819d870
#define ADDR_EAppBlocks_Release 0x0819d40c
#define ADDR_EGL_StoreSurfaceWord 0x082c1b74
#define ADDR_EQSetting_SelectCurrentRow 0x08100d88
#define ADDR_EQ_GetPresetCount 0x0807b7a4
#define ADDR_EQ_InitThreeBiquadState 0x08273858
#define ADDR_EQ_LoadPresetCoefficients 0x082734c0
#define ADDR_EQ_MenuIndexToNameId 0x080cda0c
#define ADDR_EQ_MenuIndexToSettingsId 0x0807bf94
#define ADDR_EQ_ProcessBiquadStereoS16 0x08273658
#define ADDR_EQ_ProcessThreeBiquadsInPlace 0x082737fc
#define ADDR_EQ_ResetAllBiquadStates 0x08273630
#define ADDR_EQ_ResetBiquadState 0x08273594
#define ADDR_EQ_SetDspPreset 0x082735c4
#define ADDR_EQ_SetSampleRate 0x082735f4
#define ADDR_EQ_SettingsIdToDspPreset 0x080b28a0
#define ADDR_EQ_SettingsIdToMenuIndex 0x080bb460
#define ADDR_EULimitConfirmation_Activate 0x0822322c
#define ADDR_EULimitConfirmation_ApplyChoice 0x08223264
#define ADDR_EULimitConfirmation_Create 0x08223210
#define ADDR_EULimitConfirmation_CreateForScreen 0x082232f8
#define ADDR_EULimitConfirmation_HandleEvent 0x08223350
#define ADDR_EndOfStreamTask_Run 0x220047d0
#define ADDR_EucCn_AppendUtf16 0x080dbbe4
#define ADDR_EucKr_AppendUtf16 0x080d1be4
#define ADDR_EventLog_CountRecord 0x0825b0fc
#define ADDR_EventLog_FlushBinary 0x0825b49c
#define ADDR_EventLog_Get 0x0825b0cc
#define ADDR_EventLog_GetChannelName 0x0825b188
#define ADDR_EventLog_GetEventName 0x0825ceb4
#define ADDR_EventLog_Post 0x0825ce40
#define ADDR_EventLog_SetEnabled 0x0825cc58
#define ADDR_EventLog_StartAccepting 0x0825b17c
#define ADDR_EventLog_WriteReports 0x0825c138
#define ADDR_EventManager_AddRouter 0x0812187c
#define ADDR_EventManager_AllocEvent 0x081212b8
#define ADDR_EventManager_CountFreeEvents 0x08121734
#define ADDR_EventManager_ForwardMessage 0x081213a4
#define ADDR_EventManager_FreeEvent 0x081214d4
#define ADDR_EventManager_Init 0x0812113c
#define ADDR_EventManager_PostMessage 0x08121764
#define ADDR_EventManager_Run 0x081217ec
#define ADDR_EventMessage_ReceiveWait 0x081218fc
#define ADDR_EventMessage_TryReceive 0x0812157c
#define ADDR_EventRecipient_Construct 0x0810640c
#define ADDR_EventRecipient_PostEvent 0x081062ac
#define ADDR_EventTimer_Init 0x0812197c
#define ADDR_Event_Construct 0x0825d3d4
#define ADDR_Event_Signal 0x0802cfa8
#define ADDR_ExtrasDatabase_GetPath 0x08295764
#define ADDR_ExtrasMenu_DispatchAction 0x0811a664
#define ADDR_FT_Activate_Size 0x08040f88
#define ADDR_FT_Add_Module 0x08041030
#define ADDR_FT_DivFix 0x080413f0
#define ADDR_FT_Done_Face 0x0804147c
#define ADDR_FT_Done_Size 0x08041548
#define ADDR_FT_Get_Char_Index 0x080415ec
#define ADDR_FT_Get_Module 0x0804161c
#define ADDR_FT_Get_Next_Char 0x08041694
#define ADDR_FT_Init_FreeType 0x08041b30
#define ADDR_FT_Load_Glyph 0x08041cc8
#define ADDR_FT_MulDiv 0x080422c4
#define ADDR_FT_MulFix 0x080423e8
#define ADDR_FT_New_Face 0x08042464
#define ADDR_FT_New_Library 0x08042620
#define ADDR_FT_New_Size 0x080426e0
#define ADDR_FT_Open_Face 0x080427d4
#define ADDR_FT_Outline_Get_CBox 0x08042fd0
#define ADDR_FT_Outline_Translate 0x08043228
#define ADDR_FT_Render_Glyph 0x08043764
#define ADDR_FT_Set_Char_Size 0x08043d1c
#define ADDR_FT_Stream_ExtractFrame 0x08044118
#define ADDR_FT_Stream_Open 0x08044454
#define ADDR_FT_Stream_ReleaseFrame 0x08044dd4
#define ADDR_FadingTextView_DrawString 0x08138754
#define ADDR_FairPlay_DecryptBuffer 0x080632a4
#define ADDR_FairPlay_ReleaseContextAdapter 0x0804bbbc
#define ADDR_FairPlay_VerifyGameFileAndCreateContext 0x082cdef4
#define ADDR_FatVolume_CloseDirectory 0x081b2d70
#define ADDR_FatVolume_Construct 0x081b3ca4
#define ADDR_FatVolume_DeleteFile 0x081b2478
#define ADDR_FatVolume_GetError 0x08294704
#define ADDR_FatVolume_GetFreeKilobytes 0x081b2e74
#define ADDR_FatVolume_GetTimes 0x081b2668
#define ADDR_FatVolume_GetTotalKilobytes 0x081b3214
#define ADDR_FatVolume_MapError 0x082945c0
#define ADDR_FatVolume_Mount 0x081b3824
#define ADDR_FatVolume_Open 0x081b3618
#define ADDR_FatVolume_Read 0x081b3a8c
#define ADDR_FatVolume_ReadDirectory 0x081b2ec0
#define ADDR_FatVolume_ToDrivePath 0x081b3464
#define ADDR_FatVolume_Unmount 0x081b3a54
#define ADDR_FatVolume_UnmountDrive 0x081b2444
#define ADDR_Fat_AddOpenNode 0x082d98d0
#define ADDR_Fat_AllocIterator 0x082d6b34
#define ADDR_Fat_AllocNode 0x082d6b2c
#define ADDR_Fat_BuildExtentMap 0x082d8fc8
#define ADDR_Fat_CloseDriveDescriptors 0x082d8238
#define ADDR_Fat_CloseSearch 0x082d8704
#define ADDR_Fat_CopyBytes 0x082bb960
#define ADDR_Fat_DeleteFile 0x082db1d4
#define ADDR_Fat_FindFirst 0x082d8cb8
#define ADDR_Fat_FindNext 0x082d8de4
#define ADDR_Fat_FindOpenNode 0x082dace4
#define ADDR_Fat_FindSectorBuffer 0x082d6824
#define ADDR_Fat_GetClusterRun 0x082d87cc
#define ADDR_Fat_GetDescriptor 0x082d7850
#define ADDR_Fat_GetDirectoryFirstSector 0x082d7e7c
#define ADDR_Fat_GetDrive 0x082d7128
#define ADDR_Fat_GetFatEntry 0x082d76e0
#define ADDR_Fat_GetFatSector 0x082da7ac
#define ADDR_Fat_GetFreeBytes 0x082d8ed4
#define ADDR_Fat_GetNextCluster 0x082d6dac
#define ADDR_Fat_GetSectorBuffer 0x082da9cc
#define ADDR_Fat_GetSpace 0x082d8160
#define ADDR_Fat_GetTaskContext 0x082c751c
#define ADDR_Fat_GrowFile 0x082dc88c
#define ADDR_Fat_InitPools 0x082a7f84
#define ADDR_Fat_InvalidateDriveBuffers 0x082d81e4
#define ADDR_Fat_IsDotDotName 0x082d9504
#define ADDR_Fat_IsDotName 0x082d94b0
#define ADDR_Fat_IsValidDrive 0x082db570
#define ADDR_Fat_IteratorPool 0x082d9938
#define ADDR_Fat_Lock 0x082ce358
#define ADDR_Fat_LockDrive 0x082ce368
#define ADDR_Fat_LongNameContinue 0x082ce484
#define ADDR_Fat_LookupChild 0x082d8a38
#define ADDR_Fat_LookupName 0x082d8a60
#define ADDR_Fat_Lseek 0x082dccc0
#define ADDR_Fat_MatchShortName 0x082da2e8
#define ADDR_Fat_MountDrive 0x082d8e8c
#define ADDR_Fat_NextDirectorySector 0x082da0fc
#define ADDR_Fat_NextPathComponent 0x082da120
#define ADDR_Fat_Open 0x082dcd40
#define ADDR_Fat_OpenCurrentDirectory 0x082d89a8
#define ADDR_Fat_OpenFromSector 0x082dcd48
#define ADDR_Fat_OpenRootDirectory 0x082d8c10
#define ADDR_Fat_OpenSubdirectory 0x082d8b04
#define ADDR_Fat_ParseDrive 0x082da1b0
#define ADDR_Fat_Read 0x082a8360
#define ADDR_Fat_ReadLongName 0x082daee8
#define ADDR_Fat_ReadSectors 0x082bcc6c
#define ADDR_Fat_ReleaseDriveNodes 0x082d8240
#define ADDR_Fat_ReleaseIterator 0x082d8400
#define ADDR_Fat_ReleaseNode 0x082d8394
#define ADDR_Fat_ReleaseSectorBuffer 0x082d82f0
#define ADDR_Fat_ReleaseTaskDirectories 0x082d82a0
#define ADDR_Fat_ResolveDirectory 0x082d800c
#define ADDR_Fat_ScanDirectory 0x082d7b20
#define ADDR_Fat_SectorToCluster 0x082dad8c
#define ADDR_Fat_Seek 0x082a81ac
#define ADDR_Fat_SetError 0x082daaa0
#define ADDR_Fat_SetFileSize 0x082dc654
#define ADDR_Fat_SplitPath 0x082da208
#define ADDR_Fat_Unlock 0x082ce378
#define ADDR_Fat_UnlockDrive 0x082ce388
#define ADDR_Fat_UnmountDrive 0x082d7170
#define ADDR_Fat_WriteFsInfo 0x082d7f24
#define ADDR_Fat_WriteSectorBuffer 0x082db580
#define ADDR_Fat_WriteSectors 0x082bcd18
#define ADDR_FileHandle_Close 0x0826f28c
#define ADDR_FileHandle_Flush 0x0826f330
#define ADDR_FileHandle_IsOpen 0x0829be9c
#define ADDR_FileHandle_Open 0x0826f7bc
#define ADDR_FileHandle_OpenNative 0x0826ec48
#define ADDR_FileHandle_OpenString 0x0826f884
#define ADDR_FileHandle_Read 0x0826eecc
#define ADDR_FileHandle_ReadDefault 0x0826eeb0
#define ADDR_FileHandle_ReadFlags2 0x0826e66c
#define ADDR_FileHandle_Write 0x0826f3b0
#define ADDR_FileHandle_WriteDefault 0x0826f394
#define ADDR_FileStream_Destroy 0x0813f3cc
#define ADDR_FileStream_Init 0x0813f2fc
#define ADDR_FileVolumeRef_Destroy 0x0817fae4
#define ADDR_FileVolumeRef_GetFileSystem 0x0817faa4
#define ADDR_FileVolumeRef_Init 0x0817faac
#define ADDR_FileVolumeTable_Get 0x0813f6f8
#define ADDR_FileVolumeTable_IsMounted 0x0813f788
#define ADDR_FileVolumeTable_Lookup 0x0813f79c
#define ADDR_FileVolumeTable_Mount 0x0813f82c
#define ADDR_FileVolume_Construct 0x0828dcf0
#define ADDR_FileVolume_DrainAndFlush 0x0828dc30
#define ADDR_FileVolume_Flush 0x0806aaa4
#define ADDR_FileVolume_GetFreeKilobytes 0x08085d4c
#define ADDR_FileVolume_GetNull 0x0813f69c
#define ADDR_FileVolume_GetTotalKilobytes 0x080907d4
#define ADDR_FileVolume_Mount 0x080718e8
#define ADDR_FileVolume_MountFileSystem 0x080e4694
#define ADDR_FileVolume_MountFileSystemRef 0x0828dbc8
#define ADDR_FileVolume_MountIfMissing 0x080bb9b8
#define ADDR_FileVolume_ReadSectors 0x0828d850
#define ADDR_FileVolume_TransferSectors 0x0828d970
#define ADDR_FileVolume_Unmount 0x080c8704
#define ADDR_FileVolume_WriteSectors 0x0828d880
#define ADDR_File_CloseLegacyHandle 0x0804f6e4
#define ADDR_File_DeleteLegacyPath 0x0804f99c
#define ADDR_File_DeleteUtf8 0x08079eec
#define ADDR_File_DiscardBytes 0x080929e4
#define ADDR_File_ExistsUtf8 0x080e9c88
#define ADDR_File_GetLegacyHandlePosition 0x0829bdac
#define ADDR_File_GetLegacyHandleSize 0x0829be28
#define ADDR_File_GetStat 0x0804fa34
#define ADDR_File_MapStatus 0x08092c04
#define ADDR_File_OpenLegacyPath 0x0804f784
#define ADDR_File_ReadLegacyHandle 0x0804f838
#define ADDR_File_RenameNativePaths 0x080e9d4c
#define ADDR_File_SeekLegacyHandle 0x0804f88c
#define ADDR_File_SeekLegacyHandle64 0x0826f1b0
#define ADDR_File_StoreLegacyHandleSize 0x0806d198
#define ADDR_File_WriteLegacyHandle 0x0804ff68
#define ADDR_FiqVector 0x0802dd70
#define ADDR_Fixed16_Power 0x0824dd38
#define ADDR_FixedPool_Allocate 0x08052f6c
#define ADDR_FixedPool_Create 0x08053074
#define ADDR_FixedPool_Destroy 0x0803e06c
#define ADDR_FixedPool_Free 0x0803dfdc
#define ADDR_FixedPool_FreeChunk 0x080cd91c
#define ADDR_FixedPool_IsValid 0x080c739c
#define ADDR_FontCache_AddFile 0x0826c02c
#define ADDR_FontCache_BuildAllGlyphs 0x0826bdb4
#define ADDR_FontCache_CloseAll 0x0826c120
#define ADDR_FontCache_CloseOpenFonts 0x0826c0a8
#define ADDR_FontCache_CreateScaled 0x0826b94c
#define ADDR_FontCache_FindBuiltin 0x0826bd04
#define ADDR_FontCache_FindScaled 0x0826be88
#define ADDR_FontCache_GetOpenFonts 0x0826be2c
#define ADDR_FontCache_Resolve 0x0826ba3c
#define ADDR_FontCache_ScanDirectory 0x0826bbd0
#define ADDR_FontCache_ScanResourceFonts 0x0826bcbc
#define ADDR_FontFallback_Find 0x08082e08
#define ADDR_FontFileRecord_Create 0x081236b0
#define ADDR_FontFile_Construct 0x08193350
#define ADDR_FontFile_Destroy 0x081933a4
#define ADDR_FontFile_GetFace 0x081931f0
#define ADDR_FontFile_Open 0x08193244
#define ADDR_FontFile_Release 0x08193204
#define ADDR_FontScaler_Init 0x081235a8
#define ADDR_FontStream_Close 0x082ca774
#define ADDR_FontStream_Open 0x082ca810
#define ADDR_FontStream_Read 0x082ca7b0
#define ADDR_Font_Construct 0x0826c0f4
#define ADDR_Font_CreateForEntry 0x08261cf0
#define ADDR_Font_GetCharAdvance 0x080760dc
#define ADDR_Font_GetTaskState 0x080933ec
#define ADDR_Font_LookupGlyph 0x080e28c8
#define ADDR_FrameDoneTask_Run 0x220046ac
#define ADDR_GLAlbumArtAnimation_RenderCover 0x0815cd4c
#define ADDR_GLAlbumArtAnimation_SetImage 0x0815ceac
#define ADDR_GLAlbumArtAnimation_Start 0x0815cd84
#define ADDR_GLAlbumArtView_Draw 0x08163efc
#define ADDR_GLAlbumArtView_GetImage 0x08163d64
#define ADDR_GLAlbumArtView_LeaveOwnLayer 0x08163d78
#define ADDR_GLAlbumArtView_Refresh 0x08163ea8
#define ADDR_GLAlbumArtView_UpdateActiveState 0x081641b8
#define ADDR_GLAlbumArtView_UseOwnLayer 0x08163dec
#define ADDR_GLContext_BeginDraw 0x0824a454
#define ADDR_GLContext_GetCurrent 0x08249578
#define ADDR_GLFixed_Invert 0x0806b3c8
#define ADDR_GLQuadMesh_Draw 0x08273d78
#define ADDR_GLShaderCache_AddRecord 0x0823a1d0
#define ADDR_GLShaderCache_Allocate 0x0823a27c
#define ADDR_GLShaderCache_Compact 0x08239d40
#define ADDR_GLShaderCache_Construct 0x0823a2b4
#define ADDR_GLShaderCache_Destruct 0x0823a31c
#define ADDR_GLShaderCache_Find 0x08239f68
#define ADDR_GLShaderCache_FlushCode 0x0823a0f4
#define ADDR_GLShaderCache_Prepare 0x0823a104
#define ADDR_GLShaderCache_Register 0x08239fe8
#define ADDR_GLShaderGenerator_Finish 0x08239ac4
#define ADDR_GLTextureMap_GetOrCreate 0x083ab500
#define ADDR_GLTile_AssignVaryings 0x0823906c
#define ADDR_GLTile_CoverAll 0x0802d400
#define ADDR_GLTile_CoverSpans 0x0802d510
#define ADDR_GLTile_DrawBilinear 0x0802d850
#define ADDR_GLTile_DrawNearest 0x0802d68c
#define ADDR_GLTile_FillPolygon 0x082373e8
#define ADDR_GLTile_FillTriangle 0x08238458
#define ADDR_GLTile_SelectFunctions 0x082382e4
#define ADDR_GLTile_TestDepth 0x0802d410
#define ADDR_GLTile_TestDepthSpans 0x0802d5b4
#define ADDR_GLVertexArray_SetPoints 0x083ca558
#define ADDR_GLVertexArray_UploadTextureCoordinates 0x083ca638
#define ADDR_GameAPI_FindModuleByName 0x0809d99c
#define ADDR_GameArtworkProvider_Create 0x0812cab0
#define ADDR_GameArtworkProvider_GetArtworkId 0x0812ca44
#define ADDR_GameArtworkProvider_GetCount 0x0812c894
#define ADDR_GameArtworkProvider_GetImageLocation 0x0812c8fc
#define ADDR_GameAudio_AddFile 0x08031070
#define ADDR_GameAudio_AppendMediaSelection 0x082bd4a4
#define ADDR_GameAudio_ApplyClearPlaybackList 0x0817f14c
#define ADDR_GameAudio_ApplyInitPlaybackList 0x0817f380
#define ADDR_GameAudio_ApplyMediaSelection 0x0817ef2c
#define ADDR_GameAudio_ApplyPlaybackChanged 0x0817f3dc
#define ADDR_GameAudio_ApplyRemoveEntryAtIndex 0x0817f190
#define ADDR_GameAudio_ClearPlaybackList 0x082bd4d4
#define ADDR_GameAudio_GetBridge 0x0817ee4c
#define ADDR_GameAudio_GetCachedSpeed 0x0817f7ec
#define ADDR_GameAudio_GetCurrentIndex 0x082bd4fc
#define ADDR_GameAudio_GetEQMenuIndex 0x082bd574
#define ADDR_GameAudio_GetEntryCount 0x082bd8e0
#define ADDR_GameAudio_GetGain 0x082bd584
#define ADDR_GameAudio_GetItemHandleAtIndex 0x082bd51c
#define ADDR_GameAudio_GetMixerLevel 0x082bd564
#define ADDR_GameAudio_GetPlaybackOrder 0x082bd5c4
#define ADDR_GameAudio_GetPlaybackState 0x082bd5a4
#define ADDR_GameAudio_GetPosition 0x082bd8a8
#define ADDR_GameAudio_GetRemainingPosition 0x082bd8b8
#define ADDR_GameAudio_GetRepeatMode 0x082bd5b4
#define ADDR_GameAudio_GetSpeed 0x082bd594
#define ADDR_GameAudio_GetVersion 0x082bd544
#define ADDR_GameAudio_GetVolume 0x082bd50c
#define ADDR_GameAudio_GetVolumeLimit 0x082bd534
#define ADDR_GameAudio_HasPlaybackList 0x082bd8f0
#define ADDR_GameAudio_InitMediaPlayerBridge 0x0817f9f8
#define ADDR_GameAudio_InitPlaybackList 0x082bd6a0
#define ADDR_GameAudio_IsPaused 0x082bd604
#define ADDR_GameAudio_IsPlaybackListUnrestricted 0x082bd494
#define ADDR_GameAudio_IsPlaybackOrderReversed 0x082bd718
#define ADDR_GameAudio_IsPlaying 0x082bd614
#define ADDR_GameAudio_IsPlayingOnTheGo 0x082bd66c
#define ADDR_GameAudio_IsRepeatAll 0x082bd6e8
#define ADDR_GameAudio_IsRepeatOne 0x082bd6f8
#define ADDR_GameAudio_IsScanning 0x082bd5e4
#define ADDR_GameAudio_IsScanningBackward 0x082bd5f4
#define ADDR_GameAudio_IsScanningForward 0x082bd5d4
#define ADDR_GameAudio_IsShuffleEnabled 0x082bd858
#define ADDR_GameAudio_IsStopped 0x082bd624
#define ADDR_GameAudio_NextTrack 0x082bd634
#define ADDR_GameAudio_PlayIndex 0x082bd644
#define ADDR_GameAudio_PreviousTrack 0x082bd6c0
#define ADDR_GameAudio_QueuePreviousTrack 0x0817f528
#define ADDR_GameAudio_ReadMixerLevel 0x0817f09c
#define ADDR_GameAudio_ReadPlaybackListUnrestricted 0x0817f054
#define ADDR_GameAudio_ReadPlayingOnTheGo 0x0817eb70
#define ADDR_GameAudio_RefreshCurrentEntry 0x082bd708
#define ADDR_GameAudio_RemoveEntryAtIndex 0x082bd6d0
#define ADDR_GameAudio_RequestPowerHold 0x082bd67c
#define ADDR_GameAudio_RestorePlayerSettings 0x0817f6f8
#define ADDR_GameAudio_Seek 0x082bd728
#define ADDR_GameAudio_SetEQMenuIndex 0x082bd7d4
#define ADDR_GameAudio_SetEQMenuIndexTemporary 0x082bd7ac
#define ADDR_GameAudio_SetGain 0x082bd7f8
#define ADDR_GameAudio_SetItemStartPosition 0x082bd78c
#define ADDR_GameAudio_SetMixerLevel 0x082bd770
#define ADDR_GameAudio_SetPlaybackChanged 0x082bd4e4
#define ADDR_GameAudio_SetPlaybackOrder 0x082bd840
#define ADDR_GameAudio_SetRepeatMode 0x082bd828
#define ADDR_GameAudio_SetShuffleOrderBuilt 0x082bd758
#define ADDR_GameAudio_SetSpeed 0x082bd810
#define ADDR_GameAudio_SetVolume 0x082bd740
#define ADDR_GameAudio_SnapshotPlayerSettings 0x0817f43c
#define ADDR_GameAudio_StartScanBackward 0x082bd878
#define ADDR_GameAudio_StartScanForward 0x082bd868
#define ADDR_GameAudio_Stop 0x082bd888
#define ADDR_GameAudio_StopScan 0x082bd898
#define ADDR_GameAudio_TogglePlayPause 0x082bd8c8
#define ADDR_GameBacklight_Get 0x081b1894
#define ADDR_GameBacklight_SetDimmed 0x081b18ec
#define ADDR_GameBacklight_SetLevel 0x081b1928
#define ADDR_GameBacklight_Teardown 0x081b1998
#define ADDR_GameCatalog_ReadManifestMetadata 0x0806f564
#define ADDR_GameDebug_CloseFile 0x082bdaa4
#define ADDR_GameDebug_OpenFile 0x082bdaf8
#define ADDR_GameDebug_Printf 0x082c0e60
#define ADDR_GameDebug_ReadFile 0x082bdc20
#define ADDR_GameDebug_WriteFile 0x082bdc6c
#define ADDR_GameDirectoryEntry_Construct 0x081e4678
#define ADDR_GameDirectoryList_Destroy 0x081e4850
#define ADDR_GameDirectory_BuildList 0x081e46a0
#define ADDR_GameDirectory_GetStatus 0x082bd9f4
#define ADDR_GameDirectory_QueueList 0x082bda44
#define ADDR_GameDirectory_ReadEntry 0x082bda10
#define ADDR_GameDirectory_ReleaseList 0x082bd9d4
#define ADDR_GameDirectory_Rewind 0x082bda78
#define ADDR_GameDisplay_Acquire 0x0828cd68
#define ADDR_GameDisplay_Release 0x0828cc9c
#define ADDR_GameFileService_AddHandle 0x081e50e4
#define ADDR_GameFileService_Append 0x081e45b0
#define ADDR_GameFileService_Construct 0x081e53b8
#define ADDR_GameFileService_Drain 0x081e42c8
#define ADDR_GameFileService_GetHandle 0x081e5258
#define ADDR_GameFileService_Perform 0x081e48f4
#define ADDR_GameFileService_PerformClose 0x081e4fd8
#define ADDR_GameFileService_PerformDelete 0x081e5168
#define ADDR_GameFileService_PerformList 0x081e5358
#define ADDR_GameFileService_PerformOpen 0x081e4ea0
#define ADDR_GameFileService_PerformRead 0x081e4f3c
#define ADDR_GameFileService_PerformRename 0x081e520c
#define ADDR_GameFileService_PerformSeek 0x081e4f80
#define ADDR_GameFileService_PerformWrite 0x081e4ff4
#define ADDR_GameFileService_RemoveHandle 0x081e52f0
#define ADDR_GameFileService_RunWorker 0x081e527c
#define ADDR_GameFileService_TaskEntry 0x081e459c
#define ADDR_GameFile_QueueClose 0x082bd3d0
#define ADDR_GameFile_QueueDelete 0x082c1134
#define ADDR_GameFile_QueueOpen 0x082bd3ec
#define ADDR_GameFile_QueueReadFile 0x082bd420
#define ADDR_GameFile_QueueRename 0x082c1160
#define ADDR_GameFile_QueueTransfer 0x082bd44c
#define ADDR_GameFile_QueueWriteFile 0x082bd468
#define ADDR_GameFiles_BuildPath 0x08096f58
#define ADDR_GameFiles_GetStorageDirectoryName 0x0808cfc8
#define ADDR_GameGraphics_ConstructWindowSurface 0x0824d2c4
#define ADDR_GameGraphics_GetCurrentPixelBuffer 0x082c7f14
#define ADDR_GameGraphics_PresentAndSwapSurface 0x0824cf04
#define ADDR_GameImageFormat_Init 0x0818d058
#define ADDR_GameInput_ForwardButtonEvent 0x082c0e98
#define ADDR_GameInput_ReadWheel 0x082bda94
#define ADDR_GameListEntry_Construct 0x08120ea0
#define ADDR_GameListEntry_Destroy 0x08120fa8
#define ADDR_GameList_Add 0x08268364
#define ADDR_GameList_Destroy 0x08392af8
#define ADDR_GameList_RemoveAt 0x08392a5c
#define ADDR_GameList_RemoveEntry 0x08392ab8
#define ADDR_GameLoader_LoadVerifiedManifest 0x080f9374
#define ADDR_GameLoader_ReadVerifyAndDecryptExecutable 0x080f971c
#define ADDR_GameLoader_ResolveImportsAndEntryPoints 0x080e91f8
#define ADDR_GameLocalizedNames_Construct 0x083da764
#define ADDR_GameLocalizedNames_Destroy 0x083da778
#define ADDR_GameManifestFile_Destroy 0x0825e12c
#define ADDR_GameManifestFile_Init 0x0825e10c
#define ADDR_GameManifestFile_Read 0x0825dff4
#define ADDR_GameManifestParser_Destroy 0x0825e680
#define ADDR_GameManifestParser_Init 0x0825e678
#define ADDR_GameManifestParser_Parse 0x0825e520
#define ADDR_GameManifest_Construct 0x0825e350
#define ADDR_GameManifest_Destroy 0x0825e384
#define ADDR_GameManifest_InitReader 0x0825e510
#define ADDR_GameManifest_ReadWithOptionalSignature 0x0825e428
#define ADDR_GameMemory_Allocate 0x082c0e38
#define ADDR_GameMemory_Free 0x082bdcb8
#define ADDR_GameMemory_Reallocate 0x082c0e64
#define ADDR_GameMetadata_ArtworkLibraryCreate 0x082be0d4
#define ADDR_GameMetadata_ArtworkLibraryDestroy 0x082be008
#define ADDR_GameMetadata_ArtworkLibraryGetFormat 0x082be048
#define ADDR_GameMetadata_ArtworkLibraryGetFormatCount 0x082be024
#define ADDR_GameMetadata_ArtworkLibraryGetFormatIdAt 0x082be0a8
#define ADDR_GameMetadata_ArtworkLibraryGetTrackImage 0x082be79c
#define ADDR_GameMetadata_DestroyTrackers 0x080fb2bc
#define ADDR_GameMetadata_FilterCopyName 0x082be19c
#define ADDR_GameMetadata_FilterCreate 0x082be170
#define ADDR_GameMetadata_FilterDestroy 0x082be23c
#define ADDR_GameMetadata_GetTrackers 0x080fb1dc
#define ADDR_GameMetadata_ImageCountThumbs 0x082be834
#define ADDR_GameMetadata_ImageDataDestroy 0x082be220
#define ADDR_GameMetadata_ImageDataGetByteCount 0x082beae0
#define ADDR_GameMetadata_ImageDataGetFileExtent 0x082bea80
#define ADDR_GameMetadata_ImageDataGetFormat 0x082be9fc
#define ADDR_GameMetadata_ImageDataGetLoadedHeader 0x082be914
#define ADDR_GameMetadata_ImageDataGetPixels 0x082beb24
#define ADDR_GameMetadata_ImageDataGetTime 0x082bea5c
#define ADDR_GameMetadata_ImageDataLoad 0x082beb04
#define ADDR_GameMetadata_ImageDataReadTime 0x082be930
#define ADDR_GameMetadata_ImageDestroy 0x082be204
#define ADDR_GameMetadata_ImageGetDate 0x082beb48
#define ADDR_GameMetadata_ImageGetId 0x082beb98
#define ADDR_GameMetadata_ImageGetThumbAt 0x082be86c
#define ADDR_GameMetadata_ImageGetThumbBeforeAbove 0x082be954
#define ADDR_GameMetadata_ImageIsSame 0x082bebbc
#define ADDR_GameMetadata_ImageIsValid 0x082bebf4
#define ADDR_GameMetadata_LibraryClearSelections 0x082bec18
#define ADDR_GameMetadata_LibraryCopyEQPresetName 0x082be5ec
#define ADDR_GameMetadata_LibraryCreate 0x082bec74
#define ADDR_GameMetadata_LibraryDestroy 0x082bec5c
#define ADDR_GameMetadata_LibraryFindPlaylist 0x082be668
#define ADDR_GameMetadata_LibraryFindTrack 0x082be714
#define ADDR_GameMetadata_LibraryGetAlbumAt 0x082be2d0
#define ADDR_GameMetadata_LibraryGetAlbumCount 0x082bdfe4
#define ADDR_GameMetadata_LibraryGetAlbumImage 0x082be370
#define ADDR_GameMetadata_LibraryGetArtistAt 0x082be320
#define ADDR_GameMetadata_LibraryGetArtistCount 0x082be108
#define ADDR_GameMetadata_LibraryGetComposerAt 0x082be3e8
#define ADDR_GameMetadata_LibraryGetComposerCount 0x082be14c
#define ADDR_GameMetadata_LibraryGetEQPresetCount 0x082be644
#define ADDR_GameMetadata_LibraryGetFilteredPlaylistAt 0x082be5b8
#define ADDR_GameMetadata_LibraryGetFilteredPlaylistCount 0x082c0394
#define ADDR_GameMetadata_LibraryGetGenreAt 0x082be438
#define ADDR_GameMetadata_LibraryGetGenreCount 0x082be2ac
#define ADDR_GameMetadata_LibraryGetOrderFlag 0x082bec38
#define ADDR_GameMetadata_LibraryGetPlaylistAt 0x082be488
#define ADDR_GameMetadata_LibraryGetPlaylistCount 0x082bf15c
#define ADDR_GameMetadata_LibraryGetSeasonCount 0x082bf36c
#define ADDR_GameMetadata_LibraryGetSeasonNumberAt 0x082be4bc
#define ADDR_GameMetadata_LibraryGetTVShowAt 0x082be4e8
#define ADDR_GameMetadata_LibraryGetTVShowCount 0x082bf550
#define ADDR_GameMetadata_LibraryGetTrackAt 0x082be538
#define ADDR_GameMetadata_LibraryGetTrackCount 0x082bf86c
#define ADDR_GameMetadata_LibraryGetTrackDataByte905 0x082c0090
#define ADDR_GameMetadata_LibraryGetTrackDataByte906 0x082c026c
#define ADDR_GameMetadata_LibraryReset 0x082be12c
#define ADDR_GameMetadata_LibrarySelectAlbum 0x082bf390
#define ADDR_GameMetadata_LibrarySelectArtist 0x082bf3cc
#define ADDR_GameMetadata_LibrarySelectComposer 0x082bf408
#define ADDR_GameMetadata_LibrarySelectGenre 0x082bf444
#define ADDR_GameMetadata_LibrarySelectPlaylist 0x082bf4b0
#define ADDR_GameMetadata_LibrarySelectSeasonAt 0x082bf4ec
#define ADDR_GameMetadata_LibrarySelectTVShow 0x082bf514
#define ADDR_GameMetadata_LibrarySetAlbumOrder 0x082bf574
#define ADDR_GameMetadata_LibrarySetArtistOrder 0x082bf594
#define ADDR_GameMetadata_LibrarySetBrowserFlagEF8 0x082be1e4
#define ADDR_GameMetadata_LibrarySetBrowserFlagEF9 0x082be814
#define ADDR_GameMetadata_LibrarySetComposerOrder 0x082bf5b4
#define ADDR_GameMetadata_LibrarySetDatabaseOrder 0x082bf634
#define ADDR_GameMetadata_LibrarySetGenreOrder 0x082bf5f4
#define ADDR_GameMetadata_LibrarySetKindMasks 0x082bf480
#define ADDR_GameMetadata_LibrarySetOrderFlag 0x082bf344
#define ADDR_GameMetadata_LibrarySetOrderMode7 0x082bf674
#define ADDR_GameMetadata_LibrarySetOrderMode8 0x082bf654
#define ADDR_GameMetadata_LibrarySetOrderMode9 0x082bf5d4
#define ADDR_GameMetadata_LibrarySetTitleOrder 0x082bf614
#define ADDR_GameMetadata_PhotoAlbumCopyName 0x082bee14
#define ADDR_GameMetadata_PhotoAlbumDestroy 0x082be258
#define ADDR_GameMetadata_PhotoAlbumGetImageAt 0x082beca8
#define ADDR_GameMetadata_PhotoAlbumGetImageCount 0x082bee5c
#define ADDR_GameMetadata_PhotoAlbumGetPlayMusic 0x082bedf8
#define ADDR_GameMetadata_PhotoAlbumGetPlaylist 0x082bed18
#define ADDR_GameMetadata_PhotoAlbumGetTrack 0x082bed88
#define ADDR_GameMetadata_PhotoAlbumIsValid 0x082bee78
#define ADDR_GameMetadata_PhotoLibraryCreate 0x082bf108
#define ADDR_GameMetadata_PhotoLibraryDestroy 0x082beeb0
#define ADDR_GameMetadata_PhotoLibraryFindAlbum 0x082bf050
#define ADDR_GameMetadata_PhotoLibraryGetAlbumAt 0x082bef50
#define ADDR_GameMetadata_PhotoLibraryGetAlbumCount 0x082bee94
#define ADDR_GameMetadata_PhotoLibraryGetFormat 0x082beef0
#define ADDR_GameMetadata_PhotoLibraryGetFormatCount 0x082beecc
#define ADDR_GameMetadata_PhotoLibraryGetFormatIdAt 0x082befc0
#define ADDR_GameMetadata_PhotoLibraryGetImageAt 0x082befe4
#define ADDR_GameMetadata_PhotoLibraryGetImageById 0x082bf09c
#define ADDR_GameMetadata_PhotoLibraryGetImageCount 0x082bf140
#define ADDR_GameMetadata_PlaylistCopyName 0x082bf24c
#define ADDR_GameMetadata_PlaylistDestroy 0x082be274
#define ADDR_GameMetadata_PlaylistGetCount 0x082bf2fc
#define ADDR_GameMetadata_PlaylistGetPersistentId 0x082bf200
#define ADDR_GameMetadata_PlaylistGetTrackAt 0x082bf180
#define ADDR_GameMetadata_PlaylistIsOnTheGo 0x082bf228
#define ADDR_GameMetadata_PlaylistIsValid 0x082bf320
#define ADDR_GameMetadata_PlaylistRefresh 0x082bf29c
#define ADDR_GameMetadata_PlaylistRemoveEntryAt 0x082bf2c0
#define ADDR_GameMetadata_TrackCopyAlbum 0x082bf694
#define ADDR_GameMetadata_TrackCopyArtist 0x082bf6e4
#define ADDR_GameMetadata_TrackCopyCategory 0x082bf77c
#define ADDR_GameMetadata_TrackCopyComment 0x082bf7cc
#define ADDR_GameMetadata_TrackCopyComposer 0x082bf81c
#define ADDR_GameMetadata_TrackCopyDescription 0x082bf8e8
#define ADDR_GameMetadata_TrackCopyDisplayArtist 0x082c0290
#define ADDR_GameMetadata_TrackCopyFileType 0x082bfdd0
#define ADDR_GameMetadata_TrackCopyGenre 0x082bfaac
#define ADDR_GameMetadata_TrackCopyGrouping 0x082bfafc
#define ADDR_GameMetadata_TrackCopyPath 0x082c001c
#define ADDR_GameMetadata_TrackCopyPodcastRssUrl 0x082c00b4
#define ADDR_GameMetadata_TrackCopyRecordString48 0x082bf9cc
#define ADDR_GameMetadata_TrackCopyShowName 0x082c0184
#define ADDR_GameMetadata_TrackCopyTitle 0x082bff50
#define ADDR_GameMetadata_TrackDestroy 0x082be290
#define ADDR_GameMetadata_TrackGetBitrateKbps 0x082bf734
#define ADDR_GameMetadata_TrackGetBookmarkMs 0x082bf758
#define ADDR_GameMetadata_TrackGetDateAdded 0x082bf890
#define ADDR_GameMetadata_TrackGetDateModified 0x082bfef8
#define ADDR_GameMetadata_TrackGetDiscNumber 0x082bf938
#define ADDR_GameMetadata_TrackGetDurationMs 0x082bf980
#define ADDR_GameMetadata_TrackGetDurationSeconds 0x082bf95c
#define ADDR_GameMetadata_TrackGetEQSettingsId 0x082bfa1c
#define ADDR_GameMetadata_TrackGetEntryId 0x082bffc4
#define ADDR_GameMetadata_TrackGetEntryWord18 0x082bfff0
#define ADDR_GameMetadata_TrackGetFileSizeBytes 0x082c0224
#define ADDR_GameMetadata_TrackGetGaplessData 0x082bfe20
#define ADDR_GameMetadata_TrackGetLastPlayed 0x082bfe48
#define ADDR_GameMetadata_TrackGetLastSkipped 0x082bfea0
#define ADDR_GameMetadata_TrackGetPersistentId 0x082bfbb8
#define ADDR_GameMetadata_TrackGetPlayCount 0x082c006c
#define ADDR_GameMetadata_TrackGetPostgap 0x082bfa64
#define ADDR_GameMetadata_TrackGetPregap 0x082bfa40
#define ADDR_GameMetadata_TrackGetRating 0x082c0104
#define ADDR_GameMetadata_TrackGetRecordWordF4 0x082bfa88
#define ADDR_GameMetadata_TrackGetReleaseDate 0x082c0128
#define ADDR_GameMetadata_TrackGetSampleCount 0x082bf9a4
#define ADDR_GameMetadata_TrackGetSeasonNumber 0x082c0160
#define ADDR_GameMetadata_TrackGetSkipCount 0x082c0248
#define ADDR_GameMetadata_TrackGetStartTimeMs 0x082c02e0
#define ADDR_GameMetadata_TrackGetStopTimeMs 0x082c0304
#define ADDR_GameMetadata_TrackGetTrackNumber 0x082bffa0
#define ADDR_GameMetadata_TrackGetVolumeAdjustment 0x082c034c
#define ADDR_GameMetadata_TrackGetYear 0x082c0370
#define ADDR_GameMetadata_TrackHasArtworkFlag 0x082bfb4c
#define ADDR_GameMetadata_TrackHasLyricsFlag 0x082bfb94
#define ADDR_GameMetadata_TrackHasPodcastFlag 0x082bfd40
#define ADDR_GameMetadata_TrackIncrementPlayCount 0x082bfbe0
#define ADDR_GameMetadata_TrackIncrementSkipCount 0x082bfc00
#define ADDR_GameMetadata_TrackIsAIFF 0x082bfc20
#define ADDR_GameMetadata_TrackIsAudiobook 0x082bfc44
#define ADDR_GameMetadata_TrackIsM4A 0x082bfc68
#define ADDR_GameMetadata_TrackIsM4B 0x082bfc8c
#define ADDR_GameMetadata_TrackIsM4P 0x082bfcb0
#define ADDR_GameMetadata_TrackIsMP3 0x082bfcd4
#define ADDR_GameMetadata_TrackIsMP4Audio 0x082bfcf8
#define ADDR_GameMetadata_TrackIsMusicVideo 0x082bfd1c
#define ADDR_GameMetadata_TrackIsTVShow 0x082bfd64
#define ADDR_GameMetadata_TrackIsValid 0x082c0328
#define ADDR_GameMetadata_TrackIsVideo 0x082bfd88
#define ADDR_GameMetadata_TrackIsWAV 0x082bfdac
#define ADDR_GameMetadata_TrackRemembersPosition 0x082bfb70
#define ADDR_GameMetadata_TrackSetBookmarkMs 0x082c01d4
#define ADDR_GameMetadata_TrackSetRating 0x082c01fc
#define ADDR_GameRuntime_AppendCompletedRequest 0x0828cc60
#define ADDR_GameRuntime_AppendInputEvent 0x0828c644
#define ADDR_GameRuntime_ChooseFrameInterval 0x0828cf3c
#define ADDR_GameRuntime_Construct 0x0828d6d4
#define ADDR_GameRuntime_CreateGraphicsContext 0x0828c4ec
#define ADDR_GameRuntime_DestroyGraphicsContext 0x0828c464
#define ADDR_GameRuntime_Get 0x0828c5ec
#define ADDR_GameRuntime_HandleLoadState 0x0828d638
#define ADDR_GameRuntime_InvokeFrameCallback 0x0828c72c
#define ADDR_GameRuntime_InvokeShutdownCallback 0x0828d1ac
#define ADDR_GameRuntime_LoadExecutableAndResolveImports 0x0828d3fc
#define ADDR_GameRuntime_LoadManifestAndLaunch 0x0828d2a0
#define ADDR_GameRuntime_RequestLaunch 0x0828c3e4
#define ADDR_GameRuntime_RequestStop 0x0828c6c8
#define ADDR_GameRuntime_RunActiveState 0x0828cfe0
#define ADDR_GameRuntime_ShouldContinueFrames 0x0828d610
#define ADDR_GameRuntime_TakeCompletedRequests 0x0828ceb0
#define ADDR_GameRuntime_WaitUntilIdle 0x0828c9ac
#define ADDR_GameSaveFile_Close 0x082bd900
#define ADDR_GameSaveFile_Open 0x082bd918
#define ADDR_GameSaveFile_Read 0x082bd958
#define ADDR_GameSaveFile_Retain 0x082bd940
#define ADDR_GameSaveFile_Write 0x082bd990
#define ADDR_GameSaveSlot_Flush 0x0813eb34
#define ADDR_GameSaveSlot_Free 0x0813ebc8
#define ADDR_GameSaveSlot_IsBound 0x08292428
#define ADDR_GameSaveSlot_Read 0x0813ea34
#define ADDR_GameSaveSlot_Release 0x0813ec20
#define ADDR_GameSaveSlot_Store 0x0813eabc
#define ADDR_GameSaveTable_Close 0x0813eee0
#define ADDR_GameSaveTable_FlushAll 0x0813e9a8
#define ADDR_GameSaveTable_Get 0x0813ecb4
#define ADDR_GameSaveTable_Open 0x0813ed94
#define ADDR_GameSaveTable_Read 0x0813ed24
#define ADDR_GameSaveTable_Retain 0x0813ef30
#define ADDR_GameSaveTable_Write 0x0813ef80
#define ADDR_GameScreen_Activate 0x08397bcc
#define ADDR_GameScreen_Deactivate 0x08397de4
#define ADDR_GameScreen_StopGame 0x0811a940
#define ADDR_GameSettings_GetValue 0x082bdf20
#define ADDR_GameSettings_ReadLanguageIndex 0x0807c04c
#define ADDR_GameSettings_ReadMappedString 0x08073f5c
#define ADDR_GameSound_Construct 0x081eb004
#define ADDR_GameSound_Create 0x082c03b8
#define ADDR_GameSound_Destroy 0x082c0470
#define ADDR_GameSound_GetBitsPerSample 0x082c04d4
#define ADDR_GameSound_GetByteCount 0x082c05ac
#define ADDR_GameSound_GetChannels 0x082c06c0
#define ADDR_GameSound_GetData 0x082c0578
#define ADDR_GameSound_GetFlagC 0x082c0544
#define ADDR_GameSound_GetFlags 0x082c05e0
#define ADDR_GameSound_GetLeadInMilliseconds 0x082c0790
#define ADDR_GameSound_GetNext 0x082c068c
#define ADDR_GameSound_GetPan 0x082c06f4
#define ADDR_GameSound_GetPlayCount 0x082c061c
#define ADDR_GameSound_GetSampleRate 0x082c07c4
#define ADDR_GameSound_GetSpeed 0x082c0728
#define ADDR_GameSound_GetSpeedScale 0x082c04cc
#define ADDR_GameSound_GetState 0x082c0650
#define ADDR_GameSound_GetTailMilliseconds 0x082c075c
#define ADDR_GameSound_GetVoicePosition 0x082c0508
#define ADDR_GameSound_GetVolume 0x082c07f8
#define ADDR_GameSound_GetZero 0x082c04c4
#define ADDR_GameSound_IsPlaying 0x082c082c
#define ADDR_GameSound_Pause 0x082c0870
#define ADDR_GameSound_Play 0x082c08b4
#define ADDR_GameSound_Resume 0x082c0900
#define ADDR_GameSound_SetBitsPerSample 0x082c0944
#define ADDR_GameSound_SetByteCount 0x082c0a08
#define ADDR_GameSound_SetChainState 0x081eafcc
#define ADDR_GameSound_SetChannels 0x082c0bdc
#define ADDR_GameSound_SetData 0x082c09c4
#define ADDR_GameSound_SetFlagC 0x082c0984
#define ADDR_GameSound_SetFlags 0x082c0a48
#define ADDR_GameSound_SetLeadInMilliseconds 0x082c0cdc
#define ADDR_GameSound_SetMusicDuck 0x082c0b40
#define ADDR_GameSound_SetNext 0x082c0b88
#define ADDR_GameSound_SetPan 0x082c0c1c
#define ADDR_GameSound_SetPlayCount 0x082c0a88
#define ADDR_GameSound_SetSampleRate 0x082c0d1c
#define ADDR_GameSound_SetSpeed 0x082c0c5c
#define ADDR_GameSound_SetState 0x082c0ac8
#define ADDR_GameSound_SetTailMilliseconds 0x082c0c9c
#define ADDR_GameSound_SetVolume 0x082c0d5c
#define ADDR_GameSound_Stop 0x082c0d9c
#define ADDR_GameSound_Unused 0x082c0de0
#define ADDR_GameSystem_GetBacklightLevel 0x082bdd18
#define ADDR_GameSystem_GetBatteryLevel 0x082bdd28
#define ADDR_GameSystem_GetDateTime 0x082bddbc
#define ADDR_GameSystem_GetGameName 0x082bdd4c
#define ADDR_GameSystem_GetGamesPlatformId 0x082bdce0
#define ADDR_GameSystem_GetPath 0x082bde10
#define ADDR_GameSystem_IsExternalPowerConnected 0x082c0e24
#define ADDR_GameSystem_IsModelCode1 0x082bdf04
#define ADDR_GameSystem_SetBacklightDimmed 0x082bd9bc
#define ADDR_GameSystem_SetBacklightEnabled 0x082c0f90
#define ADDR_GameSystem_SetBacklightLevel 0x082c0fa8
#define ADDR_GameSystem_Sleep 0x082bd9b8
#define ADDR_GameUserList_Add 0x0812bb00
#define ADDR_GameUserList_Transfer 0x0812bb78
#define ADDR_GameUser_Add 0x082c0fc0
#define ADDR_GameUser_CopyDateAdded 0x082c10a8
#define ADDR_GameUser_CopyDateModified 0x082c10d8
#define ADDR_GameUser_FindById 0x082c1004
#define ADDR_GameUser_GetAt 0x082c1058
#define ADDR_GameUser_GetCount 0x082c1090
#define ADDR_GameUser_GetId 0x082c1108
#define ADDR_GameUser_GetName 0x082c1118
#define ADDR_GameUser_Remove 0x082c0fe8
#define ADDR_GameUser_SetName 0x082c1128
#define ADDR_GamesMenuScreenController_Deactivate 0x0839736c
#define ADDR_GamesMenu_HandleSelect 0x081010d8
#define ADDR_GamesService_AbortGame 0x080f55a4
#define ADDR_GamesService_BuildList 0x080f543c
#define ADDR_GamesService_ClearList 0x080f5858
#define ADDR_GamesService_ClearPendingArtworkRow 0x080f689c
#define ADDR_GamesService_FinishGame 0x080f6618
#define ADDR_GamesService_Get 0x080f5d54
#define ADDR_GamesService_GetArtworkId 0x080f5af0
#define ADDR_GamesService_GetArtworkPath 0x080f6264
#define ADDR_GamesService_GetArtworkStorage 0x080f55cc
#define ADDR_GamesService_GetIndexedProperty 0x080f63b8
#define ADDR_GamesService_HandleEvent 0x080f6a18
#define ADDR_GamesService_Init 0x080f62b0
#define ADDR_GamesService_IsGameActive 0x080f51bc
#define ADDR_GamesService_RequestSelectedGameLaunch 0x080f6708
#define ADDR_GamesService_ResetAfterGame 0x080f6918
#define ADDR_GamesService_ScanRoot 0x080f5b48
#define ADDR_GamesService_StopGame 0x080f591c
#define ADDR_GeniusDatabase_Close 0x08114a88
#define ADDR_GeniusDatabase_Get 0x081eaf84
#define ADDR_GeniusDatabase_Open 0x08114a98
#define ADDR_GeniusHost_Create 0x0814f32c
#define ADDR_GeniusLib_CreateMixPlaylist 0x082c13c0
#define ADDR_GeniusLib_CreatePlaylist 0x082c1720
#define ADDR_GeniusLib_CreateSession 0x082c16d4
#define ADDR_GeniusLib_GetVersionLimits 0x082c1744
#define ADDR_GeniusLib_Inflate 0x082c1548
#define ADDR_GeniusLib_NextTrack 0x082c1730
#define ADDR_GeniusMix_GetInstance 0x081aaeec
#define ADDR_GeniusMix_IsPlaying 0x081ab910
#define ADDR_GeniusMix_IsSelectedPlaying 0x081abf1c
#define ADDR_GeniusMix_Load 0x081aaf1c
#define ADDR_GeniusMix_SelectNext 0x081abff4
#define ADDR_GeniusMix_SelectPrevious 0x081ac068
#define ADDR_GeniusMix_Start 0x081abc00
#define ADDR_GeniusMix_Unload 0x081abbd0
#define ADDR_GeniusMixes_DispatchAction 0x0822bab0
#define ADDR_GeniusMixes_HandlePlaylistReady 0x0822bfdc
#define ADDR_GeniusMixes_HandleSelectMix 0x0822bd08
#define ADDR_GeniusPlaylistBuilder_AddNext 0x08164760
#define ADDR_GeniusPlaylistBuilder_Fill 0x08164574
#define ADDR_GeniusPlaylistBuilder_HasMinimum 0x081647e8
#define ADDR_GeniusPlaylistBuilder_Release 0x0816445c
#define ADDR_GeniusPlaylistBuilder_Start 0x0816435c
#define ADDR_GeniusPlaylist_RestoreFromFile 0x080a02f4
#define ADDR_GeniusPlaylist_WriteFile 0x080aa4c0
#define ADDR_GeniusQueries_Create 0x0814f254
#define ADDR_GeniusQueries_ReadConfig 0x0814eff8
#define ADDR_GeniusQueries_ReadMetadata 0x0814f0fc
#define ADDR_GeniusQueries_ReadSimilarities 0x0814f1a4
#define ADDR_GeniusSession_FetchMetadata 0x0825ee10
#define ADDR_GeniusSession_FetchSimilarities 0x0825f608
#define ADDR_GeniusSession_ParseConfig 0x0825f3d0
#define ADDR_GeniusSliderView_CreateFromDescriptor 0x0819658c
#define ADDR_GeniusSliderView_Draw 0x08196d2c
#define ADDR_GeniusSliderView_DrawFill 0x08196b34
#define ADDR_GeniusSliderView_DrawIcon 0x08196c74
#define ADDR_GeniusSliderView_DrawKnob 0x0819661c
#define ADDR_GeniusSliderView_DrawLabel 0x08196dd4
#define ADDR_GeniusSliderView_DrawWell 0x08196edc
#define ADDR_GeniusSliderView_HandleWheel 0x08196844
#define ADDR_GeniusSliderView_LoadBitmapCaches 0x081966b8
#define ADDR_GeniusSliderView_ResetKnob 0x08196830
#define ADDR_Genius_AddRowToOnTheGo 0x0821cdd0
#define ADDR_Genius_BuildAndShowContextualMenu 0x0821d0cc
#define ADDR_Genius_CanStartForItem 0x08122028
#define ADDR_Genius_DispatchAction 0x0821c0e4
#define ADDR_Genius_GetInstance 0x08121a4c
#define ADDR_Genius_GetItem 0x08121a7c
#define ADDR_Genius_GetVersionLimits 0x08191d48
#define ADDR_Genius_Load 0x08191d9c
#define ADDR_Genius_MapVisibleRow 0x08122180
#define ADDR_Genius_SavePlaylist 0x08121dac
#define ADDR_Genius_StartForItem 0x08122088
#define ADDR_GenresController_SelectRow 0x0821d4d8
#define ADDR_GetCachedHardwareVersion 0x080db42c
#define ADDR_GlobalController_HandleAction 0x081c3a1c
#define ADDR_GlyphCache_Build 0x081041a4
#define ADDR_GlyphCache_Contains 0x0828e890
#define ADDR_GlyphCache_FreeStrike 0x08104bfc
#define ADDR_GlyphCache_GetForFont 0x08104818
#define ADDR_GlyphCache_GetGlyph 0x0828e93c
#define ADDR_GlyphCache_PurgeStrikes 0x08104c6c
#define ADDR_GlyphStrike_Fill 0x081048bc
#define ADDR_GpioInterrupt_Disable 0x08362030
#define ADDR_GpioInterrupt_Enable 0x08362068
#define ADDR_GpioInterrupt_HandleGroup 0x22002ee0
#define ADDR_GpioInterrupt_Install 0x080404c4
#define ADDR_GpioInterrupt_SetPolarity 0x08362130
#define ADDR_Gpio_ApplyConfig 0x083603dc
#define ADDR_Gpio_Configure 0x08361fe4
#define ADDR_Gpio_ReadPin 0x08362100
#define ADDR_Gpio_SaveConfig 0x0836041c
#define ADDR_Gpio_WritePin 0x08362178
#define ADDR_GraniteLayerManager_Construct 0x081cf1d4
#define ADDR_GraniteLayerManager_Get 0x081ce7a0
#define ADDR_GraniteLayerManager_GetLayer 0x081cef94
#define ADDR_GraniteLayerManager_IsUnused 0x081ced34
#define ADDR_GraniteLayerManager_LockLayers 0x081ce8d8
#define ADDR_GraniteLayerManager_PopOrder 0x081ceff4
#define ADDR_GraniteLayerManager_PushOrder 0x081cf120
#define ADDR_GraniteLayerManager_Resume 0x081ce99c
#define ADDR_GraniteLayerManager_RunDriverUpdate 0x081ceeb4
#define ADDR_GraniteLayerManager_SetBackgroundColor 0x081cec2c
#define ADDR_GraniteLayerManager_SetDriverCallback 0x081cef04
#define ADDR_GraniteLayerManager_SetLayerInUse 0x081ce85c
#define ADDR_GraniteLayerManager_SetLayerOrder 0x082837e8
#define ADDR_GraniteLayerManager_SetOrder 0x081cf068
#define ADDR_GraniteLayerManager_SetTVConnection 0x081ced60
#define ADDR_GraniteLayerManager_SetTVOrder 0x081cec3c
#define ADDR_GraniteLayerManager_SetTVStandard 0x081cea18
#define ADDR_GraniteLayerManager_SetTVWideScreen 0x081cee00
#define ADDR_GraniteLayerManager_SetVideoFit 0x081cece8
#define ADDR_GraniteLayerManager_StartDriverTask 0x081ce6c8
#define ADDR_GraniteLayerManager_StartTVOut 0x081cf07c
#define ADDR_GraniteLayerManager_StopTVOut 0x081cf1a0
#define ADDR_GraniteLayerManager_Suspend 0x081ce900
#define ADDR_GraniteLayerManager_SyncSurfaces 0x081ced74
#define ADDR_GraniteLayerManager_UnlockLayers 0x081ce974
#define ADDR_GraniteLayerManager_Update 0x081cea28
#define ADDR_GraphicsContext_ClearRect 0x0825ad4c
#define ADDR_GraphicsContext_ConstructDefault 0x0825b008
#define ADDR_GraphicsContext_CopyRect 0x08259568
#define ADDR_GraphicsContext_Destroy 0x0825b038
#define ADDR_GraphicsContext_DrawCharacters 0x0825abd4
#define ADDR_GraphicsContext_DrawLine 0x0825aab8
#define ADDR_GraphicsContext_DrawUtf16 0x0825ac60
#define ADDR_GraphicsContext_DrawUtf8 0x08259648
#define ADDR_GraphicsContext_DrawUtf8InWidth 0x08259d7c
#define ADDR_GraphicsContext_DrawUtf8Truncated 0x0825a29c
#define ADDR_GraphicsContext_DrawWrappedCharacters 0x08259710
#define ADDR_GraphicsContext_DrawWrappedTruncated 0x0825a7fc
#define ADDR_GraphicsContext_DrawWrappedUtf8 0x08259b30
#define ADDR_GraphicsContext_FillRect 0x0825ae34
#define ADDR_GraphicsContext_FitWidth 0x08259e6c
#define ADDR_GraphicsContext_FrameRect 0x0825adbc
#define ADDR_GraphicsContext_GetFontAscent 0x08298784
#define ADDR_GraphicsContext_GetFontDescent 0x082987b8
#define ADDR_GraphicsContext_GetFontLineHeight 0x0829878c
#define ADDR_GraphicsContext_InitFromBitmapResource 0x0825af2c
#define ADDR_GraphicsContext_InitWithBitmap 0x0825aefc
#define ADDR_GraphicsContext_MeasureUtf8 0x08259d10
#define ADDR_GraphicsContext_MeasureWrappedCharacters 0x0825a544
#define ADDR_GraphicsContext_MeasureWrappedUtf8 0x0825a9e0
#define ADDR_GraphicsContext_SetBackgroundColor 0x08259b20
#define ADDR_GraphicsContext_SetColor 0x08259b28
#define ADDR_GraphicsContext_SetDrawMode 0x082596fc
#define ADDR_GraphicsContext_SetFont 0x0825aba8
#define ADDR_GraphicsContext_SetOrigin 0x0825aef0
#define ADDR_GraphicsContext_SetTextPen 0x0825aba0
#define ADDR_GraphicsManagerTask_Run 0x0815b59c
#define ADDR_GraphicsManager_Init 0x08148a50
#define ADDR_GraphicsManager_Update 0x08148ac4
#define ADDR_GrowWindowTransition_Construct 0x08105550
#define ADDR_H264Decoder_ClearRegisters 0x081b6a14
#define ADDR_H264Decoder_Close 0x081b7120
#define ADDR_H264Decoder_Construct 0x081b7220
#define ADDR_H264Decoder_DecodeFrame 0x081b6ee8
#define ADDR_H264Decoder_EnableInterrupt 0x0804b354
#define ADDR_H264Decoder_Get 0x081b69ac
#define ADDR_H264Decoder_GetPictureInfo 0x081b63f8
#define ADDR_H264Decoder_OnInterrupt 0x0804b36c
#define ADDR_H264Decoder_Open 0x081b6a80
#define ADDR_H264Decoder_Reset 0x081b6a64
#define ADDR_H264Decoder_RunHardware 0x081b65c4
#define ADDR_HPhoneDetTask_Run 0x08389e8c
#define ADDR_HardwareEvent_Deliver 0x08059984
#define ADDR_HardwareEvent_Dispatch 0x081dc214
#define ADDR_HardwareEvent_HandleChanges 0x080559dc
#define ADDR_HardwareEvent_MapSource 0x080d9f18
#define ADDR_HardwareEvent_Post 0x0807c5b4
#define ADDR_HardwareEvent_PostWithArgument 0x0807c5bc
#define ADDR_HardwareEvent_SetHandler 0x08059580
#define ADDR_HardwareTest_Get 0x08251074
#define ADDR_HardwareTest_PlayTone 0x08251320
#define ADDR_HardwareTest_PostKey 0x082513cc
#define ADDR_HardwareTest_Reset 0x082513b8
#define ADDR_HardwareTest_SetAnalogPlayback 0x08251318
#define ADDR_HardwareTest_SetBacklight 0x08251308
#define ADDR_HardwareTest_SetUSBRole 0x08251384
#define ADDR_HardwareTest_Sleep 0x082513bc
#define ADDR_HeadphoneJack_IsPlugged 0x080948d4
#define ADDR_HeadphoneJack_ReadPin 0x080c8e94
#define ADDR_HeapBuffer_Create 0x080522c0
#define ADDR_HeapBuffer_CreateUnzeroed 0x0805225c
#define ADDR_HeapBuffer_Destroy 0x08052178
#define ADDR_HeapBuffer_GetLength 0x0805221c
#define ADDR_HeapBuffer_Grow 0x08052334
#define ADDR_HeapBuffer_Resize 0x080523c0
#define ADDR_Heap_AddRegion 0x08192954
#define ADDR_Heap_Allocate 0x08052324
#define ADDR_Heap_AllocateBlock 0x08192a34
#define ADDR_Heap_AllocateWithTag 0x080e085c
#define ADDR_Heap_AllocateZeroed 0x0805232c
#define ADDR_Heap_Construct 0x08192f90
#define ADDR_Heap_CountBlock 0x08193100
#define ADDR_Heap_Free 0x080521c0
#define ADDR_Heap_FreeBlock 0x08192ec8
#define ADDR_Heap_FreeIfSet 0x0803e69c
#define ADDR_Heap_FreeWithTag 0x080dcb50
#define ADDR_Heap_GetTotalBytes 0x0809cc58
#define ADDR_Heap_InsertFreeBlock 0x08192d00
#define ADDR_Heap_Lock 0x081930b8
#define ADDR_Heap_TakeFreeBlock 0x08192814
#define ADDR_Heap_Unlock 0x081927d0
#define ADDR_HfsBTreeFile_Construct 0x081b5c90
#define ADDR_HfsBTreeFile_CreateNodeCache 0x081b5b28
#define ADDR_HfsBTreeFile_GetBlock 0x081b58a4
#define ADDR_HfsBTreeFile_Open 0x081b5c2c
#define ADDR_HfsBTreeFile_ReleaseBlock 0x081b5a10
#define ADDR_HfsFork_Construct 0x0812c428
#define ADDR_HfsFork_ReadSectors 0x0812bf78
#define ADDR_HfsFork_TransferSectors 0x0812c2bc
#define ADDR_HfsFork_WriteSectors 0x0812c0ec
#define ADDR_HfsVolume_Close 0x081b527c
#define ADDR_HfsVolume_Construct 0x081b5698
#define ADDR_HfsVolume_DeleteFile 0x081b3eb4
#define ADDR_HfsVolume_GetInfo 0x081b4a9c
#define ADDR_HfsVolume_GetTimes 0x081b4070
#define ADDR_HfsVolume_Mount 0x081b532c
#define ADDR_HfsVolume_Open 0x081b50f4
#define ADDR_HfsVolume_Read 0x081b54f4
#define ADDR_HfsVolume_ResolveParent 0x081b4d30
#define ADDR_HfsVolume_Unmount 0x081b54c0
#define ADDR_HfsVolume_Write 0x081b5638
#define ADDR_Hfs_MountVolume 0x08157760
#define ADDR_Hibernate_Enter 0x080a12d8
#define ADDR_Hibernate_RestoreIram 0x080aa3d4
#define ADDR_Hibernate_Resume 0x080d257c
#define ADDR_Hibernate_WriteHeader 0x080bf17c
#define ADDR_HoldSwitch_GetLogicalState 0x0807c010
#define ADDR_HoldSwitch_NotifyRawChange 0x080c75f8
#define ADDR_HoldSwitch_ReadHardwareBit 0x082dc010
#define ADDR_HoldSwitch_ReadSetting 0x08088f60
#define ADDR_I2C0_HandleInterrupt 0x0836237c
#define ADDR_I2C0_Lock 0x0805f66c
#define ADDR_I2C0_Read 0x08362384
#define ADDR_I2C0_RecoverBus 0x08362560
#define ADDR_I2C0_Unlock 0x0805970c
#define ADDR_I2C0_Write 0x083625b8
#define ADDR_I2SDevice_Configure 0x080ed220
#define ADDR_I2SDevice_Construct 0x080ed348
#define ADDR_I2SDevice_QueueTransfer 0x080ed294
#define ADDR_I2SDevice_StartTransfer 0x080ed2c4
#define ADDR_I2S_Configure 0x220087e8
#define ADDR_I2S_Configure_thunk 0x0802d158
#define ADDR_I2S_GetBase 0x22004cc4
#define ADDR_I2S_Start 0x22008884
#define ADDR_I2S_Start_thunk 0x0802d168
#define ADDR_IAPArtwork_GetLibrary 0x0812f414
#define ADDR_IAPArtwork_SendFormats 0x0812e9cc
#define ADDR_IAPArtwork_SendTrackArtworkData 0x0812ec50
#define ADDR_IAPArtwork_SendTrackArtworkTimes 0x0812efcc
#define ADDR_IAPDigitalAudio_ChooseRate 0x081e82c8
#define ADDR_IAPDigitalAudio_HandleCommand 0x081e7aec
#define ADDR_IAPDigitalAudio_HandleEvent 0x081e7e7c
#define ADDR_IAPDigitalAudio_IsRateSupported 0x081e8040
#define ADDR_IAPDigitalAudio_Reset 0x081e80f0
#define ADDR_IAPDigitalAudio_SendTrackAudioAttributes 0x081e8180
#define ADDR_IAPDisabledLingo_Construct 0x08189820
#define ADDR_IAPDisplayRemote_HandleCommand 0x081f3768
#define ADDR_IAPDisplayRemote_HandleEvent 0x081f3ef8
#define ADDR_IAPEqualizer_HandleCommand 0x081d82c8
#define ADDR_IAPEqualizer_HandleEvent 0x081d86c8
#define ADDR_IAPEqualizer_RequestCurrentPreset 0x081d8cc8
#define ADDR_IAPEqualizer_RequestPresetCount 0x081d8d60
#define ADDR_IAPEqualizer_RequestPresetName 0x081d8ad8
#define ADDR_IAPEqualizer_SendPreset 0x081d8e68
#define ADDR_IAPExtendedInterface_EnterRemoteUI 0x0819fb24
#define ADDR_IAPExtendedInterface_ExitRemoteUI 0x0819f4ac
#define ADDR_IAPExtendedInterface_GetRemoteUIMode 0x0819f394
#define ADDR_IAPExtendedInterface_GetTrackArtworkData 0x081a3170
#define ADDR_IAPExtendedInterface_GetTrackArtworkTimes 0x081a3320
#define ADDR_IAPExtendedInterface_HandleCommand 0x0819ea00
#define ADDR_IAPExtendedInterface_SendChapterInfo 0x081a485c
#define ADDR_IAPExtendedInterface_SendChapterName 0x081a4950
#define ADDR_IAPExtendedInterface_SendChapterPlayStatus 0x081a4ac0
#define ADDR_IAPExtendedInterface_SetChapter 0x081a4374
#define ADDR_IAPExtendedInterface_SetDisplayImage 0x081a1f50
#define ADDR_IAPGeneral_HandleCommand 0x08183714
#define ADDR_IAPGeneral_HandleEvent 0x08184080
#define ADDR_IAPHardwareTest_HandleCommand 0x0812f518
#define ADDR_IAPHardwareTest_HandleEvent 0x0812f8cc
#define ADDR_IAPIncomingThread_Create 0x081cc820
#define ADDR_IAPIncoming_HandleData 0x081cc690
#define ADDR_IAPIncoming_HandleMessage 0x081cc9f4
#define ADDR_IAPIncoming_HandlePacket 0x081cca8c
#define ADDR_IAPIncoming_Post 0x081cce10
#define ADDR_IAPIncoming_PostData 0x081cd030
#define ADDR_IAPIncoming_PostPacket 0x081ccf24
#define ADDR_IAPIncoming_ResumeTransport 0x081ccfbc
#define ADDR_IAPLingo_AddOpenRequest 0x0812e628
#define ADDR_IAPLingo_TakeOpenRequest 0x0812e56c
#define ADDR_IAPManager_Create 0x0815af58
#define ADDR_IAPManager_Get 0x0815ae0c
#define ADDR_IAPManager_GetModes 0x0815ae44
#define ADDR_IAPManager_GetPortAuthState 0x0812e1dc
#define ADDR_IAPManager_HandleEvent 0x0815aa30
#define ADDR_IAPManager_IsPortAuthenticated 0x0812e3e4
#define ADDR_IAPManager_ReceivePacket 0x0815ace4
#define ADDR_IAPMicrophone_HandleCommand 0x081cd2bc
#define ADDR_IAPMicrophone_HandleEvent 0x081cd4b4
#define ADDR_IAPPorts_GetLingoEvents 0x08189be0
#define ADDR_IAPPorts_GetTransport 0x081898a8
#define ADDR_IAPPorts_ResetPort 0x081899a0
#define ADDR_IAPPorts_SetLingoEvents 0x08189bf4
#define ADDR_IAPPorts_SetTransport 0x08189880
#define ADDR_IAPSimpleRemote_HandleCommand 0x081e875c
#define ADDR_IAPSimpleRemote_HandleEvent 0x081e8cfc
#define ADDR_IAPSports_HandleCommand 0x08159408
#define ADDR_IAPSports_HandleEvent 0x081599c8
#define ADDR_IAPStorage_CloseFile 0x0818bce0
#define ADDR_IAPStorage_FinishFeatureFile 0x0818c398
#define ADDR_IAPStorage_HandleCommand 0x0818ade0
#define ADDR_IAPStorage_HandleEvent 0x0818b6fc
#define ADDR_IAPStorage_OpenFeatureFile 0x0818c038
#define ADDR_IAPStorage_OpenFile 0x0818bd90
#define ADDR_IAPStorage_WriteFile 0x0818bea8
#define ADDR_IAPTransmitter_HandleEvent 0x081f6fe0
#define ADDR_IAPTuner_HandleEvent 0x0818a120
#define ADDR_IAPTuner_HandlePacket 0x08189cf8
#define ADDR_IAPUSBHost_HandleCommand 0x081ff04c
#define ADDR_IAPUSBHost_HandleEvent 0x081ff1f0
#define ADDR_IAP_BuildPacketFrame 0x080ebc38
#define ADDR_IAP_GetPacketAccessoryId 0x080ebd1c
#define ADDR_IAP_GetPacketFrame 0x080ebd34
#define ADDR_IAP_GetPacketFrameLength 0x080ec040
#define ADDR_IAP_GetPayloadLimit 0x08114a20
#define ADDR_IAP_HandleDeviceAuthenticationSignature 0x081892b8
#define ADDR_IAP_SetAccessoryAuthState 0x08185e18
#define ADDR_IAP_VerifyDeviceSignatureAlternate 0x081592fc
#define ADDR_IAP_VerifyDeviceSignatureRSA 0x0812dca8
#define ADDR_ID3v2_SyncsafeToUint32 0x080ed39c
#define ADDR_IRQ_DisableSave 0x083924e0
#define ADDR_IRQ_Dispatch 0x22008150
#define ADDR_IRQ_Entry 0x22003080
#define ADDR_IRQ_RestoreState 0x083924d8
#define ADDR_ITunesDB_CheckHash 0x083897f0
#define ADDR_ITunesDB_CheckSignature 0x0808cc64
#define ADDR_ITunesDB_CreateHash 0x0838d48c
#define ADDR_ITunesDB_DeriveHashKey 0x08038718
#define ADDR_ITunesDB_ExpandHashPair 0x0838f710
#define ADDR_ITunesDB_GetFileTime 0x080471ac
#define ADDR_ITunesDB_ImportCachedString 0x080cdee0
#define ADDR_ITunesDB_ImportLibrary 0x08058afc
#define ADDR_ITunesDB_ImportLocation 0x080da060
#define ADDR_ITunesDB_ImportPlaylistDataset 0x0808979c
#define ADDR_ITunesDB_ImportPlaylistOrderIndex 0x080b3428
#define ADDR_ITunesDB_ImportString 0x080b34fc
#define ADDR_ITunesDB_ImportTrackDataset 0x0808a488
#define ADDR_ITunesDB_MapSortType 0x080cbb14
#define ADDR_ITunesDB_ReadDeviceId 0x0809babc
#define ADDR_ITunesDB_ReadImportBytes 0x08068fd4
#define ADDR_ITunesDB_SkipImportBytes 0x08069000
#define ADDR_ITunesDB_UpdateHash 0x08063570
#define ADDR_ITunesDB_ZeroHeaderTail 0x0809b5c0
#define ADDR_ITunesUEpisodes_BuildAndShowContextualMenu 0x08230d2c
#define ADDR_ITunesUEpisodes_DispatchAction 0x08230ad8
#define ADDR_IconMenuRow_Initialize 0x08254934
#define ADDR_IconTitleMenuRow_Initialize 0x082544e4
#define ADDR_Id3File_ReadLyrics 0x0815cb9c
#define ADDR_IdleClock_Create 0x0820df38
#define ADDR_IdleClock_Delete 0x08217c48
#define ADDR_IdleClock_Destroy 0x08217c60
#define ADDR_ImportGlyphFields_AddUtf16 0x081c346c
#define ADDR_ImportGlyphFields_Get 0x081c34dc
#define ADDR_ImportGlyphFields_GetField 0x081c3510
#define ADDR_ImportGlyphFields_Release 0x081c3528
#define ADDR_Indexed16_ToRgb565 0x080cd2d4
#define ADDR_Indexed16_ToYuv420 0x080db9b0
#define ADDR_InputEvent_BuildName 0x0826c1b8
#define ADDR_InputWheel_AccumulateMotion 0x08093718
#define ADDR_InputWheel_ConsumeMotion 0x080dae38
#define ADDR_InputWheel_ConsumeMotionAndExtra 0x080d1a78
#define ADDR_InputWheel_ConvertPosition 0x080a7bec
#define ADDR_InputWheel_NotifyMotion 0x0807c9f4
#define ADDR_InputWheel_PostNotification 0x08056a10
#define ADDR_Input_FilterButton 0x0809fb80
#define ADDR_Input_HandleButton 0x08056900
#define ADDR_Input_PostKey 0x08192538
#define ADDR_Input_ReleaseAllKeys 0x081923cc
#define ADDR_InstructionCache_InvalidateAll 0x220031b8
#define ADDR_InterruptController_ClearHandler 0x22004d6c
#define ADDR_InterruptController_ClearHandler_thunk 0x0802d1d0
#define ADDR_InterruptController_Disable 0x22004d10
#define ADDR_InterruptController_Disable_thunk 0x0802d1c0
#define ADDR_InterruptController_Enable 0x22004df4
#define ADDR_InterruptController_Enable_thunk 0x0802d1d8
#define ADDR_InterruptController_Get 0x22004d9c
#define ADDR_InterruptController_Get_thunk 0x0802d1b8
#define ADDR_InterruptController_Init 0x22004e98
#define ADDR_InterruptController_SetHandler 0x22004d40
#define ADDR_InterruptController_SetHandler_thunk 0x0802d1c8
#define ADDR_Interrupt_Attach 0x0815c2c8
#define ADDR_Interrupt_Destroy 0x0815c328
#define ADDR_Interrupt_Detach 0x0815c2e0
#define ADDR_Interrupt_Disable 0x0815c290
#define ADDR_Interrupt_Enable 0x0815c300
#define ADDR_Interrupt_Init 0x0815c318
#define ADDR_Interrupt_InstallBootHandlers 0x0804d4dc
#define ADDR_Interrupt_SetHandler 0x0815c2a8
#define ADDR_Interrupts_MaskAll 0x22001e70
#define ADDR_Interrupts_Restore 0x22001e84
#define ADDR_JpegDecoder_Cleanup 0x080ac7e8
#define ADDR_JpegDecoder_Decode 0x0807c094
#define ADDR_JpegDecoder_OnInterrupt 0x080721d8
#define ADDR_JpegDecoder_ParseFrame 0x080df3b0
#define ADDR_JpegDecoder_ParseHuffmanTables 0x080df094
#define ADDR_JpegDecoder_ParseQuantTables 0x080df24c
#define ADDR_JpegDecoder_ParseScan 0x080df4b4
#define ADDR_JpegDecoder_ReadSegment 0x0806f974
#define ADDR_JpegDecoder_Run 0x0807e878
#define ADDR_JpegDecoder_StartPass 0x08090d50
#define ADDR_JpegDecoder_WriteBlocks 0x080a4fc8
#define ADDR_JpegRequests_Add 0x08206534
#define ADDR_JpegRequests_Construct 0x08206658
#define ADDR_JpegRequests_Destroy 0x08206680
#define ADDR_JpegRequests_TakePixels 0x082064c0
#define ADDR_JpegThumbs_DecodeMemory 0x081583ac
#define ADDR_JpegThumbs_DecodeToFormats 0x0815810c
#define ADDR_KernelLock_Wait 0x08098e58
#define ADDR_KernelSemaphore_Allocate 0x0804b8dc
#define ADDR_KernelSemaphore_Free 0x0804b640
#define ADDR_KernelSemaphore_WaitTimeout 0x0804bab0
#define ADDR_Kernel_AckMessage 0x22003b84
#define ADDR_Kernel_AckMessage_thunk 0x0802d1b0
#define ADDR_Kernel_AllocateTask 0x22003b8c
#define ADDR_Kernel_AllocateTask_thunk 0x0802cf50
#define ADDR_Kernel_AllocateTimer 0x22003bac
#define ADDR_Kernel_AllocateTimer_thunk 0x0802d040
#define ADDR_Kernel_ApplyPriority 0x082b9c04
#define ADDR_Kernel_BlockTasks 0x22003bd0
#define ADDR_Kernel_CallService 0x0802dca8
#define ADDR_Kernel_ClearSemaphore 0x220040ac
#define ADDR_Kernel_DefineQueue 0x22003c08
#define ADDR_Kernel_DefineQueue_thunk 0x0802cf90
#define ADDR_Kernel_DefineTask 0x22003cb8
#define ADDR_Kernel_DelayTask 0x22003d64
#define ADDR_Kernel_DelayTask_thunk 0x0802cfb0
#define ADDR_Kernel_Dequeue 0x22003d90
#define ADDR_Kernel_Dequeue_thunk 0x0802cf98
#define ADDR_Kernel_Elapsed 0x22003dc8
#define ADDR_Kernel_Elapsed_thunk 0x0802d390
#define ADDR_Kernel_Enqueue 0x22003de8
#define ADDR_Kernel_Enqueue_thunk 0x0802cf68
#define ADDR_Kernel_FreeTimer 0x22003e3c
#define ADDR_Kernel_FreeTimer_thunk 0x0802d038
#define ADDR_Kernel_GetCurrentTask 0x22003ed0
#define ADDR_Kernel_GetCurrentTask_thunk 0x0802cf88
#define ADDR_Kernel_GetPriority 0x22003e64
#define ADDR_Kernel_GetPriority_thunk 0x0802cff0
#define ADDR_Kernel_GetResourceOwner 0x22003e90
#define ADDR_Kernel_GetResourceOwner_thunk 0x0802d078
#define ADDR_Kernel_GetSemaphoreName 0x0839000c
#define ADDR_Kernel_GetSemaphoreState 0x22003ec0
#define ADDR_Kernel_GetStepCount 0x22003f0c
#define ADDR_Kernel_GetStepCount_thunk 0x0802d0c8
#define ADDR_Kernel_GetTaskName 0x08390058
#define ADDR_Kernel_GetTaskThread 0x22003ee4
#define ADDR_Kernel_GetTaskThread_thunk 0x0802cf80
#define ADDR_Kernel_GetVersion 0x2200437c
#define ADDR_Kernel_HandleTick 0x22001d74
#define ADDR_Kernel_LockResource 0x22003ff0
#define ADDR_Kernel_LockResourceTimeout 0x22003f28
#define ADDR_Kernel_LockResourceTimeout_thunk 0x0802d070
#define ADDR_Kernel_LockResource_thunk 0x0802cf30
#define ADDR_Kernel_PaintStack 0x08388770
#define ADDR_Kernel_ReceiveMessageTimeout 0x220040cc
#define ADDR_Kernel_ReceiveMessageTimeout_thunk 0x0802d3b0
#define ADDR_Kernel_ReceiveMessageWait 0x2200411c
#define ADDR_Kernel_ReceiveMessageWait_thunk 0x0802d1a8
#define ADDR_Kernel_ResumeTask 0x22004158
#define ADDR_Kernel_SendMessage 0x22004174
#define ADDR_Kernel_SendMessageWait 0x220041ac
#define ADDR_Kernel_SendMessageWait_thunk 0x0802cf40
#define ADDR_Kernel_SendMessage_thunk 0x0802d058
#define ADDR_Kernel_SetCurrentPriority 0x080d94d4
#define ADDR_Kernel_SetPriority 0x22003bec
#define ADDR_Kernel_SetPriority_thunk 0x0802cff8
#define ADDR_Kernel_SetResourceInherit 0x22003c48
#define ADDR_Kernel_SetResourceInherit_thunk 0x0802cfd8
#define ADDR_Kernel_SetTaskThread 0x22003d20
#define ADDR_Kernel_SetTaskThread_thunk 0x0802cf60
#define ADDR_Kernel_SetTimeSlice 0x22003c7c
#define ADDR_Kernel_SignalSemaphore 0x220041ec
#define ADDR_Kernel_SignalSemaphore_thunk 0x0802cfa0
#define ADDR_Kernel_StartTask 0x22003e20
#define ADDR_Kernel_StartTickTimer 0x22003b28
#define ADDR_Kernel_StartTimer 0x2200421c
#define ADDR_Kernel_StartTimer_thunk 0x0802d048
#define ADDR_Kernel_StopTickTimer 0x22003b20
#define ADDR_Kernel_StopTimer 0x22004250
#define ADDR_Kernel_StopTimer_thunk 0x0802d030
#define ADDR_Kernel_SuspendCurrentTask 0x0804ba50
#define ADDR_Kernel_SuspendTask 0x22004280
#define ADDR_Kernel_SuspendTask_thunk 0x0802cfc0
#define ADDR_Kernel_TerminateTask 0x2200429c
#define ADDR_Kernel_TerminateTask_thunk 0x0802d0a8
#define ADDR_Kernel_UnblockTasks 0x220042b8
#define ADDR_Kernel_UnlockResource 0x220042d4
#define ADDR_Kernel_UnlockResource_thunk 0x0802cf38
#define ADDR_Kernel_WaitAnySemaphore 0x220043bc
#define ADDR_Kernel_WaitAnySemaphore_thunk 0x0802d0d8
#define ADDR_Kernel_WaitSemaphore 0x22004388
#define ADDR_Kernel_WaitSemaphoreTimeout 0x220043e0
#define ADDR_Kernel_WaitSemaphoreTimeout_thunk 0x0802cfc8
#define ADDR_Kernel_WaitSemaphore_thunk 0x0802cfd0
#define ADDR_Kernel_YieldTask 0x22004414
#define ADDR_KeyRepeatTask_Run 0x081921a0
#define ADDR_KeyRepeat_HandleMessage 0x08192448
#define ADDR_KeyRepeat_Init 0x08191ffc
#define ADDR_KeyboardView_Draw 0x08204170
#define ADDR_KeyboardView_DrawKey 0x08203e8c
#define ADDR_KeyboardView_DrawKeyRow 0x08203f6c
#define ADDR_KeyboardView_DrawWell 0x08204320
#define ADDR_KeyedArray_Add 0x0810377c
#define ADDR_KeyedArray_Construct 0x0810391c
#define ADDR_KeyedArray_Find 0x081036dc
#define ADDR_KeyedArray_Get 0x08103798
#define ADDR_KeyedArray_Remove 0x08103880
#define ADDR_KeyedArray_Set 0x081037c0
#define ADDR_LCD_ClockAcquire 0x080beb38
#define ADDR_LCD_ClockRestore 0x080c3284
#define ADDR_LCD_EnterCommandMode 0x080d0f8c
#define ADDR_LCD_InitInterface 0x080c9ca4
#define ADDR_LCD_SendFrameAndWait 0x08086388
#define ADDR_LCD_SetInterfaceConfig 0x080d0ff4
#define ADDR_LCD_StartFrame 0x080baf98
#define ADDR_LCD_WaitFrameIdle 0x080ca2d8
#define ADDR_LCD_WaitWriteReady 0x080c3294
#define ADDR_LCD_WriteCommand 0x080ccd2c
#define ADDR_LCD_WriteCommandBytes 0x080bebc8
#define ADDR_LCD_WriteData 0x080b07c8
#define ADDR_LCD_WriteRegister 0x080c9ce0
#define ADDR_LanguageBanks_Build 0x08195e5c
#define ADDR_LanguageBanks_Construct 0x081964d0
#define ADDR_LanguageBanks_Create 0x08195e2c
#define ADDR_LanguageBanks_Get 0x081957fc
#define ADDR_LanguageBanks_Register 0x08195810
#define ADDR_LanguageResourceService_Construct 0x08122e88
#define ADDR_LanguageResourceService_FormatDate 0x0829085c
#define ADDR_LanguageResourceService_FormatDateString 0x08290a0c
#define ADDR_LanguageResourceService_FormatPattern 0x08290830
#define ADDR_LanguageResourceService_FormatPatternRaw 0x08290dc4
#define ADDR_LanguageResourceService_GetDateStrings 0x08290a78
#define ADDR_LanguageResourceService_GetResource 0x08122cfc
#define ADDR_LanguageResourceService_SelectLanguage 0x08122df0
#define ADDR_LayoutManager_HandleEvent 0x0817a10c
#define ADDR_Layout_Destruct 0x081d6b7c
#define ADDR_Layout_FindInstance 0x08294c8c
#define ADDR_Layout_GetKind 0x081d6ad4
#define ADDR_Layout_PreloadGlyphs 0x081d6624
#define ADDR_LcdDevice_Get 0x081e9918
#define ADDR_LcdDevice_UpdateRect 0x081e9978
#define ADDR_LcdPanelDcs0_Power 0x080d1020
#define ADDR_LcdPanelDcs_Power 0x080d6d24
#define ADDR_LcdPanelDcs_SetMode 0x080dbb40
#define ADDR_LcdPanelDcs_SetWindow 0x080db398
#define ADDR_LcdPanelReg_Power 0x080d1060
#define ADDR_LcdPanelReg_SetMode 0x080d850c
#define ADDR_LcdPanelReg_SetWindow 0x080d2ef8
#define ADDR_LcdPanel_Clear 0x08361b1c
#define ADDR_LcdPanel_GetDescriptor 0x0809ea20
#define ADDR_LcdPanel_GetSyncPin 0x08361bcc
#define ADDR_LcdPanel_GetType 0x08099124
#define ADDR_LcdPanel_Init 0x08361be8
#define ADDR_LcdPanel_RunSequence 0x080b0690
#define ADDR_LcdPanel_SendRect 0x08361e98
#define ADDR_LcdPanel_SetMode 0x083619f4
#define ADDR_LcdPanel_SetPower 0x08361c74
#define ADDR_LcdPanel_Setup 0x080beb64
#define ADDR_LcdPanel_WriteDma 0x08361a14
#define ADDR_LcdPanel_WritePixels 0x08361d6c
#define ADDR_Lcd_SetPowered 0x08060a4c
#define ADDR_LegacyPath_Find 0x08051a74
#define ADDR_LegacyPath_InitUtf8 0x0809f648
#define ADDR_LibraryBrowser_BuildAlbums 0x08130e20
#define ADDR_LibraryBrowser_BuildArtists 0x08130e44
#define ADDR_LibraryBrowser_BuildITunesU 0x081318b4
#define ADDR_LibraryBrowser_BuildPodcasts 0x081314dc
#define ADDR_LibraryBrowser_BuildSeasons 0x08130fe4
#define ADDR_LibraryBrowser_BuildSeries 0x08131344
#define ADDR_LibraryBrowser_BuildSongs 0x08130e3c
#define ADDR_LibraryBrowser_CopyAlbumArtistSubtitle 0x08133168
#define ADDR_LibraryBrowser_CopyAlbumJumpLabel 0x08132d1c
#define ADDR_LibraryBrowser_CopyAlbumName 0x08132508
#define ADDR_LibraryBrowser_CopyArtistName 0x08132718
#define ADDR_LibraryBrowser_CopyComposerName 0x08132b30
#define ADDR_LibraryBrowser_CopyGenreName 0x08132570
#define ADDR_LibraryBrowser_CopyITunesUName 0x08132978
#define ADDR_LibraryBrowser_CopyPodcastName 0x081328f4
#define ADDR_LibraryBrowser_CopySongJumpLabel 0x08132d84
#define ADDR_LibraryBrowser_CopySongTitle 0x081325dc
#define ADDR_LibraryBrowser_Create 0x0825012c
#define ADDR_LibraryBrowser_Destroy 0x08133c30
#define ADDR_LibraryBrowser_GetAlbumArtworkId 0x0813305c
#define ADDR_LibraryBrowser_GetAlbumTrackCount 0x081331f4
#define ADDR_LibraryBrowser_GetAlbumValue 0x08130e4c
#define ADDR_LibraryBrowser_GetArtistAlbumCount 0x08133398
#define ADDR_LibraryBrowser_GetArtistValue 0x08131388
#define ADDR_LibraryBrowser_GetComposerValue 0x08131fec
#define ADDR_LibraryBrowser_GetCurrentList 0x08132f10
#define ADDR_LibraryBrowser_GetGenreAlbumCount 0x081332e4
#define ADDR_LibraryBrowser_GetGenreArtistCount 0x081333e4
#define ADDR_LibraryBrowser_GetGenreValue 0x08130ea8
#define ADDR_LibraryBrowser_GetITunesUEpisodeCount 0x0813372c
#define ADDR_LibraryBrowser_GetITunesUHasNewEpisodes 0x08133608
#define ADDR_LibraryBrowser_GetITunesUHasVideo 0x0813335c
#define ADDR_LibraryBrowser_GetITunesUValue 0x08131a7c
#define ADDR_LibraryBrowser_GetOnTheGoList 0x08132478
#define ADDR_LibraryBrowser_GetOrderFlag 0x08291b14
#define ADDR_LibraryBrowser_GetOwnerAlbumArtwork 0x08132c28
#define ADDR_LibraryBrowser_GetPlaylistCount 0x0813338c
#define ADDR_LibraryBrowser_GetPlaylistValue 0x08133918
#define ADDR_LibraryBrowser_GetPodcastEpisodeCount 0x081336cc
#define ADDR_LibraryBrowser_GetPodcastHasNewEpisodes 0x08133558
#define ADDR_LibraryBrowser_GetPodcastHasVideo 0x0813332c
#define ADDR_LibraryBrowser_GetPodcastValue 0x08131a00
#define ADDR_LibraryBrowser_GetReleaseDate 0x08133484
#define ADDR_LibraryBrowser_GetSeasonEpisodeCount 0x08133588
#define ADDR_LibraryBrowser_GetSeasonNumber 0x081313e4
#define ADDR_LibraryBrowser_GetSeriesArtworkId 0x08132960
#define ADDR_LibraryBrowser_GetSeriesEpisodeCount 0x081335b8
#define ADDR_LibraryBrowser_GetSeriesSeasonCount 0x081334cc
#define ADDR_LibraryBrowser_GetSeriesValue 0x08131404
#define ADDR_LibraryBrowser_GetVideoPlaylistCount 0x0813390c
#define ADDR_LibraryBrowser_GetVideoPlaylistValue 0x081339c8
#define ADDR_LibraryBrowser_Init 0x08133ae0
#define ADDR_LibraryBrowser_InitBorrowed 0x08133be8
#define ADDR_LibraryBrowser_ReadSongItem 0x08130f04
#define ADDR_LibraryBrowser_Reset 0x0813137c
#define ADDR_LibraryBrowser_SelectAlbumValue 0x08130fec
#define ADDR_LibraryBrowser_SelectArtistValue 0x081314e8
#define ADDR_LibraryBrowser_SelectComposerValue 0x08132090
#define ADDR_LibraryBrowser_SelectGenreValue 0x0813119c
#define ADDR_LibraryBrowser_SelectITunesUValue 0x08131dac
#define ADDR_LibraryBrowser_SelectList 0x08132240
#define ADDR_LibraryBrowser_SelectPodcastValue 0x08131b48
#define ADDR_LibraryBrowser_SelectSeason 0x081316d8
#define ADDR_LibraryBrowser_SelectSeriesValue 0x081316e0
#define ADDR_LibraryModelRef_Assign 0x08395818
#define ADDR_LibraryModelRef_Get 0x083ccd1c
#define ADDR_LibraryModelRef_Init 0x0839576c
#define ADDR_LibraryModelRef_InitCopy 0x083957d4
#define ADDR_LibraryModelRef_Release 0x083937cc
#define ADDR_Library_AddList 0x08031254
#define ADDR_Library_BuildFilteredPlaylists 0x080bf8b4
#define ADDR_Library_CollectTopLevelPlaylists 0x08133800
#define ADDR_Library_GetAudioBytes 0x080470f0
#define ADDR_Library_GetMusicVideoBytes 0x08047118
#define ADDR_Library_GetPhotoBytes 0x08047134
#define ADDR_Library_GetVideoBytes 0x08047168
#define ADDR_Library_LoadArtworkDatabase 0x0804d384
#define ADDR_Library_LoadDatabases 0x0805d6c8
#define ADDR_Library_LoadPhotoDatabase 0x0804d848
#define ADDR_Library_MountBuiltInVolume 0x080585a0
#define ADDR_Library_RemoveList 0x08054708
#define ADDR_Library_SelectPhotoAlbum 0x0805b874
#define ADDR_Library_UnloadArtworkDatabase 0x08039e64
#define ADDR_Library_UnloadPhotoDatabase 0x08039eb8
#define ADDR_LineBreak_GetPairAction 0x080d1aac
#define ADDR_ListArtworkSession_Destroy 0x082006fc
#define ADDR_ListArtworkSession_Get 0x0820068c
#define ADDR_ListArtworkSession_SetSource 0x082006f4
#define ADDR_ListView_CreateFromDescriptor 0x0817aad8
#define ADDR_ListView_DrawRow 0x0827c6f4
#define ADDR_ListView_DrawRows 0x0827e724
#define ADDR_ListView_FlashRow 0x0827c4a4
#define ADDR_ListView_HandleWheel 0x0827ce14
#define ADDR_ListView_InvalidateRow 0x0827df18
#define ADDR_ListView_ScrollByWheel 0x0827deb8
#define ADDR_ListenerList_Add 0x0824e6b8
#define ADDR_ListenerList_NotifySlot0 0x0824e788
#define ADDR_ListenerList_NotifySlot4 0x0824e810
#define ADDR_ListenerList_Remove 0x0824e708
#define ADDR_LoadProgress_BeginStage 0x081f03ec
#define ADDR_LoadProgress_FinishStage 0x081f04f0
#define ADDR_LoadProgress_Get 0x081f04b4
#define ADDR_LoadProgress_Report 0x081f047c
#define ADDR_LoadProgress_Reset 0x081f0544
#define ADDR_LoadProgress_SetFileWeight 0x080a1240
#define ADDR_LoadProgress_Step 0x081f0470
#define ADDR_LoadProgress_SumWeights 0x081f0440
#define ADDR_LocaleDateTime_Format 0x080bfc80
#define ADDR_LocaleDateTime_FormatFields 0x080a1b28
#define ADDR_LocaleDateTime_FormatRaw 0x080d7190
#define ADDR_LocaleDateTime_FormatRecent 0x080cfd40
#define ADDR_LocaleDateTime_Load 0x080c7a88
#define ADDR_LockConfirmation_HandleEvent 0x08134d08
#define ADDR_LockConfirmation_HandleMenu 0x08134af8
#define ADDR_LockConfirmation_HandleSelect 0x08134be8
#define ADDR_Lock_Acquire 0x08074788
#define ADDR_Lock_Destroy 0x08074814
#define ADDR_Lock_Init 0x08069668
#define ADDR_Lock_Release 0x08074864
#define ADDR_LowBatteryTask_Run 0x0838a1ac
#define ADDR_MMC_InitCard 0x080e34a8
#define ADDR_MMC_SendCommand 0x0806c654
#define ADDR_MMU_InvalidateTlb 0x0802cddc
#define ADDR_MMU_MapSections 0x0805c24c
#define ADDR_MMU_Setup 0x22004554
#define ADDR_MMU_Setup_thunk 0x0802d0f0
#define ADDR_MP3Parser_CheckNextFrame 0x08278ff8
#define ADDR_MP3Parser_Close 0x08279328
#define ADDR_MP3Parser_Construct 0x08279370
#define ADDR_MP3Parser_Delete 0x0827942c
#define ADDR_MP3Parser_Destroy 0x08279444
#define ADDR_MP3Parser_FindFrameInBuffer 0x08277fcc
#define ADDR_MP3Parser_FrameFits 0x08278074
#define ADDR_MP3Parser_GetFrameSize 0x082784ec
#define ADDR_MP3Parser_GetGaplessEndMs 0x082790fc
#define ADDR_MP3Parser_GetInfo 0x082784a0
#define ADDR_MP3Parser_HeaderMatches 0x08278740
#define ADDR_MP3Parser_HeadersMatch 0x08278764
#define ADDR_MP3Parser_IndexFrames 0x082780bc
#define ADDR_MP3Parser_IsSyncWord 0x08277f9c
#define ADDR_MP3Parser_NextFrameHeader 0x082790b0
#define ADDR_MP3Parser_Open 0x082792a4
#define ADDR_MP3Parser_ParseFirstHeader 0x08278784
#define ADDR_MP3Parser_ParseHeader 0x0827910c
#define ADDR_MP3Parser_ProbeFrame 0x08278894
#define ADDR_MP3Parser_ReadRaw 0x0827846c
#define ADDR_MP3Parser_ReadSamples 0x0827897c
#define ADDR_MP3Parser_ReadVBRIHeader 0x08278b50
#define ADDR_MP3Parser_ReadXingHeader 0x08278d18
#define ADDR_MP3Parser_SeekToTime 0x08278ee4
#define ADDR_MP3Parser_SetOptions 0x08277fb4
#define ADDR_MP3Parser_Sync 0x08277e38
#define ADDR_MP3Parser_VBRISeekOffset 0x082785a0
#define ADDR_MP3Parser_XingSeekOffset 0x082786a4
#define ADDR_MP4File_ReadLyrics 0x08202784
#define ADDR_MP4Parser_CreateTrackAtomSchema 0x081b77c0
#define ADDR_MP4Parser_GetInfo 0x081b9494
#define ADDR_MP4Parser_LoadChunkOffsetWindow 0x081baaa0
#define ADDR_MP4Parser_LoadPrimaryTrackEdit 0x081ba708
#define ADDR_MP4Parser_LoadSampleSizeWindow 0x081bac44
#define ADDR_MP4Parser_LoadSampleToChunkWindow 0x081bab1c
#define ADDR_MP4Parser_LoadSideTrackSamples 0x081bb138
#define ADDR_MP4Parser_LoadTrackEdit 0x081ba664
#define ADDR_MP4Parser_ParseAudioTrack 0x081b8c8c
#define ADDR_MP4Parser_ReadAudioTrackSamples 0x081bbed0
#define ADDR_MP4Parser_ReadBigEndianWords 0x081b940c
#define ADDR_MP4Parser_ReadPrimaryTrackSamples 0x081bc644
#define ADDR_MP4Parser_ReadSampleData 0x081bcfd0
#define ADDR_MP4Parser_ReadSamples 0x081bb0f8
#define ADDR_MP4Parser_SeekAudioTrack 0x081bb188
#define ADDR_MP4Parser_SeekPrimaryTrack 0x081bb678
#define ADDR_MP4Parser_SeekToTime 0x081bd1cc
#define ADDR_MP4_ParseAudioSpecificConfig 0x080bde88
#define ADDR_MP4_ParseSampleDescription 0x0814971c
#define ADDR_MPScrollBarView_Construct 0x081ae920
#define ADDR_MPScrollBarView_DrawImages 0x081ae340
#define ADDR_MPScrollBarView_FadeIn 0x081ae63c
#define ADDR_MPScrollBarView_FadeOut 0x081adda4
#define ADDR_MPScrollBarView_GetThumbRect 0x081ae0c8
#define ADDR_MPScrollBarView_LoadImages 0x081ae6cc
#define ADDR_MacJapanese_AppendUtf16 0x080bb560
#define ADDR_MagnifyTransition_Construct 0x081d560c
#define ADDR_MainMediaMenu_ConfigureLibraryBrowser 0x08223ab8
#define ADDR_MainMediaMenu_DispatchCommonAction 0x08223d20
#define ADDR_MainMediaMenu_HandleAlbumsSelected 0x08225298
#define ADDR_MainMediaMenu_HandleArtistsSelected 0x082258f4
#define ADDR_MainMediaMenu_HandleComposersSelected 0x082261d8
#define ADDR_MainMediaMenu_HandleGenresSelected 0x08225400
#define ADDR_MainMediaMenu_HandlePhotosHilited 0x082250a4
#define ADDR_MainMediaMenu_HandlePhotosSelected 0x08225574
#define ADDR_MainMediaMenu_HandlePodcastsSelected 0x08226040
#define ADDR_MainMediaMenu_HandleSongsSelected 0x08225134
#define ADDR_MainMediaMenu_InvalidateLibraryBrowserCache 0x08224a9c
#define ADDR_MainMenuSettings_HandleSelection 0x081d2200
#define ADDR_MainMenu_Activate 0x08226fb0
#define ADDR_MarqueeTextView_Draw 0x081a8dc8
#define ADDR_MarqueeTextView_RenderLine 0x081a8bac
#define ADDR_MarqueeTextView_RenderLines 0x081a8648
#define ADDR_MarqueeTextView_ScrollTick 0x081a881c
#define ADDR_MarqueeTextView_SetText 0x081a8a14
#define ADDR_MarqueeTextView_UpdateText 0x081a8d4c
#define ADDR_Md5_Final 0x08051448
#define ADDR_Md5_Init 0x080515a0
#define ADDR_Md5_Update 0x080515e8
#define ADDR_MeCCADecodeTask_Run 0x22002f9c
#define ADDR_MeCCADecoder_Close 0x220065c8
#define ADDR_MeCCADecoder_CommitEmptyBlock 0x2200604c
#define ADDR_MeCCADecoder_Configure 0x220065fc
#define ADDR_MeCCADecoder_Construct 0x220069a8
#define ADDR_MeCCADecoder_DecodeFrame 0x220061a0
#define ADDR_MeCCADecoder_DeferWake 0x220060ec
#define ADDR_MeCCADecoder_Get 0x22006100
#define ADDR_MeCCADecoder_Halt 0x22006020
#define ADDR_MeCCADecoder_HasGaplessInfo 0x22006954
#define ADDR_MeCCADecoder_Pause 0x22006948
#define ADDR_MeCCADecoder_Resume 0x22006900
#define ADDR_MeCCADecoder_ScheduleNext 0x220068a8
#define ADDR_MeCCADecoder_Unhalt 0x22006168
#define ADDR_MeCCADecoder_WaitForWork 0x220068d8
#define ADDR_MeCCAIOTask_Entry 0x0806b958
#define ADDR_MeCCAIOTask_Run 0x081ea8a4
#define ADDR_MeCCAPlayer_Pause 0x081a6a34
#define ADDR_MeCCAPlayer_PlayIndex 0x081a6938
#define ADDR_MeCCAPlayer_Resume 0x081a6a58
#define ADDR_MeCCAPlayer_Seek 0x081a69c8
#define ADDR_MeCCAPlayer_Start 0x081a68c0
#define ADDR_MeCCAPlayer_Stop 0x081a69e8
#define ADDR_MeCCATrackLoader_PlayIndex 0x0822c950
#define ADDR_MeCCA_AdvanceOutputSlot 0x080cf2e8
#define ADDR_MeCCA_CopySegmentToWindow 0x0802e5ec
#define ADDR_MeCCA_GetAACImage 0x080bb4bc
#define ADDR_MeCCA_GetALACImage 0x080b29c0
#define ADDR_MeCCA_GetCodec5Image 0x080bb4c8
#define ADDR_MeCCA_GetDefaultImage 0x080cbf28
#define ADDR_MeCCA_GetHEAACImage 0x080bb4b0
#define ADDR_MeCCA_GetMP3Image 0x080a91a4
#define ADDR_MeCCA_GetState 0x22005038
#define ADDR_MeCCA_HandleEndOfStream 0x22004f0c
#define ADDR_MeCCA_HandleEngineInterrupt 0x0802eb20
#define ADDR_MeCCA_HandlePlayedOut 0x22005254
#define ADDR_MeCCA_HandlePlayedOut_thunk 0x0802d0c0
#define ADDR_MeCCA_InitEngineBuffers 0x082a7db4
#define ADDR_MeCCA_LoadCodecImage 0x080b480c
#define ADDR_MeCCA_MapSegment 0x0809a5fc
#define ADDR_MeCCA_SetEndCallback 0x22005334
#define ADDR_MeCCA_SetEndCallback_thunk 0x0802d288
#define ADDR_MeCCA_SetEngineActive 0x0809f1c0
#define ADDR_MeCCA_SetPlayedOutCallback 0x2200545c
#define ADDR_MeCCA_SetPlayedOutCallback_thunk 0x0802d298
#define ADDR_MeCCA_StartTasks 0x22005f38
#define ADDR_MeCCA_SubmitFrame 0x0809a898
#define ADDR_MeCCA_TakeOutputSlot 0x080bdda8
#define ADDR_MeCCA_UploadBankedSegment 0x0802e710
#define ADDR_MeCCA_UploadSegment 0x0802e6bc
#define ADDR_MeCCA_WaitFrameDone 0x080a4814
#define ADDR_MediaArtworkAlbumSourceRef_Assign 0x083958b0
#define ADDR_MediaArtworkAlbumSourceRef_Get 0x083ccd2c
#define ADDR_MediaArtworkAlbumSourceRef_Init 0x08395848
#define ADDR_MediaArtworkAlbumSourceRef_Release 0x0839387c
#define ADDR_MediaArtworkAlbumSource_AddAlbum 0x08142798
#define ADDR_MediaArtworkAlbumSource_GetSlot 0x08142804
#define ADDR_MediaArtworkProvider_ApplyShowcaseBudgets 0x081ad9c4
#define ADDR_MediaArtworkProvider_CancelPaging 0x081ad15c
#define ADDR_MediaArtworkProvider_Construct 0x081adb60
#define ADDR_MediaArtworkProvider_Get 0x081adae8
#define ADDR_MediaArtworkProvider_GetShowcase 0x081ac7f8
#define ADDR_MediaArtworkProvider_GetSlotArtwork 0x081ac834
#define ADDR_MediaArtworkProvider_LoadShowcases 0x081ad33c
#define ADDR_MediaArtworkProvider_PageSlot 0x081ac594
#define ADDR_MediaArtworkProvider_SelectSlot 0x081ac884
#define ADDR_MediaArtworkProvider_SetAlbumSource 0x081ad094
#define ADDR_MediaArtworkProvider_ShrinkShowcases 0x081ad2d0
#define ADDR_MediaArtworkProvider_Stop 0x081ac798
#define ADDR_MediaArtworkProvider_StopShowcases 0x081acfe8
#define ADDR_MediaArtworkProvider_UnloadShowcases 0x081ad188
#define ADDR_MediaArtworkShowcaseWindow_Construct 0x081ac4b0
#define ADDR_MediaArtworkShowcaseWindow_Next 0x081ac45c
#define ADDR_MediaArtworkShowcase_HasAlbums 0x081ada48
#define ADDR_MediaArtworkShowcase_ResizeAlbums 0x083d9628
#define ADDR_MediaBrowser_AcceptAllListEntries 0x08051e90
#define ADDR_MediaBrowser_AccumulateAlbumGroup 0x080bf518
#define ADDR_MediaBrowser_AccumulateArtistGroup 0x080c6bf0
#define ADDR_MediaBrowser_AccumulateSeason 0x080c6f44
#define ADDR_MediaBrowser_AccumulateSeries 0x080c7054
#define ADDR_MediaBrowser_AddToOnTheGo 0x08056e3c
#define ADDR_MediaBrowser_BuildAlbums 0x08048f98
#define ADDR_MediaBrowser_BuildArtists 0x08048fe8
#define ADDR_MediaBrowser_BuildAudiobooks 0x0809f66c
#define ADDR_MediaBrowser_BuildCompilationAlbums 0x08049080
#define ADDR_MediaBrowser_BuildComposers 0x080490b8
#define ADDR_MediaBrowser_BuildGenres 0x08049288
#define ADDR_MediaBrowser_BuildGroupedValues 0x08082088
#define ADDR_MediaBrowser_BuildITunesURows 0x080930f0
#define ADDR_MediaBrowser_BuildMergedAlbums 0x080490e0
#define ADDR_MediaBrowser_BuildPodcastRows 0x08092d64
#define ADDR_MediaBrowser_BuildSongs 0x0807b858
#define ADDR_MediaBrowser_ClearAlbums 0x0804e794
#define ADDR_MediaBrowser_ClearArtists 0x0804e850
#define ADDR_MediaBrowser_ClearComposers 0x0804e970
#define ADDR_MediaBrowser_ClearGenres 0x0804e9c0
#define ADDR_MediaBrowser_ClearITunesU 0x080b3394
#define ADDR_MediaBrowser_ClearPodcasts 0x080b3300
#define ADDR_MediaBrowser_ClearSeasons 0x0804eacc
#define ADDR_MediaBrowser_ClearSeries 0x0804eb54
#define ADDR_MediaBrowser_ClearSongs 0x0804ebe8
#define ADDR_MediaBrowser_CopyMatchingEntries 0x0803bf78
#define ADDR_MediaBrowser_CopyMatchingEntry 0x0803b2a8
#define ADDR_MediaBrowser_CountAudiobooks 0x08049024
#define ADDR_MediaBrowser_CountITunesURows 0x0804940c
#define ADDR_MediaBrowser_CountPodcastRows 0x08049328
#define ADDR_MediaBrowser_CountSeasons 0x08049374
#define ADDR_MediaBrowser_CountSeries 0x080493ac
#define ADDR_MediaBrowser_CountSongs 0x080493e8
#define ADDR_MediaBrowser_CreateChild 0x0804d80c
#define ADDR_MediaBrowser_CreateRoot 0x0804d6e4
#define ADDR_MediaBrowser_EvaluateEntryFilters 0x080d7a98
#define ADDR_MediaBrowser_FindArtworkByDbid 0x08046474
#define ADDR_MediaBrowser_FindArtworkForTrackDbid 0x08046448
#define ADDR_MediaBrowser_FindSongRowByDbid 0x0804a050
#define ADDR_MediaBrowser_GetCurrentList 0x08046e00
#define ADDR_MediaBrowser_GetEntryMatchState 0x080495b0
#define ADDR_MediaBrowser_GetOrderFlag 0x0804edb0
#define ADDR_MediaBrowser_GetOrderMode 0x0804af48
#define ADDR_MediaBrowser_GetOwner 0x08046ee0
#define ADDR_MediaBrowser_GetRecordArtworkId 0x080464b0
#define ADDR_MediaBrowser_HandleListEvent 0x080d1924
#define ADDR_MediaBrowser_HasListMatchCache 0x08049858
#define ADDR_MediaBrowser_Initialize 0x080d0050
#define ADDR_MediaBrowser_InvalidateEntryMatches 0x0804ec24
#define ADDR_MediaBrowser_IsEntryAccepted 0x080567e0
#define ADDR_MediaBrowser_IsEntryRejected 0x080566b8
#define ADDR_MediaBrowser_IsSongNowPlaying 0x08048674
#define ADDR_MediaBrowser_ReadAlbumJumpLabel 0x08047aa0
#define ADDR_MediaBrowser_ReadAlbumName 0x08047a34
#define ADDR_MediaBrowser_ReadArtistJumpLabel 0x08047bc8
#define ADDR_MediaBrowser_ReadArtistName 0x08047b54
#define ADDR_MediaBrowser_ReadComposerName 0x08047dac
#define ADDR_MediaBrowser_ReadGenreName 0x08047f64
#define ADDR_MediaBrowser_ReadITunesUEpisodeCount 0x080487e4
#define ADDR_MediaBrowser_ReadITunesUHasNewEpisodes 0x08048828
#define ADDR_MediaBrowser_ReadITunesUHasVideo 0x0804886c
#define ADDR_MediaBrowser_ReadITunesUName 0x080488b0
#define ADDR_MediaBrowser_ReadPodcastEpisodeCount 0x08048100
#define ADDR_MediaBrowser_ReadPodcastHasNewEpisodes 0x08048144
#define ADDR_MediaBrowser_ReadPodcastHasVideo 0x08048188
#define ADDR_MediaBrowser_ReadPodcastName 0x080481cc
#define ADDR_MediaBrowser_ReadReleaseDate 0x08048738
#define ADDR_MediaBrowser_ReadSeasonEpisodeCount 0x08048330
#define ADDR_MediaBrowser_ReadSeasonNumber 0x08048370
#define ADDR_MediaBrowser_ReadSeriesArtworkId 0x080483b4
#define ADDR_MediaBrowser_ReadSeriesEpisodeCount 0x080483f8
#define ADDR_MediaBrowser_ReadSeriesName 0x0804843c
#define ADDR_MediaBrowser_ReadSeriesSeasonCount 0x080484ac
#define ADDR_MediaBrowser_ReadSongJumpLabel 0x0804860c
#define ADDR_MediaBrowser_ReadSongPlayed 0x080484f8
#define ADDR_MediaBrowser_ReadSongReleaseDate 0x08047e6c
#define ADDR_MediaBrowser_ReadSongTitle 0x080485ac
#define ADDR_MediaBrowser_SelectAlbumIndex 0x0805b528
#define ADDR_MediaBrowser_SelectArtistIndex 0x0805b5ac
#define ADDR_MediaBrowser_SelectCompilations 0x0805b634
#define ADDR_MediaBrowser_SelectComposerIndex 0x0805b668
#define ADDR_MediaBrowser_SelectGenreIndex 0x0805b6e8
#define ADDR_MediaBrowser_SelectITunesU 0x0805bc50
#define ADDR_MediaBrowser_SelectITunesUIndex 0x0805bbd0
#define ADDR_MediaBrowser_SelectListIndex 0x0805b8a0
#define ADDR_MediaBrowser_SelectPodcastIndex 0x0805b938
#define ADDR_MediaBrowser_SelectPodcasts 0x0805b9b8
#define ADDR_MediaBrowser_SelectSeasonIndex 0x0805ba7c
#define ADDR_MediaBrowser_SelectSeriesIndex 0x0805bad4
#define ADDR_MediaBrowser_SetEntryMatchState 0x0805c3a8
#define ADDR_MediaBrowser_SetITunesUActive 0x0805cf2c
#define ADDR_MediaBrowser_SetKindMasks 0x080c10a0
#define ADDR_MediaBrowser_SetOrderFlag 0x0805ce00
#define ADDR_MediaBrowser_SetOrderSelector 0x0805ce08
#define ADDR_MediaBrowser_SetPodcastsActive 0x0805c5dc
#define ADDR_MediaChunkRequest16_Construct 0x08156dcc
#define ADDR_MediaChunkRequest_Construct 0x0814297c
#define ADDR_MediaDRM_CopyTrackCryptoSlot 0x080ed1ac
#define ADDR_MediaDRM_DecryptSlotBuffer 0x080ed0e8
#define ADDR_MediaDRM_HasSlotMode 0x080ed014
#define ADDR_MediaDatabase_RewriteArtistPrefix 0x08039a70
#define ADDR_MediaEngine_AllocChannelDescriptor 0x080d07a8
#define ADDR_MediaEngine_AppendDescriptor 0x080d9c80
#define ADDR_MediaEngine_BuildDescriptor 0x080d463c
#define ADDR_MediaEngine_ChannelBase 0x080d6e9c
#define ADDR_MediaEngine_ClearFrameDone 0x080bac4c
#define ADDR_MediaEngine_DrainFifo 0x080d9ce4
#define ADDR_MediaEngine_EnableFrameInterrupt 0x0802eb0c
#define ADDR_MediaEngine_GetChannelState 0x080d2474
#define ADDR_MediaEngine_GetHold 0x080d0788
#define ADDR_MediaEngine_GetWindow 0x080ab6d0
#define ADDR_MediaEngine_Init 0x0809d094
#define ADDR_MediaEngine_ReadId 0x0808ecd0
#define ADDR_MediaEngine_ReadRegisterFile 0x080ab490
#define ADDR_MediaEngine_ReadStatus 0x080c1818
#define ADDR_MediaEngine_Reset 0x080a30bc
#define ADDR_MediaEngine_SetChannelState 0x080d476c
#define ADDR_MediaEngine_SetHold 0x080c8b6c
#define ADDR_MediaEngine_SetPowerControl 0x080ab564
#define ADDR_MediaEngine_StartChannel 0x0808ecec
#define ADDR_MediaEngine_TranslateAddress 0x080cd0f0
#define ADDR_MediaEngine_Write40C 0x080cc75c
#define ADDR_MediaEngine_Write984 0x080d76f0
#define ADDR_MediaEngine_Write988 0x080cc780
#define ADDR_MediaEngine_Write98C 0x080ab650
#define ADDR_MediaEngine_WriteMapEntry 0x080d0840
#define ADDR_MediaEngine_WriteMemoryMap 0x080963dc
#define ADDR_MediaEngine_WriteRegisterFile 0x080c16e8
#define ADDR_MediaEngine_WriteStatusClear 0x080c1860
#define ADDR_MediaEntry_DetachFromRecord 0x080cfa44
#define ADDR_MediaEntry_FindGroupById 0x080cd9bc
#define ADDR_MediaEntry_GetRecord 0x0804959c
#define ADDR_MediaEntry_IsAncestorOf 0x08056714
#define ADDR_MediaEntry_IsExcludedByListFlag 0x08056748
#define ADDR_MediaEntry_IsExcludedByRecordFlag 0x0805668c
#define ADDR_MediaEntry_Remove 0x0803db30
#define ADDR_MediaEntry_RemoveChildren 0x080cd844
#define ADDR_MediaEntry_SetName 0x0805c328
#define ADDR_MediaEntry_Unlink 0x0809cd34
#define ADDR_MediaEntry_WalkSubtree 0x080607d0
#define ADDR_MediaFile_Close 0x081eb2e8
#define ADDR_MediaFile_Construct 0x081eb37c
#define ADDR_MediaFile_Delete 0x081eb3b0
#define ADDR_MediaFile_Destroy 0x081eb3c8
#define ADDR_MediaFile_Flush 0x081eb318
#define ADDR_MediaFile_GetPosition 0x081eb130
#define ADDR_MediaFile_GetSize 0x081eb094
#define ADDR_MediaFile_Open 0x081eb150
#define ADDR_MediaFile_Read 0x081eb1e4
#define ADDR_MediaFile_Seek 0x081eb2ac
#define ADDR_MediaItem_Assign 0x08266da4
#define ADDR_MediaItem_Destroy 0x08266da0
#define ADDR_MediaItem_GetAlbum 0x0829a2d4
#define ADDR_MediaItem_GetArtist 0x0829a824
#define ADDR_MediaItem_GetArtworkId 0x0829aeac
#define ADDR_MediaItem_GetBitrateKbps 0x0829aa34
#define ADDR_MediaItem_GetBookmarkMs 0x08299618
#define ADDR_MediaItem_GetCategory 0x0829ab14
#define ADDR_MediaItem_GetChapterCount 0x08299644
#define ADDR_MediaItem_GetChapterIndexAt 0x08299c88
#define ADDR_MediaItem_GetChapterStartMs 0x08299b50
#define ADDR_MediaItem_GetChapterTitleAt 0x08299820
#define ADDR_MediaItem_GetComment 0x0829ab98
#define ADDR_MediaItem_GetComposer 0x0829ac1c
#define ADDR_MediaItem_GetDateAdded 0x0829aa60
#define ADDR_MediaItem_GetDateModified 0x0829adf8
#define ADDR_MediaItem_GetDbid 0x0829a09c
#define ADDR_MediaItem_GetDescription 0x082993cc
#define ADDR_MediaItem_GetDiscNumber 0x082990f0
#define ADDR_MediaItem_GetDurationMs 0x08299690
#define ADDR_MediaItem_GetEQSettingsId 0x0829911c
#define ADDR_MediaItem_GetFileSizeBytes 0x0829a27c
#define ADDR_MediaItem_GetFileType 0x0829a0d0
#define ADDR_MediaItem_GetGaplessData 0x082999f4
#define ADDR_MediaItem_GetGeniusId 0x0829acd8
#define ADDR_MediaItem_GetGenre 0x0829a358
#define ADDR_MediaItem_GetGrouping 0x0829ad0c
#define ADDR_MediaItem_GetLastPlayed 0x082991a4
#define ADDR_MediaItem_GetLastSkipped 0x08299504
#define ADDR_MediaItem_GetPath 0x0829a1d8
#define ADDR_MediaItem_GetPlayCount 0x0829afe8
#define ADDR_MediaItem_GetPostgap 0x08299fec
#define ADDR_MediaItem_GetPregap 0x08299fc0
#define ADDR_MediaItem_GetRating 0x0829aa08
#define ADDR_MediaItem_GetReleaseDate 0x0829957c
#define ADDR_MediaItem_GetSampleCount 0x08299b1c
#define ADDR_MediaItem_GetShowName 0x082992c4
#define ADDR_MediaItem_GetSkipCount 0x0829b014
#define ADDR_MediaItem_GetStartMs 0x082997f4
#define ADDR_MediaItem_GetStopMs 0x08299794
#define ADDR_MediaItem_GetTitle 0x0829a154
#define ADDR_MediaItem_GetTrackNumber 0x082995ec
#define ADDR_MediaItem_GetYear 0x0829a2a8
#define ADDR_MediaItem_HasArtwork 0x0829914c
#define ADDR_MediaItem_HasChapterArtwork 0x08299d2c
#define ADDR_MediaItem_HasKind200000 0x0829afb4
#define ADDR_MediaItem_HasKind8 0x0829a9d4
#define ADDR_MediaItem_HasKind8062 0x0829aad8
#define ADDR_MediaItem_HasLyrics 0x0829af50
#define ADDR_MediaItem_HasRecordFlag8F01 0x0829af84
#define ADDR_MediaItem_InitFromRecord 0x08266d20
#define ADDR_MediaItem_IsCompilation 0x08299cf8
#define ADDR_MediaItem_IsPlayed 0x082997c0
#define ADDR_MediaItem_IsValid 0x0829a7dc
#define ADDR_MediaItem_RecordPlay 0x08266880
#define ADDR_MediaItem_RecordPlayIfNearEnd 0x08266978
#define ADDR_MediaItem_RecordSkip 0x082668fc
#define ADDR_MediaItem_RecordSkipIfEarly 0x08266a3c
#define ADDR_MediaItem_RemembersPosition 0x082994d0
#define ADDR_MediaItem_SetBookmarkMs 0x082666c4
#define ADDR_MediaItem_SetRating 0x08266c44
#define ADDR_MediaJumpIndex_Allocate 0x0805366c
#define ADDR_MediaKind_FromGameMediaKind 0x080b57d4
#define ADDR_MediaListController_AddBrowserToOnTheGo 0x0820f924
#define ADDR_MediaListController_AddSelectionToOnTheGo 0x0820f8d4
#define ADDR_MediaListController_DispatchAction 0x0820f5a4
#define ADDR_MediaListController_GetVisibleRow 0x082573c0
#define ADDR_MediaListController_HandleEvent 0x0821067c
#define ADDR_MediaListController_HandleHilite 0x0820f738
#define ADDR_MediaListController_HandlePlayPause 0x0820fc04
#define ADDR_MediaListController_HandleSelect 0x0820f788
#define ADDR_MediaListController_HandleShowContextualMenu 0x082102b0
#define ADDR_MediaListController_InitList 0x082573dc
#define ADDR_MediaListController_InvalidateOnTheGoCounts 0x0820fea8
#define ADDR_MediaListController_LayoutShown 0x08257210
#define ADDR_MediaListController_MapVisibleRow 0x082573a8
#define ADDR_MediaListController_PlayRow 0x0820f358
#define ADDR_MediaListController_RemoveFlashedRow 0x0820fa34
#define ADDR_MediaListController_SelectRow 0x08210438
#define ADDR_MediaListController_ShowContextMenuDefault 0x08210674
#define ADDR_MediaListSelection_BuildPlaylistOrder 0x0816cf34
#define ADDR_MediaListSelection_Delete 0x0816d4f0
#define ADDR_MediaListSelection_Destroy 0x0816d508
#define ADDR_MediaListSelection_GetCurrentRow 0x0816d274
#define ADDR_MediaListSelection_GetIndexedProperty 0x0816a04c
#define ADDR_MediaListSelection_GetInstance 0x08169178
#define ADDR_MediaListSelection_GetPlaylist 0x081691a8
#define ADDR_MediaListSelection_GetProperty 0x08169278
#define ADDR_MediaListSelection_GetTitle 0x08169c28
#define ADDR_MediaListSelection_MapVisibleRow 0x0816d23c
#define ADDR_MediaListSelection_NotifyPlaylists 0x08210300
#define ADDR_MediaListSelection_SelectArtworkSource 0x08169c98
#define ADDR_MediaListSelection_SetCurrentRow 0x0816d27c
#define ADDR_MediaListSelection_SetList 0x08169db4
#define ADDR_MediaListSelection_SetRowArtworkEnabled 0x0816a03c
#define ADDR_MediaListSelection_SetTitle 0x08169c7c
#define ADDR_MediaListSelection_SetTitleResource 0x08169c30
#define ADDR_MediaListSelection_StartArtwork 0x08169e40
#define ADDR_MediaListSelection_StopArtwork 0x08169fdc
#define ADDR_MediaListView_AddItem 0x0827a88c
#define ADDR_MediaListView_GetChild 0x0829ccd4
#define ADDR_MediaListView_GetChildCount 0x0829cb08
#define ADDR_MediaListView_GetCount 0x0829c858
#define ADDR_MediaListView_GetMusicCount 0x0829ca50
#define ADDR_MediaListView_GetName 0x0829cf64
#define ADDR_MediaListView_GetVideoCount 0x0829ca1c
#define ADDR_MediaListView_Init 0x0827aae0
#define ADDR_MediaListView_InitFromValue 0x0827ab10
#define ADDR_MediaListView_InvalidateKindCounts 0x0827aa2c
#define ADDR_MediaListView_IsEntryPlayable 0x0829ce58
#define ADDR_MediaListView_IsGenius 0x0829d100
#define ADDR_MediaListView_IsOnTheGo 0x0829cff4
#define ADDR_MediaListView_IsSmart 0x0829d0d0
#define ADDR_MediaListView_IsValid 0x0829d030
#define ADDR_MediaListView_Refresh 0x0827a9f0
#define ADDR_MediaListView_RemoveEntryAtIndex 0x0827a8c8
#define ADDR_MediaList_AddGroupEntry 0x0803c878
#define ADDR_MediaList_AddRecordEntry 0x0803115c
#define ADDR_MediaList_AddRecordFromPath 0x08031030
#define ADDR_MediaList_AllocateEntry 0x080833ec
#define ADDR_MediaList_AppendSelection 0x0827a96c
#define ADDR_MediaList_BuildEntryOrderIndex 0x080d1670
#define ADDR_MediaList_BuildOrderIndex 0x080d438c
#define ADDR_MediaList_BuildShuffleOrder 0x0805cf40
#define ADDR_MediaList_ClearGroupIds 0x08061338
#define ADDR_MediaList_CompareEntriesBySortFields 0x080d88c0
#define ADDR_MediaList_CompareEntryField 0x080d1760
#define ADDR_MediaList_CopyEntryAtPosition 0x0803bbf0
#define ADDR_MediaList_CopyEntryTree 0x080c6a68
#define ADDR_MediaList_CopyOrderIndex 0x0803c92c
#define ADDR_MediaList_Create 0x080534bc
#define ADDR_MediaList_Destroy 0x0803e300
#define ADDR_MediaList_DestroyEntryCallback 0x080dbb94
#define ADDR_MediaList_FindRecordEntryInSubtree 0x080cfc48
#define ADDR_MediaList_FreePositionMap 0x080d7f20
#define ADDR_MediaList_GetEntryByEntryOrderIndex 0x0804791c
#define ADDR_MediaList_GetEntryByOrderIndex 0x08047870
#define ADDR_MediaList_GetEntryOrderIndex 0x080497ac
#define ADDR_MediaList_GetMusicTrackCount 0x0803c148
#define ADDR_MediaList_GetOrderSortFields 0x080da038
#define ADDR_MediaList_GetVideoTrackCount 0x0803c188
#define ADDR_MediaList_HandleTrackDataEvent 0x080bbbe4
#define ADDR_MediaList_InitializeStorage 0x080c0398
#define ADDR_MediaList_InvalidateAllOrderCaches 0x080d7160
#define ADDR_MediaList_InvalidateOrderCache 0x080d1928
#define ADDR_MediaList_InvalidateOrderCacheIfMode 0x08059a6c
#define ADDR_MediaList_IsValid 0x08056520
#define ADDR_MediaList_LinkEntryAfterCursor 0x08088fc0
#define ADDR_MediaList_NotifyChanged 0x080564b8
#define ADDR_MediaList_PostAdded 0x08045f60
#define ADDR_MediaList_ReadName 0x08049624
#define ADDR_MediaList_RebuildMediaKinds 0x0806292c
#define ADDR_MediaList_RenumberShuffleRanks 0x080595a8
#define ADDR_MediaList_ResolveOrderMode 0x080a9ab0
#define ADDR_MediaList_SetRepeatMode 0x0805c464
#define ADDR_MediaList_SetShuffle 0x0805c4c8
#define ADDR_MediaList_SetSmartSettings 0x0805c9d0
#define ADDR_MediaList_SortOrderIndex 0x08094148
#define ADDR_MediaObject_AllocateId 0x0804b000
#define ADDR_MediaOrder_Allocate 0x080cde78
#define ADDR_MediaOrder_AppendEntryCallback 0x080d92fc
#define ADDR_MediaOrder_Copy 0x080cf86c
#define ADDR_MediaOrder_Free 0x0803e4b0
#define ADDR_MediaParserFactory_Create 0x08200064
#define ADDR_MediaParser_LoadAudibleSampleEntry 0x0809d5c8
#define ADDR_MediaParser_LoadFairPlaySampleEntry 0x0809d770
#define ADDR_MediaParser_TypeFromPath 0x08087148
#define ADDR_MediaPlaybackSource_Construct 0x082281e0
#define ADDR_MediaPlaybackSource_GetItem 0x08227f30
#define ADDR_MediaPlaybackSource_GetNextIndex 0x08228088
#define ADDR_MediaPlaybackSource_GetPath 0x08227ef0
#define ADDR_MediaPlaybackSource_GetStartMs 0x08227fd8
#define ADDR_MediaPlaybackSource_GetStopMs 0x08227f70
#define ADDR_MediaPlaybackSource_SetPendingStart 0x08228130
#define ADDR_MediaPlaybackSource_SetPendingStop 0x082280d0
#define ADDR_MediaPlayer_AdvanceTrack 0x081729e4
#define ADDR_MediaPlayer_AppendPlaybackSelection 0x0816f750
#define ADDR_MediaPlayer_ApplyAudiobookSpeed 0x0816fae0
#define ADDR_MediaPlayer_ApplyEQSettingsId 0x081723e0
#define ADDR_MediaPlayer_ClearPreparedTrack 0x0817190c
#define ADDR_MediaPlayer_CopyCurrentItem 0x0817187c
#define ADDR_MediaPlayer_CreatePlaybackList 0x081719d4
#define ADDR_MediaPlayer_FindNextPlayableEntry 0x08170904
#define ADDR_MediaPlayer_FindPreviousPlayableEntry 0x08170fb0
#define ADDR_MediaPlayer_FinishCurrentTrack 0x081731d8
#define ADDR_MediaPlayer_FollowPlayedOutTrack 0x08171458
#define ADDR_MediaPlayer_GetAudiobookSpeedPreference 0x08171688
#define ADDR_MediaPlayer_GetCurrentArtwork 0x0816fe20
#define ADDR_MediaPlayer_GetCurrentItem 0x0816f790
#define ADDR_MediaPlayer_GetEQMenuIndex 0x0816e9b4
#define ADDR_MediaPlayer_GetEQSettingsId 0x081722f4
#define ADDR_MediaPlayer_GetInstance 0x08172824
#define ADDR_MediaPlayer_GetItemAtIndex 0x0816ec38
#define ADDR_MediaPlayer_GetItemInterface 0x0824ff20
#define ADDR_MediaPlayer_GetNextPlayableIndex 0x08172580
#define ADDR_MediaPlayer_GetPlaybackOrder 0x0816e9d4
#define ADDR_MediaPlayer_GetPosition 0x0816f704
#define ADDR_MediaPlayer_GetReadAheadBytes 0x0822c92c
#define ADDR_MediaPlayer_GetRemainingPosition 0x0816fd58
#define ADDR_MediaPlayer_GetRepeatMode 0x08172858
#define ADDR_MediaPlayer_GetRepeatPreference 0x081703a0
#define ADDR_MediaPlayer_GetShufflePreference 0x081708c8
#define ADDR_MediaPlayer_HandlePlaybackEvent 0x08172894
#define ADDR_MediaPlayer_HandlePlayedOut 0x080d4550
#define ADDR_MediaPlayer_HandlePositionTimer 0x081717a0
#define ADDR_MediaPlayer_HandleStreamEnd 0x080d0148
#define ADDR_MediaPlayer_InitializePlaybackList 0x08170b6c
#define ADDR_MediaPlayer_IsPaused 0x08172460
#define ADDR_MediaPlayer_IsPlaying 0x08172554
#define ADDR_MediaPlayer_IsPlayingOnTheGo 0x0816ea08
#define ADDR_MediaPlayer_IsRepeatAll 0x08172ec8
#define ADDR_MediaPlayer_IsRepeatOne 0x08172efc
#define ADDR_MediaPlayer_IsShuffleEnabled 0x081730d0
#define ADDR_MediaPlayer_IsStopped 0x08172568
#define ADDR_MediaPlayer_Pause 0x08172310
#define ADDR_MediaPlayer_PlayBrowserSelection 0x08170c1c
#define ADDR_MediaPlayer_PlayIndex 0x08171e7c
#define ADDR_MediaPlayer_PostEvent 0x08172420
#define ADDR_MediaPlayer_PostPlaybackEvent 0x0809bd20
#define ADDR_MediaPlayer_PostVolumeExposureLimitEvent 0x080cfe74
#define ADDR_MediaPlayer_PrepareNextTrack 0x08170404
#define ADDR_MediaPlayer_RebuildArtwork 0x08170238
#define ADDR_MediaPlayer_RebuildPlaybackListFromBrowser 0x0816f2b4
#define ADDR_MediaPlayer_ReleaseLists 0x08171640
#define ADDR_MediaPlayer_RemoveEntryAtIndex 0x081700bc
#define ADDR_MediaPlayer_ResetHighVolumeWarning 0x08171d68
#define ADDR_MediaPlayer_ResetPlaybackList 0x0816fbf0
#define ADDR_MediaPlayer_RestoreLists 0x08171648
#define ADDR_MediaPlayer_Resume 0x08172474
#define ADDR_MediaPlayer_Seek 0x08172148
#define ADDR_MediaPlayer_SetArtworkFormats 0x08171a88
#define ADDR_MediaPlayer_SetAudiobookSpeedPreference 0x08171784
#define ADDR_MediaPlayer_SetCurrentIndex 0x0816f058
#define ADDR_MediaPlayer_SetEventRecipient 0x081705dc
#define ADDR_MediaPlayer_SetPlaybackOrder 0x0816ea74
#define ADDR_MediaPlayer_SetPlayedOutCallback 0x081a6834
#define ADDR_MediaPlayer_SetRepeatMode 0x08173008
#define ADDR_MediaPlayer_SetRepeatPreference 0x08170684
#define ADDR_MediaPlayer_SetShufflePreference 0x08171240
#define ADDR_MediaPlayer_SetSpeed 0x0817260c
#define ADDR_MediaPlayer_SetStreamEndCallback 0x081a678c
#define ADDR_MediaPlayer_SkipBackward 0x081720a4
#define ADDR_MediaPlayer_SkipForward 0x08171dd8
#define ADDR_MediaPlayer_SkipToNextChapter 0x0816eccc
#define ADDR_MediaPlayer_SkipToPreviousChapter 0x0816eeec
#define ADDR_MediaPlayer_Stop 0x081721a0
#define ADDR_MediaPlayer_TogglePlayback 0x08170304
#define ADDR_MediaPlayer_UpdateChapter 0x081712dc
#define ADDR_MediaRecordPath_Set 0x0804fe08
#define ADDR_MediaStreamRef_Construct 0x081be228
#define ADDR_MediaStreamRef_Destroy 0x081be270
#define ADDR_MediaStreamRef_GetStream 0x08294734
#define ADDR_MediaStreamTable_Close 0x081cf690
#define ADDR_MediaStreamTable_OpenStream 0x081cf934
#define ADDR_MediaStreamTable_Register 0x081cf8b4
#define ADDR_MediaStreamTable_Release 0x081cf848
#define ADDR_MediaStream_AllocateTrackBlocks 0x081db07c
#define ADDR_MediaStream_CheckReadWindow 0x081d9c48
#define ADDR_MediaStream_Close 0x081da168
#define ADDR_MediaStream_CopyChunkDescriptor 0x081d9248
#define ADDR_MediaStream_CountFileBlocks 0x081d9120
#define ADDR_MediaStream_Create 0x080d09e8
#define ADDR_MediaStream_Destroy 0x081dbdcc
#define ADDR_MediaStream_FetchChunk 0x081d93bc
#define ADDR_MediaStream_Fill 0x081db758
#define ADDR_MediaStream_FillTrackBlocks 0x081d9918
#define ADDR_MediaStream_FreeTrackBlocksFrom 0x081da5e0
#define ADDR_MediaStream_GetInfo 0x081db304
#define ADDR_MediaStream_GetPath 0x081d9110
#define ADDR_MediaStream_GetReadBlock 0x081da49c
#define ADDR_MediaStream_Open 0x081d9048
#define ADDR_MediaStream_QueryParser 0x081db2e0
#define ADDR_MediaStream_ReadBlockTimes 0x081d91d8
#define ADDR_MediaStream_ReleaseChunk 0x081da914
#define ADDR_MediaStream_ReserveBlocks 0x081da73c
#define ADDR_MediaStream_Seek 0x081db470
#define ADDR_MediaStream_TrimTrackBlocks 0x081da69c
#define ADDR_MediaStream_UpdateTrackWindow 0x081da2fc
#define ADDR_MediaTrack_AdvanceLoadState 0x081737f0
#define ADDR_MediaTrack_ApplyAudiobookSpeed 0x08173814
#define ADDR_MediaTrack_ApplyEQ 0x08173b48
#define ADDR_MediaTrack_ApplyPlaybackSettings 0x081737b8
#define ADDR_MediaTrack_ApplySpeed 0x081735fc
#define ADDR_MediaTrack_ApplyVolumeAdjustment 0x08173994
#define ADDR_MediaTrack_IsReady 0x0829394c
#define ADDR_MediaTrack_RecordCompletedPlay 0x08173924
#define ADDR_MediaTrack_RecordStop 0x08173ae4
#define ADDR_MediaTrack_Start 0x081739e0
#define ADDR_MediaTrack_StartIfNew 0x08173640
#define ADDR_MediaTrack_StartPaused 0x08173680
#define ADDR_MemoryController_SetPowerMode 0x2200244c
#define ADDR_MemoryController_SetRefreshClock 0x22002420
#define ADDR_MemoryStream_Destroy 0x08139790
#define ADDR_MemoryStream_Init 0x08139744
#define ADDR_MemoryWindowOwner_Get 0x081b1a44
#define ADDR_MemoryWindowOwner_GiveBack 0x081b1b28
#define ADDR_MemoryWindowOwner_IsTaken 0x081b1a24
#define ADDR_MemoryWindowOwner_Take 0x081b1a9c
#define ADDR_MemoryWindow_Map 0x0808f960
#define ADDR_MemoryWindow_Reserve 0x0809707c
#define ADDR_MemoryWindow_Restore 0x0807dc10
#define ADDR_Memory_InitPlatformHeapBounds 0x0806bf34
#define ADDR_Memory_Zero 0x08052104
#define ADDR_Memory_ZeroAligned 0x2200027c
#define ADDR_Memory_ZeroAligned_thunk 0x0802cee0
#define ADDR_MenuItemPreference_Bit 0x080c73c4
#define ADDR_MenuItemPreference_Group 0x080d7228
#define ADDR_MenuItem_SetVisible 0x08194ff0
#define ADDR_MenuItem_SetVisible_thunk 0x0827e3a8
#define ADDR_MenuItems_RegisterAll 0x081951cc
#define ADDR_MenuItems_RegisterResourceType 0x08194df0
#define ADDR_MenuListView_HandleInput 0x081613fc
#define ADDR_MenuList_GetRowProperty 0x08194ecc
#define ADDR_MenuList_HandleNotification 0x08195120
#define ADDR_MenuList_QueryProperty 0x08194c2c
#define ADDR_MenuList_RebuildVisibleItems 0x081946fc
#define ADDR_MenuList_RestoreState 0x0827d77c
#define ADDR_MenuList_SaveState 0x0827d4cc
#define ADDR_MenuList_SelectRow 0x0827d1b4
#define ADDR_MenuList_SetItemTable 0x08194d1c
#define ADDR_MenuRowBitmapView_Draw 0x081911f8
#define ADDR_MenuRowModel_Construct 0x0820f05c
#define ADDR_MessageQueue_Create 0x0806f244
#define ADDR_MessageQueue_FindPending 0x0809bde8
#define ADDR_MessageQueue_ReceiveWait 0x0806f4ac
#define ADDR_MessageQueue_ReleaseNode 0x080e2b38
#define ADDR_MessageQueue_Send 0x08093d34
#define ADDR_MessageQueue_TryReceive 0x080747b8
#define ADDR_MessageThread_Run 0x0824e1b8
#define ADDR_MicrophoneManager_AttachDock 0x0824eeec
#define ADDR_MicrophoneManager_AttachHeadset 0x0824ee14
#define ADDR_MicrophoneManager_DetachDock 0x0824eb7c
#define ADDR_MicrophoneManager_DetachHeadset 0x0824eb30
#define ADDR_MicrophoneManager_Get 0x0824fec0
#define ADDR_MicrophoneManager_GetActiveInput 0x0824efcc
#define ADDR_MicrophoneManager_GetRecordingPath 0x0824edac
#define ADDR_MicrophoneManager_HasMicrophone 0x0824f18c
#define ADDR_MicrophoneManager_PrepareRecording 0x0824ebd0
#define ADDR_MicrophoneManager_SetActiveInput 0x0824f064
#define ADDR_MicrophoneManager_StartRecording 0x0824ea30
#define ADDR_MicrophoneManager_StopRecording 0x0824f3dc
#define ADDR_MicrophoneManager_TogglePause 0x0824f01c
#define ADDR_MikeyTask_Run 0x08389f50
#define ADDR_Mikey_IdentifyHeadset 0x08079718
#define ADDR_Mikey_Init 0x080e9d9c
#define ADDR_Mikey_PostButtonChange 0x0809dfe4
#define ADDR_Mikey_ReadRegister 0x08364da0
#define ADDR_Mikey_RequestSetup 0x082d0068
#define ADDR_Mikey_SetActivity 0x082d00b0
#define ADDR_Mikey_SetInterruptMask 0x08364c58
#define ADDR_Mikey_SetMode 0x08364ccc
#define ADDR_Mikey_UpdateButtons 0x08079d48
#define ADDR_Mikey_WriteRegister 0x08364dfc
#define ADDR_MockupMode_CreateScreen 0x08150e20
#define ADDR_MockupMode_Get 0x08150790
#define ADDR_MockupMode_Load 0x0814fe60
#define ADDR_MockupMode_LoadImage 0x08150180
#define ADDR_Model_Notify 0x08268cf8
#define ADDR_Movies_DispatchAction 0x0821d860
#define ADDR_Mpeg4Decoder_Close 0x081a631c
#define ADDR_Mpeg4Decoder_Construct 0x081a63c0
#define ADDR_Mpeg4Decoder_DecodeFrame 0x081a6058
#define ADDR_Mpeg4Decoder_EnableInterrupt 0x08051940
#define ADDR_Mpeg4Decoder_Get 0x081a5d38
#define ADDR_Mpeg4Decoder_GetPictureInfo 0x081a5cbc
#define ADDR_Mpeg4Decoder_OnInterrupt 0x08051958
#define ADDR_Mpeg4Decoder_Open 0x081a5da0
#define ADDR_Mpeg4Decoder_PrepareFrame 0x0806b7cc
#define ADDR_Mpeg4Decoder_SetPicture 0x08093c00
#define ADDR_Mpeg4Decoder_SetSize 0x0809fdf0
#define ADDR_MruCache_Create 0x0804d2a4
#define ADDR_MruCache_Drop 0x0804ea6c
#define ADDR_MruCache_Find 0x08048998
#define ADDR_MruCache_FindOrReplace 0x08062abc
#define ADDR_MruCache_MoveToFront 0x0804dcb0
#define ADDR_MruCache_Set 0x0804e260
#define ADDR_MultiAppDataLoader_LoadAll 0x081d4ae8
#define ADDR_MultiAppDataLoader_Run 0x081d4b4c
#define ADDR_MusicLoadingTask_Create 0x081aec48
#define ADDR_MusicLoadingTask_Run 0x081aec04
#define ADDR_MusicMenuSettings_HandleSelection 0x081dd6c8
#define ADDR_MusicMenu_Activate 0x08228290
#define ADDR_MusicNowPlaying_DispatchAction 0x08212dbc
#define ADDR_MusicNowPlaying_ShowDefaultLayout 0x08214c44
#define ADDR_Mutex_Init 0x08258b3c
#define ADDR_Mutex_InitRecursiveCore 0x08258afc
#define ADDR_Mutex_Lock 0x08258b34
#define ADDR_Mutex_Unlock 0x08258b38
#define ADDR_NativePath_Destroy 0x0826fcf4
#define ADDR_NativePath_InitEmpty 0x0826fcc4
#define ADDR_NativePath_InitFromString 0x0826fc94
#define ADDR_NativePath_InitUtf8 0x0826fc7c
#define ADDR_NativeString_AppendUtf8 0x0826d2d4
#define ADDR_NativeString_Assign 0x0826dea0
#define ADDR_NativeString_AssignCharacters 0x0826ced0
#define ADDR_NativeString_AssignUtf16 0x0826cfa0
#define ADDR_NativeString_AssignUtf8 0x0826cd94
#define ADDR_NativeString_CompareUtf8 0x0829bd78
#define ADDR_NativeString_Compose 0x0826d7ac
#define ADDR_NativeString_DecodePercent 0x0816e088
#define ADDR_NativeString_Destroy 0x0826de7c
#define ADDR_NativeString_Equals 0x082a1758
#define ADDR_NativeString_Find 0x0829bb80
#define ADDR_NativeString_FindCharacter 0x0829bc30
#define ADDR_NativeString_FindIgnoreCase 0x0829b998
#define ADDR_NativeString_Format 0x0826d3cc
#define ADDR_NativeString_GetCharacter 0x0829bcd8
#define ADDR_NativeString_GetUtf8 0x0829bac0
#define ADDR_NativeString_InitConcat 0x082a17f0
#define ADDR_NativeString_InitCopy 0x0826ddd8
#define ADDR_NativeString_InitEmpty 0x0826de38
#define ADDR_NativeString_InitFirst 0x0829bcb0
#define ADDR_NativeString_InitLast 0x0829bcf8
#define ADDR_NativeString_InitSubstring 0x0829bb28
#define ADDR_NativeString_InitUtf8 0x0826dcfc
#define ADDR_NativeString_InsertUtf8 0x0826d410
#define ADDR_NativeString_IsEmpty 0x0829bd80
#define ADDR_NativeString_NotEquals 0x082a17a0
#define ADDR_NativeString_Remove 0x0826d2f8
#define ADDR_NativeString_RemoveCharacter 0x0826d67c
#define ADDR_NativeString_ReplaceCharacter 0x0826d8cc
#define ADDR_NativeString_ToUpper 0x0826cb60
#define ADDR_NativeString_TrimEnd 0x0826dc5c
#define ADDR_NativeString_Truncate 0x0826da3c
#define ADDR_NavigatorProperties_Commit 0x080f707c
#define ADDR_NavigatorProperties_GetInteger 0x080f7348
#define ADDR_NavigatorProperties_GetPointer 0x080f7374
#define ADDR_NavigatorProperties_Has 0x080f70bc
#define ADDR_NavigatorProperties_Keep 0x080f6fa4
#define ADDR_NavigatorProperties_Remove 0x080f7310
#define ADDR_NavigatorProperties_RemoveLasting 0x080f70b4
#define ADDR_NavigatorProperties_SetInteger 0x080f6f2c
#define ADDR_NavigatorProperties_SetPointer 0x080f7174
#define ADDR_NavigatorProperties_SetString 0x080f6f80
#define ADDR_Navigator_CountAboveScreen 0x08104dc4
#define ADDR_Navigator_CountControllers 0x08104d60
#define ADDR_Navigator_Get 0x08104d00
#define ADDR_Navigator_HasScreen 0x08105234
#define ADDR_Navigator_PopControllers 0x08104e18
#define ADDR_Navigator_PopToMainScreen 0x08289714
#define ADDR_Navigator_PopToMainScreenOnly 0x08289864
#define ADDR_Navigator_PopToPixoMainScreen 0x08289768
#define ADDR_Navigator_PopToScreen 0x08289728
#define ADDR_Navigator_PopTop 0x082896b8
#define ADDR_Navigator_PopUntilScreen 0x08105098
#define ADDR_Navigator_Push 0x0810514c
#define ADDR_NestedPlaylistsController_LayoutShown 0x0822f690
#define ADDR_NestedPlaylistsController_SelectRow 0x0822f82c
#define ADDR_NestedPlaylists_BuildAndShowContextualMenu 0x0822fdb4
#define ADDR_NestedPlaylists_DispatchAction 0x0822ea1c
#define ADDR_NestedPlaylists_MapVisibleRow 0x0822fa4c
#define ADDR_NestedVideoPlaylists_DispatchAction 0x08254c00
#define ADDR_NoteLinks_HighlightNext 0x0812aeec
#define ADDR_NoteLinks_HighlightPrevious 0x0812afa8
#define ADDR_NoteParser_DecodeRot13 0x0810d704
#define ADDR_NoteParser_HandleTag 0x0810db30
#define ADDR_Note_GetHighlightedLink 0x08280c84
#define ADDR_Note_Load 0x080f81fc
#define ADDR_NotesService_FindAnchor 0x08281f04
#define ADDR_NotesService_FollowLink 0x08281920
#define ADDR_NotesService_Get 0x08281860
#define ADDR_NotesService_GetCurrentNote 0x08281bcc
#define ADDR_NotesService_GetResource 0x08281124
#define ADDR_NotesService_HandleEvent 0x082828c8
#define ADDR_NotesService_Load 0x08280ba4
#define ADDR_NotesService_PushHistory 0x08280e4c
#define ADDR_NotesService_ScrollToAnchor 0x08281bfc
#define ADDR_NotificationCenter_AddObserver 0x0824e478
#define ADDR_NotificationCenter_Broadcast 0x0824e35c
#define ADDR_NotificationCenter_Get 0x0824e32c
#define ADDR_NotificationCenter_Post 0x0824e4ec
#define ADDR_Notifier_AddReceiver 0x08050d84
#define ADDR_Notifier_Init 0x0803c834
#define ADDR_Notifier_Post 0x0805bd1c
#define ADDR_NowPlayingModel_AdjustRating 0x081ef200
#define ADDR_NowPlayingModel_AllowIdleJump 0x081ed98c
#define ADDR_NowPlayingModel_BlockIdleJump 0x081eda1c
#define ADDR_NowPlayingModel_Get 0x081ed74c
#define ADDR_NowPlayingModel_GetProperty 0x081eda2c
#define ADDR_NowPlayingModel_HandleEvent 0x081efe74
#define ADDR_NowPlayingModel_HandleIdleTimer 0x081eedf4
#define ADDR_NowPlayingModel_HandlePlayState 0x081ef0f0
#define ADDR_NowPlayingModel_NotifyPlayStateImages 0x081ef424
#define ADDR_NowPlayingModel_ObserveInput 0x081ed870
#define ADDR_NowPlayingModel_RefreshCurrentItem 0x081ef48c
#define ADDR_NowPlayingModel_RestartIdleTimer 0x081ed9f0
#define ADDR_NowPlayingTVOutAsk_HandleSelect 0x08223458
#define ADDR_NowPlaying_BuildAndShowContextualMenu 0x0821505c
#define ADDR_NowPlaying_CommitShuffleSlider 0x0821484c
#define ADDR_NowPlaying_EmitLayoutEvent 0x0820da24
#define ADDR_NowPlaying_HandleControlTimeout 0x08215028
#define ADDR_NowPlaying_HandleNextTrack 0x0820dae8
#define ADDR_NowPlaying_HandlePreviousTrack 0x0820db7c
#define ADDR_NowPlaying_HandleSelectGenius 0x082140cc
#define ADDR_NowPlaying_HandleSelectProgress 0x08214a00
#define ADDR_NowPlaying_HandleSelectRating 0x08214104
#define ADDR_NowPlaying_HandleSelectScrub 0x08213c58
#define ADDR_NowPlaying_HandleSelectShuffleSlider 0x082154cc
#define ADDR_NowPlaying_HandleStartGenius 0x08213e34
#define ADDR_NowPlaying_HandleWheelGenius 0x08214e68
#define ADDR_NowPlaying_HandleWheelRating 0x0820d394
#define ADDR_NowPlaying_HandleWheelShuffleSlider 0x08215404
#define ADDR_NowPlaying_RestartTimer 0x0820d7f0
#define ADDR_NowPlaying_ViewAlbum 0x082138d8
#define ADDR_NowPlaying_ViewArtist 0x08213af0
#define ADDR_Object_GetInterface 0x0826c594
#define ADDR_Observer_AddSubscription 0x08119e10
#define ADDR_Observer_Notify 0x0811a310
#define ADDR_Observer_NotifyAndDelete 0x08119f7c
#define ADDR_Observer_RemoveFromAllSubjects 0x0811a008
#define ADDR_Observer_RemoveSubscription 0x0811a0d8
#define ADDR_OnTheGo_AddBrowserSelection 0x081095f8
#define ADDR_OnTheGo_AddSelection 0x0807c758
#define ADDR_OnTheGo_RemoveEntry 0x0803d5c8
#define ADDR_OnTheGo_RestoreFromFile 0x080a014c
#define ADDR_OnTheGo_SaveAsPlaylist 0x0805ad58
#define ADDR_OnTheGo_WritePlaylistInfo 0x08063770
#define ADDR_OnTheGo_WriteSavedPlaylistInfo 0x080b4048
#define ADDR_OptionBarView_Construct 0x081e0d1c
#define ADDR_OptionBarView_Draw 0x081e06d0
#define ADDR_OptionBarView_DrawThumb 0x081e09c8
#define ADDR_OptionBarView_DrawWell 0x081e0b28
#define ADDR_OptionBarView_SetSelected 0x081e0688
#define ADDR_PCMDecoder_Close 0x081a554c
#define ADDR_PCMDecoder_Configure 0x081a5580
#define ADDR_PCMDecoder_Construct 0x081a5738
#define ADDR_PCMDecoder_DecodeFrame 0x081a5264
#define ADDR_PCMDecoder_Get 0x081a51c4
#define ADDR_PCMDecoder_Halt 0x081a51a8
#define ADDR_PCMDecoder_Pause 0x081a572c
#define ADDR_PCMDecoder_Resume 0x081a56f0
#define ADDR_PCMDecoder_ScheduleNext 0x081a56a4
#define ADDR_PCMDecoder_Unhalt 0x081a522c
#define ADDR_PCMDecoder_WaitForWork 0x081a56c8
#define ADDR_PCMParser_Construct 0x082799a0
#define ADDR_PCMParser_Delete 0x08279a18
#define ADDR_PCMParser_GetInfo 0x08279558
#define ADDR_PMU_ConfigureInterrupts 0x082dc10c
#define ADDR_PMU_DecodeInterrupts 0x0836414c
#define ADDR_PMU_HandleInterrupt 0x08051c38
#define ADDR_PMU_IsAdapterPresent 0x082dbe0c
#define ADDR_PMU_IsBatteryLow 0x082dc160
#define ADDR_PMU_IsSystemVoltageLow 0x082dbe64
#define ADDR_PMU_IsUsbHostPresent 0x082dc1a0
#define ADDR_PMU_IsUsbPowerPresent 0x082dc598
#define ADDR_PMU_Lock 0x0805f67c
#define ADDR_PMU_MeasureAdcInput 0x08363c94
#define ADDR_PMU_ReadAdc 0x082dc208
#define ADDR_PMU_ReadAdcMillivolts 0x082dc278
#define ADDR_PMU_ReadInterrupts 0x08364098
#define ADDR_PMU_ReadMemory 0x082dc2e8
#define ADDR_PMU_ReadRegisters 0x08363dec
#define ADDR_PMU_ReadRtc 0x082dc324
#define ADDR_PMU_RequestShutdown 0x082dc4a4
#define ADDR_PMU_SelectUsbSupply 0x082b2f84
#define ADDR_PMU_SetAccessoryBias 0x082dc358
#define ADDR_PMU_SetBacklightEnabled 0x08363c70
#define ADDR_PMU_SetBacklightLevel 0x08363e78
#define ADDR_PMU_SetBacklightPercent 0x082dc3c4
#define ADDR_PMU_SetCodecSupply 0x082dbee8
#define ADDR_PMU_SetDiskSupply 0x082dc1dc
#define ADDR_PMU_SetHcldo 0x082dbe9c
#define ADDR_PMU_SetUsbSupply 0x082dbf34
#define ADDR_PMU_ShutdownAndWait 0x0805c308
#define ADDR_PMU_Unlock 0x08059768
#define ADDR_PMU_WriteInterruptMasks 0x08364118
#define ADDR_PMU_WriteLdo 0x08363ae8
#define ADDR_PMU_WriteMemory 0x082dc5e4
#define ADDR_PMU_WriteRegisters 0x08363f58
#define ADDR_PMU_WriteRtc 0x082dc620
#define ADDR_Partition_FindData 0x0809b7e8
#define ADDR_Partition_FindFirmware 0x080a91b0
#define ADDR_Partition_MountData 0x08071854
#define ADDR_Partition_QueryFirmwareExtent 0x082b3c40
#define ADDR_Partition_WriteFirmwareLayout 0x082b3d3c
#define ADDR_PcfPowerMgrTask_Run 0x0838a2cc
#define ADDR_PhotoAlbum_CopyName 0x080474a4
#define ADDR_PhotoAlbum_Create 0x080530d4
#define ADDR_PhotoAlbum_FindImageById 0x080454a8
#define ADDR_PhotoAlbum_GetImageAt 0x08047700
#define ADDR_PhotoAlbum_GetName 0x080fc22c
#define ADDR_PhotoAlbum_GetNext 0x08048cc4
#define ADDR_PhotoAlbum_IsValid 0x0804cd08
#define ADDR_PhotoAlbum_ReleaseImages 0x08061144
#define ADDR_PhotoBrowseService_Attach 0x081c2ca8
#define ADDR_PhotoBrowseService_Get 0x081c165c
#define ADDR_PhotoBrowseService_GetAlbumPhotoCount 0x081c2268
#define ADDR_PhotoBrowseService_Release 0x081c2350
#define ADDR_PhotoBrowseService_SetAlbum 0x081c16a0
#define ADDR_PhotoBrowseService_SetPhoto 0x081c2064
#define ADDR_PhotoBrowseService_SetSlidePeriod 0x081c25a0
#define ADDR_PhotoBrowseService_StartGrid 0x081c2488
#define ADDR_PhotoBrowseService_StartPreview 0x081c289c
#define ADDR_PhotosMenuController_Construct 0x08193790
#define ADDR_PhotosMenuController_CreateNamed 0x081934a0
#define ADDR_PhotosMenuController_CreateScreen 0x08193738
#define ADDR_PhotosMenu_DispatchAction 0x081933d0
#define ADDR_PhotosMenu_HandleBrowseAlbum 0x08193640
#define ADDR_PhotosMenu_HandleHiliteAlbum 0x081936bc
#define ADDR_PhotosMenu_HandlePlayPause 0x08193550
#define ADDR_PickerView_CreateFromDescriptor 0x081af94c
#define ADDR_PictureTransition_Construct 0x081ebfd0
#define ADDR_Piezo_PlayToneBlocking 0x082b2f24
#define ADDR_Pixel_BlendOver 0x080dc97c
#define ADDR_Pixel_Mix 0x082687dc
#define ADDR_Pixel_Unpack 0x080e261c
#define ADDR_Platform_GetFireWireGuid 0x08360644
#define ADDR_Platform_GetFireWireGuidBytes 0x0804b2f8
#define ADDR_Platform_GetHeapRegion 0x0804b448
#define ADDR_Platform_GetImportedSysInfo 0x08360620
#define ADDR_Platform_HasRegionalVolumeLimit 0x0804b17c
#define ADDR_Platform_ImportBootSysInfo 0x08360668
#define ADDR_Platform_InitMicrosecondCounter 0x083619c4
#define ADDR_Platform_UsesVolumeWarningPolicy 0x08047450
#define ADDR_PlayCounts_Read 0x080a9e48
#define ADDR_PlayCounts_Write 0x080b3d70
#define ADDR_PlaybackList_GetEntryByIndex 0x0829cab8
#define ADDR_PlaylistsController_Activate 0x08228ccc
#define ADDR_PlaylistsController_SelectRow 0x08229144
#define ADDR_PlistCursor_FindKey 0x08292aa8
#define ADDR_PlistCursor_GetArray 0x08292c10
#define ADDR_PlistCursor_GetCount 0x0815cf94
#define ADDR_PlistCursor_GetInteger 0x08292b94
#define ADDR_PlistCursor_GetInteger64ByKey 0x08292cb0
#define ADDR_PlistCursor_GetString 0x08292d60
#define ADDR_PlistCursor_Init 0x0815cfd8
#define ADDR_PlistDocument_Destroy 0x081bddd8
#define ADDR_PlistDocument_Load 0x081bdd68
#define ADDR_PlistWriter_AddInteger64 0x08118ed0
#define ADDR_PlistWriter_AddUnsigned 0x08118dc0
#define ADDR_PlistWriter_Append 0x08118f74
#define ADDR_PlistWriter_Begin 0x08118f54
#define ADDR_PlistWriter_CloseArray 0x08118d30
#define ADDR_PlistWriter_CloseDict 0x08118cf0
#define ADDR_PlistWriter_Construct 0x08118fd0
#define ADDR_PlistWriter_End 0x08118f30
#define ADDR_PlistWriter_OpenArray 0x08118a74
#define ADDR_PlistWriter_OpenBareDict 0x08118e1c
#define ADDR_PlistWriter_OpenDict 0x08118a14
#define ADDR_PlistWriter_Reset 0x08118f3c
#define ADDR_PlistWriter_WriteBool 0x08118c78
#define ADDR_PlistWriter_WriteData 0x081189a0
#define ADDR_PlistWriter_WriteInteger 0x0811891c
#define ADDR_PlistWriter_WriteInteger64 0x08118ad4
#define ADDR_PlistWriter_WriteReal 0x08118e5c
#define ADDR_PlistWriter_WriteString 0x08118b50
#define ADDR_PlistWriter_WriteUnsigned 0x08118bfc
#define ADDR_PodcastEpisodes_BuildAndShowContextualMenu 0x082309d0
#define ADDR_PodcastEpisodes_DispatchAction 0x0823077c
#define ADDR_Podcasts_AddRowToOnTheGo 0x08227a10
#define ADDR_Podcasts_BuildAndShowContextualMenu 0x08227b68
#define ADDR_Podcasts_DispatchAction 0x08227614
#define ADDR_Podcasts_PlayRow 0x08227ab8
#define ADDR_Podcasts_SelectRow 0x08227900
#define ADDR_PowerController_ApplyBacklight 0x0819adb4
#define ADDR_PowerController_CloseScreen 0x0819bfe8
#define ADDR_PowerController_ForgetScreen 0x0819c258
#define ADDR_PowerController_Get 0x0819aeec
#define ADDR_PowerController_HandleBacklightOff 0x0819af1c
#define ADDR_PowerController_HandleBacklightOn 0x0819b44c
#define ADDR_PowerController_HandleCharging 0x0819b5fc
#define ADDR_PowerController_HandleEnteringSleep 0x0819b880
#define ADDR_PowerController_HandleEvent 0x0819cb2c
#define ADDR_PowerController_HandleGameStarted 0x0819c6fc
#define ADDR_PowerController_HandleIdleClock 0x0819bf68
#define ADDR_PowerController_HandleIdleSleep 0x0819b28c
#define ADDR_PowerController_HandleIdleTimeout 0x0819c62c
#define ADDR_PowerController_HandlePlayingBacklightOff 0x0819bc50
#define ADDR_PowerController_HandleRequestedSleep 0x0819bb18
#define ADDR_PowerController_HandleWheelEvent 0x0819b5b8
#define ADDR_PowerController_NotifyGameStarted 0x0819ae98
#define ADDR_PowerController_NotifyPlaybackStarted 0x0819afd8
#define ADDR_PowerController_NotifyPlaybackStopped 0x0819afe0
#define ADDR_PowerController_NotifyRecordingClosed 0x0819b5f4
#define ADDR_PowerController_NotifyRecordingOpened 0x0819bcf8
#define ADDR_PowerController_ObserveInput 0x0819b10c
#define ADDR_PowerController_PostEvent 0x081d41a0
#define ADDR_PowerController_PostSleepEvent 0x0819b414
#define ADDR_PowerController_RestartIdleTimer 0x0819bd54
#define ADDR_PowerController_RunNextEvent 0x08139494
#define ADDR_PowerController_SetSleepAfterWake 0x0819bc44
#define ADDR_PowerController_WaitAwake 0x080bd4d0
#define ADDR_PowerStatusView_GetLevelChild 0x08193cbc
#define ADDR_PowerStatusView_GetStateChild 0x08193c1c
#define ADDR_PowerStatusView_Refresh 0x08193be4
#define ADDR_PowerStatusView_ShowChildren 0x08193b74
#define ADDR_PowerStatusView_UpdateAll 0x08193b14
#define ADDR_Power_ArmSleepWake 0x080d8590
#define ADDR_Power_CheckAfterUnplug 0x080d886c
#define ADDR_Power_EnterLightSleep 0x0805d0c0
#define ADDR_Power_GetChargeState 0x080498b8
#define ADDR_Power_GetSource 0x082b2fe0
#define ADDR_Power_IsExternalPowerConnected 0x080498f8
#define ADDR_Power_RestartForLowBattery 0x083603b4
#define ADDR_Power_RestoreSleepWake 0x080d8f40
#define ADDR_Power_UpdateChargeBlock 0x08093698
#define ADDR_PreferencesService_Get 0x08167a54
#define ADDR_PreferencesService_Get60BC 0x08168574
#define ADDR_PreferencesService_GetAudiobookSpeed 0x0816736c
#define ADDR_PreferencesService_GetBrightness 0x0816790c
#define ADDR_PreferencesService_GetRadioRecord 0x08167320
#define ADDR_PreferencesService_GetResource 0x08165198
#define ADDR_PreferencesService_GetSortBy 0x081684fc
#define ADDR_PreferencesService_GetTimeInTitle 0x0816833c
#define ADDR_PreferencesService_IsMenuItemVisible 0x08167e80
#define ADDR_PreferencesService_IsMusicMenuItemVisible 0x0816804c
#define ADDR_PreferencesService_ReconcileTimeZone 0x081673d0
#define ADDR_PreferencesService_SetAudiobookSpeed 0x081673a0
#define ADDR_PreferencesService_SetBrightness 0x08167934
#define ADDR_PreferencesService_SetMenuItemVisible 0x08167f40
#define ADDR_PreferencesService_SetMusicMenuItemVisible 0x081682ec
#define ADDR_PreferencesService_SetRadioRecord 0x08167330
#define ADDR_PreferencesService_SetResource 0x08166180
#define ADDR_PreferencesService_SetTimeZone 0x08165048
#define ADDR_PreferencesService_Start 0x08167bb8
#define ADDR_PreferencesService_StoreSlideshow 0x081679cc
#define ADDR_PreferencesService_SyncFromFile 0x0816859c
#define ADDR_Preferences_ClearPlayCountsDirty 0x08059a60
#define ADDR_Preferences_FlushIfDirty 0x08063760
#define ADDR_Preferences_GetClickerRoute 0x080465fc
#define ADDR_Preferences_GetLanguage 0x0816748c
#define ADDR_Preferences_GetLanguageIndex 0x08048968
#define ADDR_Preferences_GetPlayCountsDirty 0x08060604
#define ADDR_Preferences_GetRadioRegion 0x08049b3c
#define ADDR_Preferences_GetRepeatMode 0x08049c14
#define ADDR_Preferences_GetShuffleMode 0x08049f28
#define ADDR_Preferences_GetSortBy 0x08046c7c
#define ADDR_Preferences_GetTimeZoneId 0x0804a144
#define ADDR_Preferences_LoadAndMigrate 0x080587f4
#define ADDR_Preferences_LoadFile 0x0809c69c
#define ADDR_Preferences_MarkDirty 0x080537bc
#define ADDR_Preferences_MarkPlayCountsDirty 0x080537c8
#define ADDR_Preferences_SetAudiobookSpeed 0x0805bf18
#define ADDR_Preferences_SetBacklightTimer 0x0805bf94
#define ADDR_Preferences_SetBrightness 0x0805bfb0
#define ADDR_Preferences_SetClickerRoute 0x0805bef0
#define ADDR_Preferences_SetDaylightSaving 0x0805cc58
#define ADDR_Preferences_SetLanguageIndex 0x0805c230
#define ADDR_Preferences_SetRadioRegion 0x0805c6dc
#define ADDR_Preferences_SetRepeatMode 0x0805c700
#define ADDR_Preferences_SetShuffleMode 0x0805c7dc
#define ADDR_Preferences_SetSortBy 0x0805c02c
#define ADDR_Preferences_SetSoundCheck 0x0805cbbc
#define ADDR_Preferences_SetTimeFlags 0x0805bfe8
#define ADDR_Preferences_SetTimeZoneId 0x0805cc84
#define ADDR_Preferences_SetVolumeLimit 0x0805cec4
#define ADDR_Preferences_StoreClockOffset 0x0805ae6c
#define ADDR_PrefetchAbortVector 0x0802dd28
#define ADDR_PrimaryDatabase_Get 0x081cf418
#define ADDR_PrimaryDatabase_GetPath 0x08294b98
#define ADDR_Process_AddMessageHandler 0x081217a0
#define ADDR_Process_AddMessageHandlers 0x08121854
#define ADDR_Process_GetCurrent 0x080c09f4
#define ADDR_Process_GetCurrentContext 0x08089610
#define ADDR_Process_RunMain 0x080a7844
#define ADDR_Process_Spawn 0x080dee9c
#define ADDR_Process_SpawnLevel 0x080bb938
#define ADDR_Process_SpawnTaskLevel 0x080c7ee8
#define ADDR_ProgressBarStyle8_Construct 0x0820996c
#define ADDR_ProgressBarStyle8_Draw 0x0820938c
#define ADDR_ProgressBar_ComputeFillWidth 0x082051a0
#define ADDR_ProgressBar_Construct 0x08205ddc
#define ADDR_ProgressBar_CreateFromResource 0x081d5fac
#define ADDR_ProgressBar_Draw 0x08205530
#define ADDR_ProgressBar_DrawMarkers 0x0820504c
#define ADDR_ProgressBar_FillWidthForValue 0x08205028
#define ADDR_ProgressBar_InitOptionsFromDescriptor 0x08267404
#define ADDR_ProgressBar_LoadBitmapCaches 0x08205224
#define ADDR_ProgressBar_RefreshFromModel 0x082053a4
#define ADDR_QuickScrollList_IsActive 0x0827d578
#define ADDR_QuickScrollList_PrepareWheel 0x0827e5c0
#define ADDR_QuickScrollList_ScrollByWheel 0x0827dcc4
#define ADDR_QuickScrollList_SetState 0x0827d3cc
#define ADDR_QuickScrollList_ShouldStart 0x0827d958
#define ADDR_QuickScrollList_StepGroup 0x0827cc00
#define ADDR_QuickScrollList_Update 0x0827e428
#define ADDR_QuickScrollModel_AddGlyphs 0x08292910
#define ADDR_QuickScrollModel_Construct 0x0814fb04
#define ADDR_QuickScrollModel_GetProperty 0x0814f7e0
#define ADDR_QuickScrollModel_SetText 0x0814f94c
#define ADDR_QuickScrollModel_ShowDigitsImage 0x0814f9d0
#define ADDR_QuickScroll_ClassifyLabel 0x080cffd0
#define ADDR_RGB565_BlendDownLeft_Quarter 0x080d89dc
#define ADDR_RGB565_BlendDownLeft_ThreeQuarters 0x080d942c
#define ADDR_RGB565_BlendDownRight_Quarter 0x080c7624
#define ADDR_RGB565_BlendDownRight_ThreeQuarters 0x080cc034
#define ADDR_RGB565_BlendDown_Quarter 0x080c76cc
#define ADDR_RGB565_BlendDown_ThreeQuarters 0x080cc0dc
#define ADDR_RGB565_BlendFixed 0x0826a9a8
#define ADDR_RGB565_BlendRight_Quarter 0x080cdde0
#define ADDR_RGB565_BlendRight_ThreeQuarters 0x080cfe7c
#define ADDR_RGB565_ToYuv420 0x080d95f0
#define ADDR_RTC_ApplyDateTime 0x080639a8
#define ADDR_RTC_GetClockOffset 0x0804b284
#define ADDR_RTC_GetRawTime 0x0804b2a4
#define ADDR_RTC_GetZoneOffsets 0x080a072c
#define ADDR_RTC_ReadClock 0x08059408
#define ADDR_RTC_ReadDateTime 0x08083ba4
#define ADDR_RTC_ReadFields 0x0804b678
#define ADDR_RTC_SetDateTime 0x0808d7bc
#define ADDR_RTC_SetTimeHook 0x080c10f8
#define ADDR_RTC_SetZoneHook 0x080d0040
#define ADDR_RTC_SetZoneOffsets 0x080d15bc
#define ADDR_RTC_WriteClock 0x0805c5f0
#define ADDR_RTC_WriteFields 0x0804b954
#define ADDR_RTXCbug_MainMenu 0x082b5b48
#define ADDR_RTXCbug_ObjectsMenu 0x082b64ac
#define ADDR_RTXCbug_Run 0x0835ed30
#define ADDR_RTXCbug_TaskManager 0x0838a730
#define ADDR_RadioModel_ApplyRegion 0x08110740
#define ADDR_RadioModel_Get 0x081105dc
#define ADDR_RadioModel_GetProperty 0x08110924
#define ADDR_RadioModel_HandleEvent 0x081115c4
#define ADDR_RadioModel_IsPaused 0x081115a0
#define ADDR_RadioModel_IsPlaying 0x08111880
#define ADDR_RadioModel_IsTunerAttached 0x08110c78
#define ADDR_RadioModel_NextPreset 0x08110c0c
#define ADDR_RadioModel_Pause 0x0811132c
#define ADDR_RadioModel_PreviousPreset 0x08110df8
#define ADDR_RadioModel_SaveFile 0x08063adc
#define ADDR_RadioModel_SeekDown 0x081115b4
#define ADDR_RadioModel_SeekUp 0x08111494
#define ADDR_RadioModel_SelectRegion 0x08110f64
#define ADDR_RadioModel_SetFrequency 0x081114a4
#define ADDR_RadioModel_Start 0x0811108c
#define ADDR_RadioModel_StepFrequency 0x081108e0
#define ADDR_RadioModel_Stop 0x08111228
#define ADDR_RadioModel_TogglePreset 0x08110fbc
#define ADDR_RadioPreset_Init 0x08111454
#define ADDR_RadioPresets_Find 0x083cccd4
#define ADDR_RadioPresets_GetAt 0x083cccbc
#define ADDR_RadioPresets_Remove 0x08393468
#define ADDR_RadioScreenController_Activate 0x0810fbec
#define ADDR_RadioScreenController_Deactivate 0x0810fd24
#define ADDR_RadioScreenController_HandleAction 0x0810f810
#define ADDR_RadioScreenController_StopScan 0x0810fbac
#define ADDR_RadioStations_Find 0x081d52a0
#define ADDR_RadioStations_Has 0x081d53bc
#define ADDR_RadioStations_Set 0x081d52c0
#define ADDR_RadioTuner_Get 0x0824e8c0
#define ADDR_RadioTuner_GetFrequency 0x08250b28
#define ADDR_RadioTuner_GetRdsText 0x08250b30
#define ADDR_RadioTuner_GetRegion 0x08250e84
#define ADDR_RadioTuner_HandleAccessoryEvent 0x08250dc4
#define ADDR_RadioTuner_IsAttached 0x08250e74
#define ADDR_RadioTuner_OnPacket 0x082a0dac
#define ADDR_RadioTuner_Seek 0x08250e1c
#define ADDR_RadioTuner_SetFrequency 0x08250b9c
#define ADDR_RadioTuner_SetPower 0x08250cfc
#define ADDR_RadioTuner_SetRegion 0x08250e8c
#define ADDR_RadioTuner_StoreFrequency 0x08250bb0
#define ADDR_RadioTuner_StoreRdsRecord 0x08250be0
#define ADDR_Receiver_Init 0x0803c7e0
#define ADDR_Recorder_Get 0x082740dc
#define ADDR_Recorder_Pause 0x08274598
#define ADDR_Recorder_RunTask 0x0807b1a8
#define ADDR_Recorder_Start 0x082745ac
#define ADDR_Recorder_Stop 0x0827453c
#define ADDR_Recorder_WakeWriter 0x082747a0
#define ADDR_Recorder_WritePending 0x08274150
#define ADDR_RecordingBuffer_Append 0x0815d814
#define ADDR_RecordingBuffer_FreeBlock 0x0815d990
#define ADDR_RecordingBuffer_Get 0x0815d440
#define ADDR_RecordingBuffer_PeekBlock 0x0815d768
#define ADDR_RecordingBuffer_Release 0x0815da28
#define ADDR_RecordingBuffer_Reserve 0x0815d4b4
#define ADDR_RecordingBuffer_Reset 0x0815d7dc
#define ADDR_Rect_Intersect 0x08262b54
#define ADDR_Rect_IsEmpty 0x08298ce8
#define ADDR_Rect_Offset 0x08262f00
#define ADDR_Rect_SetEmpty 0x08262f34
#define ADDR_Rect_Union 0x08262d64
#define ADDR_RefreshMenuRow_Initialize 0x0822b494
#define ADDR_RemoteUI_Activate 0x080f422c
#define ADDR_RemoteUI_ApplyState 0x081245d4
#define ADDR_RemoteUI_Get 0x081243c4
#define ADDR_RemoteUI_HandleAction 0x080f40f0
#define ADDR_RemoteUI_HandleEvent 0x0812444c
#define ADDR_RemoteUI_SetActive 0x081242c4
#define ADDR_RemoteUI_SetImage 0x08124134
#define ADDR_RemoteUI_SwitchToDefault 0x080f42dc
#define ADDR_RemoteUI_SwitchToDisplayImage 0x080f4380
#define ADDR_RentalInfoModel_GetDaysLeft 0x08125650
#define ADDR_RentalInfoModel_GetInstance 0x081256c8
#define ADDR_RentalInfoModel_GetSecondsLeft 0x08125670
#define ADDR_RentalInfoModel_SetItem 0x08124ff4
#define ADDR_RentalsController_HiliteRow 0x082204cc
#define ADDR_RentalsController_SelectRow 0x0822053c
#define ADDR_RentalsScreenController_Create 0x08220468
#define ADDR_ResetSocAndWait 0x0835e934
#define ADDR_ResistorAccessoryTask_Run 0x080bed40
#define ADDR_ResistorAccessory_IsPresent 0x080bb544
#define ADDR_ResistorAccessory_IsValidId 0x08076b88
#define ADDR_ResistorAccessory_ReadId 0x080d08f0
#define ADDR_ResistorAccessory_SignalAutobaud 0x082a965c
#define ADDR_ResistorAccessory_SignalUartInit 0x082a9664
#define ADDR_ResourceBank_ConstructRom 0x08112420
#define ADDR_ResourceBank_Destroy 0x081124a4
#define ADDR_ResourceBank_FirstResource 0x081120f4
#define ADDR_ResourceBank_GetResource 0x08111d74
#define ADDR_ResourceBank_InitOverrides 0x08111f00
#define ADDR_ResourceBank_NextResource 0x08112000
#define ADDR_ResourceBank_RemoveHeapResource 0x08111fbc
#define ADDR_ResourceBank_SetResource 0x08111e20
#define ADDR_ResourceBlockList_AppendBorrowedBlock 0x0817a7ec
#define ADDR_ResourceBlockList_Construct 0x0817a9bc
#define ADDR_ResourceBlockList_Load 0x0817a82c
#define ADDR_ResourceDtTm_CopyDefault 0x0827b844
#define ADDR_ResourceName_GetId 0x08286e74
#define ADDR_ResourceNames_FindOrInsertSlot 0x083d242c
#define ADDR_ResourceOverrides_EraseEntry 0x08122574
#define ADDR_ResourceOverrides_Find 0x0812252c
#define ADDR_ResourceScreen_Activate 0x08398954
#define ADDR_ResourceScreen_Deactivate 0x08398b6c
#define ADDR_ResourceScreen_HandleEvent 0x08398bdc
#define ADDR_ResourceScreen_ShowLayout 0x08398a94
#define ADDR_ResourceScreen_SwitchLayout 0x08398a70
#define ADDR_ResourceService_FindResource 0x08268bb8
#define ADDR_ResourceService_GetBitmap 0x08268d84
#define ADDR_ResourceService_GetIndexedResource 0x08138dd8
#define ADDR_ResourceService_GetResource 0x08268b64
#define ADDR_ResourceService_GetString 0x08268d94
#define ADDR_ResourceService_SetResource 0x08268c28
#define ADDR_RomResourceIndex_Find 0x0815135c
#define ADDR_RootView_Composite 0x08113664
#define ADDR_RootView_RunLayout 0x081134e0
#define ADDR_RtcTimerMgrTask_Run 0x0838a3e4
#define ADDR_Runtime_Abort 0x0802606c
#define ADDR_Runtime_Bsearch 0x08053c54
#define ADDR_Runtime_Free 0x08023ef0
#define ADDR_Runtime_IDiv64 0x08023f5c
#define ADDR_Runtime_IDivMod 0x08026690
#define ADDR_Runtime_Malloc 0x08023ed4
#define ADDR_Runtime_Memcmp 0x0802608c
#define ADDR_Runtime_Memcpy 0x22000020
#define ADDR_Runtime_Memcpy_thunk 0x0802ced8
#define ADDR_Runtime_Memmove 0x220000d4
#define ADDR_Runtime_Memset 0x0802610c
#define ADDR_Runtime_OperatorDelete 0x082a1730
#define ADDR_Runtime_OperatorNew 0x082a17e0
#define ADDR_Runtime_OperatorNewChecked 0x0825d5fc
#define ADDR_Runtime_Panic 0x0803930c
#define ADDR_Runtime_Qsort 0x080ddab0
#define ADDR_Runtime_QsortArm 0x08025dfc
#define ADDR_Runtime_Realloc 0x08023f14
#define ADDR_Runtime_ReportUncaughtException 0x0825de34
#define ADDR_Runtime_Snprintf 0x08024890
#define ADDR_Runtime_SortPairs 0x08057010
#define ADDR_Runtime_SortWords 0x08056e64
#define ADDR_Runtime_Sprintf 0x080e2e0c
#define ADDR_Runtime_SquareRootQ8 0x0824df84
#define ADDR_Runtime_Strlen 0x08388eac
#define ADDR_Runtime_UDiv64 0x08024024
#define ADDR_Runtime_UDivMod 0x0802c03c
#define ADDR_Runtime_Vsnprintf 0x080280bc
#define ADDR_Runtime_Vsprintf 0x0802477c
#define ADDR_SCSIResult_Clear 0x08279b4c
#define ADDR_SCSIResult_Initialize 0x08279b60
#define ADDR_SCSIResult_IsSuccess 0x08279b3c
#define ADDR_SCSIResult_SetSense 0x08279b2c
#define ADDR_SCSI_AcquireMedium 0x080ed98c
#define ADDR_SCSI_ApplyModePages 0x080f09c0
#define ADDR_SCSI_BeginFirmwareTransfer 0x080f0688
#define ADDR_SCSI_BuildSerialNumberPage 0x080f2c74
#define ADDR_SCSI_CheckMedium 0x080f1c78
#define ADDR_SCSI_DispatchCommand 0x080eda30
#define ADDR_SCSI_Eject 0x080edd84
#define ADDR_SCSI_FinishFirmwareTransfer 0x080f10a8
#define ADDR_SCSI_HandleCommandD5 0x080f1550
#define ADDR_SCSI_HandleInquiry 0x080ee540
#define ADDR_SCSI_HandleReadBuffer 0x080efa24
#define ADDR_SCSI_HandleReceiveDiagnostic 0x080f28b8
#define ADDR_SCSI_HandleSendDiagnostic 0x080f1778
#define ADDR_SCSI_HandleStartStopUnit 0x080f1124
#define ADDR_SCSI_HandleVpdPage 0x080f19b4
#define ADDR_SCSI_HandleWriteBuffer 0x080eff88
#define ADDR_SCSI_InitContext 0x080f3228
#define ADDR_SCSI_ReadFirmwarePartitionSize 0x080f1d64
#define ADDR_SCSI_ReleaseMedium 0x080f0c6c
#define ADDR_SCSI_RequestMedium 0x080f30e8
#define ADDR_SCSI_ResizeFirmwarePartition 0x080f1ed4
#define ADDR_SCSI_RestartIfUpdatePending 0x080eef90
#define ADDR_SCSI_SendModePages 0x080f00a0
#define ADDR_SCSI_WriteFirmwareBlocks 0x080f1394
#define ADDR_SbitFont_BuildGlyphs 0x0829d560
#define ADDR_SbitFont_BuildStrike 0x0829d49c
#define ADDR_SbitFont_GetBuiltGlyph 0x0829d848
#define ADDR_SbitFont_GetGlyphSet 0x0829d810
#define ADDR_ScalableFont_BuildGlyphs 0x08291240
#define ADDR_ScalableFont_Close 0x08123670
#define ADDR_ScalableFont_GetBuiltGlyph 0x082914d4
#define ADDR_ScalableFont_GetGlyphIndex 0x08291190
#define ADDR_ScalableFont_GetGlyphMetrics 0x08291520
#define ADDR_ScalableFont_GetGlyphSet 0x0829149c
#define ADDR_ScalableFont_Init 0x0812380c
#define ADDR_ScalableFont_Open 0x081235d4
#define ADDR_ScalableFont_RenderGlyph 0x082913cc
#define ADDR_ScaleMoveTransition_Construct 0x08103040
#define ADDR_ScaleTransition_Construct 0x08125aa4
#define ADDR_ScaledFontEntry_Close 0x0818eb0c
#define ADDR_ScaledFontEntry_Construct 0x0818eb24
#define ADDR_Scheduler_YieldOrDelay 0x0804ba3c
#define ADDR_ScreenController_BuildEventName 0x08291974
#define ADDR_ScreenController_Construct 0x0812a40c
#define ADDR_ScreenController_Cover 0x08103254
#define ADDR_ScreenController_CreateNamed 0x0812a0d8
#define ADDR_ScreenController_DispatchNamedEvent 0x0812a070
#define ADDR_ScreenController_Enter 0x081031c4
#define ADDR_ScreenController_GetName 0x08129d3c
#define ADDR_ScreenController_HandleEvent 0x0812a39c
#define ADDR_ScreenController_Leave 0x08103128
#define ADDR_ScreenController_PopSelf 0x081034f0
#define ADDR_ScreenController_RestartTimer 0x08103360
#define ADDR_ScreenController_StartTimer 0x081032fc
#define ADDR_ScreenController_StopTimer 0x081032b8
#define ADDR_ScreenController_SwitchLayoutDefault 0x08129994
#define ADDR_ScreenDefinition_Destruct 0x0813cb3c
#define ADDR_ScreenDefinition_GetOrInsertLayout 0x0813ca2c
#define ADDR_ScreenLockService_BeginVolumeEntry 0x08276074
#define ADDR_ScreenLockService_CheckVolumeCombination 0x08276648
#define ADDR_ScreenLockService_DecrementDigit 0x08275b24
#define ADDR_ScreenLockService_EndVolumeEntry 0x08275b14
#define ADDR_ScreenLockService_Get 0x08275c10
#define ADDR_ScreenLockService_GetFocusedDigit 0x08275b98
#define ADDR_ScreenLockService_GetLockState 0x082760a0
#define ADDR_ScreenLockService_GetProperty 0x082755ec
#define ADDR_ScreenLockService_IncrementDigit 0x08275ba0
#define ADDR_ScreenLockService_LoadLockFile 0x082764d8
#define ADDR_ScreenLockService_Lock 0x08275cc8
#define ADDR_ScreenLockService_SaveLockFile 0x08276140
#define ADDR_ScreenLockService_SelectDigit 0x08275528
#define ADDR_ScreenLockService_SelectVolumeDigit 0x08276384
#define ADDR_ScreenLockService_SetLockState 0x082760c4
#define ADDR_ScreenLockService_Unlock 0x08275e7c
#define ADDR_ScreenState_Init 0x0827dc70
#define ADDR_ScsiDiskClient_Create 0x08130648
#define ADDR_ScsiDiskClient_Request 0x08130620
#define ADDR_ScsiDiskMedia_HandlePowerEvent 0x08130be8
#define ADDR_SearchController_Activate 0x08125c14
#define ADDR_SearchController_AddRowToOnTheGo 0x08126604
#define ADDR_SearchController_Construct 0x08126964
#define ADDR_SearchController_Deactivate 0x08125d20
#define ADDR_SearchController_HandleBusy 0x081267cc
#define ADDR_SearchController_HandleEvent 0x081268b4
#define ADDR_SearchController_HandleKeyboard 0x08125e94
#define ADDR_SearchController_HandleResults 0x081265e4
#define ADDR_SearchController_HideKeyboard 0x08125af4
#define ADDR_SearchController_PlayRow 0x081266a0
#define ADDR_SearchController_SelectRow 0x08126248
#define ADDR_SearchController_SortRows 0x0812681c
#define ADDR_SearchModule_PrepareService 0x080f8eb4
#define ADDR_SearchModule_ReloadService 0x080f8e04
#define ADDR_SearchResultsList_Clear 0x083d2ea8
#define ADDR_SearchResultsList_PushFront 0x083d2dc8
#define ADDR_SearchResults_CountHits 0x08164c18
#define ADDR_SearchResults_Create 0x08164df4
#define ADDR_SearchResults_FreeScores 0x08164c4c
#define ADDR_SearchResults_HasAllScores 0x08164cbc
#define ADDR_SearchResults_InitCopy 0x08164d44
#define ADDR_SearchResults_Reserve 0x08164c74
#define ADDR_SearchRows_AppendNew 0x08154df8
#define ADDR_SearchRows_Assign 0x08154b04
#define ADDR_SearchRows_Compare 0x080b3944
#define ADDR_SearchRows_GetCount 0x08292a34
#define ADDR_SearchRows_GetRow 0x08292a28
#define ADDR_SearchRows_IsComplete 0x0815497c
#define ADDR_SearchRows_Sort 0x08154d68
#define ADDR_SearchRows_SortNext 0x081549bc
#define ADDR_SearchRows_Update 0x08154bec
#define ADDR_SearchService_CancelQuery 0x08128018
#define ADDR_SearchService_CopyBrowserRef 0x081272d8
#define ADDR_SearchService_CopyQuery 0x08127998
#define ADDR_SearchService_CopyRowDetail 0x08127540
#define ADDR_SearchService_CopyRowTitle 0x081270fc
#define ADDR_SearchService_CountResults 0x081276cc
#define ADDR_SearchService_Create 0x08129134
#define ADDR_SearchService_GetIndexedProperty 0x08128a90
#define ADDR_SearchService_GetProperty 0x081272e0
#define ADDR_SearchService_GetRow 0x08291858
#define ADDR_SearchService_HandleEvent 0x08128f98
#define ADDR_SearchService_HandlePollTimer 0x08128068
#define ADDR_SearchService_HelperThread 0x081284dc
#define ADDR_SearchService_HelperThreadEntry 0x0812836c
#define ADDR_SearchService_InsertTopResult 0x08129040
#define ADDR_SearchService_IsBusy 0x08126b74
#define ADDR_SearchService_NotifyProgress 0x08128e84
#define ADDR_SearchService_NotifyTopResults 0x08128ddc
#define ADDR_SearchService_Prepare 0x08128124
#define ADDR_SearchService_PublishResults 0x08128980
#define ADDR_SearchService_ReadRowTitle 0x08127120
#define ADDR_SearchService_RejectsItem 0x081280bc
#define ADDR_SearchService_RequestQuery 0x08128248
#define ADDR_SearchService_RequestStop 0x08127fe8
#define ADDR_SearchService_ResetBrowser 0x08128f1c
#define ADDR_SearchService_RowsComplete 0x08127990
#define ADDR_SearchService_RunFullQuery 0x08127a80
#define ADDR_SearchService_RunQuery 0x08126b90
#define ADDR_SearchService_ScoreMatch 0x08126a54
#define ADDR_SearchService_ScoreWord 0x0812837c
#define ADDR_SearchService_SelectAlbum 0x08128fe0
#define ADDR_SearchService_SelectArtist 0x08126afc
#define ADDR_SearchService_SetKindMode 0x08127818
#define ADDR_SearchService_SetProperty 0x08127764
#define ADDR_SearchService_SetResults 0x08128ec8
#define ADDR_SearchService_ShowsAlbums 0x0812795c
#define ADDR_SearchService_ShowsArtists 0x081280a0
#define ADDR_SearchService_ShowsSongs 0x081278d4
#define ADDR_SearchService_ShowsVideos 0x08127978
#define ADDR_SearchService_SortRows 0x081271a8
#define ADDR_SearchService_StopPollTimer 0x081278f0
#define ADDR_SelectionGradient_GetBitmap 0x0809353c
#define ADDR_SelectionModel_FindView 0x0817d4b8
#define ADDR_SelectionModel_FlashRow 0x0817cd78
#define ADDR_SelectionModel_GetCurrentIndex 0x0817de04
#define ADDR_SelectionModel_GetResource 0x0817d15c
#define ADDR_SelectionModel_GlyphPreloadStep 0x0817dc20
#define ADDR_SelectionModel_GlyphsReady 0x0817da70
#define ADDR_SelectionModel_MarkAlarmWaiting 0x0817da9c
#define ADDR_SelectionModel_ScrollView 0x0817cee8
#define ADDR_SelectionModel_ScrollViewInLayout 0x0817d870
#define ADDR_SelectionModel_ShowTriggeredAlarm 0x0817d9d0
#define ADDR_SelectionModel_StartGlyphPreload 0x0817d5f0
#define ADDR_Semaphore_Create 0x0804b8b0
#define ADDR_Semaphore_Destroy 0x0804b604
#define ADDR_Semaphore_Post 0x0804b8fc
#define ADDR_Semaphore_PostFromInterrupt 0x0804b924
#define ADDR_Semaphore_PostHandle 0x080cfefc
#define ADDR_Semaphore_Wait 0x0804bad0
#define ADDR_Semaphore_WaitTimeout 0x0804ba58
#define ADDR_Semihost_DebugPrintf 0x082b3ed0
#define ADDR_Semihost_DebugVPrintf 0x0838d850
#define ADDR_Semihost_Dispatch 0x0804b3c4
#define ADDR_Semihost_ReadConsoleLine 0x082cd140
#define ADDR_Semihost_WriteChar 0x0806bb64
#define ADDR_Semihost_WriteSpan 0x0808347c
#define ADDR_SerialAccessoryTask_Run 0x080c3394
#define ADDR_SerialAccessory_ParseRing 0x080c1464
#define ADDR_SerialAccessory_Run 0x080c0800
#define ADDR_SerialContext_Init 0x082a5084
#define ADDR_SerialRing_Init 0x0815b290
#define ADDR_SerialRing_IsEmpty 0x0815b278
#define ADDR_SerialRing_Pop 0x0815b224
#define ADDR_SerialRing_Push 0x0815b24c
#define ADDR_SerialTransport_Create 0x08143b68
#define ADDR_SerialTransport_DeliverFrame 0x08143b30
#define ADDR_SerialTransport_ForwardEvent 0x08143a28
#define ADDR_SerialTransport_PostEvent 0x08143aec
#define ADDR_SerialTransport_ReceiveFrame 0x08143a70
#define ADDR_SerialTransport_Send 0x08143a98
#define ADDR_Serial_HandleInterrupt 0x0808e1d8
#define ADDR_Serial_InterruptEntry 0x082a966c
#define ADDR_Serial_StorePort1Byte 0x080cf7ec
#define ADDR_Serial_WritePort1 0x080cf798
#define ADDR_SetWarmBootModeTag 0x082b3a44
#define ADDR_SettingsBacklight_HandleAction 0x082086a0
#define ADDR_SettingsBacklight_Save 0x0820896c
#define ADDR_SettingsBacklight_ShowPreview 0x08208a08
#define ADDR_SettingsController_ConfirmResetAll 0x08212820
#define ADDR_SettingsEQ_ApplySelection 0x081347b0
#define ADDR_SettingsEQ_HandleAction 0x081345e4
#define ADDR_SettingsEQ_HandleEvent 0x08398e78
#define ADDR_SettingsEQ_SelectCurrentRow 0x08134750
#define ADDR_SettingsEQ_ShowPreview 0x08134690
#define ADDR_SettingsMainMenu_HandleAction 0x081d2144
#define ADDR_SettingsMenuListScreenController_Activate 0x083a4878
#define ADDR_SettingsMenuListScreenController_Deactivate 0x083a4a90
#define ADDR_SettingsModel_AdjustBrightness 0x081e2ee8
#define ADDR_SettingsModel_AdjustScrollingSpeed 0x081e3f98
#define ADDR_SettingsModel_AdjustVolumeLimit 0x081e3314
#define ADDR_SettingsModel_ApplyLanguage 0x081e38a8
#define ADDR_SettingsModel_ApplyMainMenuPreferences 0x081e2a50
#define ADDR_SettingsModel_ApplyMusicMenuPreferences 0x081e2e48
#define ADDR_SettingsModel_Construct 0x081e4010
#define ADDR_SettingsModel_FormatBytes 0x081e35c0
#define ADDR_SettingsModel_GetBacklightPreviewBitmap 0x081e3074
#define ADDR_SettingsModel_GetBacklightPreviewText 0x081e358c
#define ADDR_SettingsModel_GetEQPresetName 0x081e0fc0
#define ADDR_SettingsModel_GetEQPresetPreview 0x081e0f74
#define ADDR_SettingsModel_GetIndexedProperty 0x081e30ac
#define ADDR_SettingsModel_GetInstance 0x081e0ff4
#define ADDR_SettingsModel_GetLanguageIndex 0x081e21e0
#define ADDR_SettingsModel_GetLanguageName 0x081e1ea8
#define ADDR_SettingsModel_GetPackedLanguageCode 0x081e3b4c
#define ADDR_SettingsModel_GetProperty 0x081e11f4
#define ADDR_SettingsModel_GetSlideshowRepeat 0x081e3a04
#define ADDR_SettingsModel_GetSlideshowShuffle 0x081e3a54
#define ADDR_SettingsModel_GetSlideshowTransition 0x081e3d0c
#define ADDR_SettingsModel_GetTVOut 0x081e1e3c
#define ADDR_SettingsModel_GetTVSignal 0x081e223c
#define ADDR_SettingsModel_InitMainMenuRows 0x081e23e0
#define ADDR_SettingsModel_InitMusicMenuRows 0x081e2bac
#define ADDR_SettingsModel_IsTVWideScreen 0x081e3fc8
#define ADDR_SettingsModel_IsVideoFit 0x081e3a74
#define ADDR_SettingsModel_LoadPreferences 0x081e3f00
#define ADDR_SettingsModel_NotifyBrightness 0x081e3388
#define ADDR_SettingsModel_NotifyClicker 0x081e22f8
#define ADDR_SettingsModel_NotifyRepeat 0x081e2120
#define ADDR_SettingsModel_NotifyShuffle 0x081e2360
#define ADDR_SettingsModel_NotifySortBy 0x081e216c
#define ADDR_SettingsModel_NotifySoundCheck 0x081e33e0
#define ADDR_SettingsModel_NotifyVolumeLimit 0x081e3620
#define ADDR_SettingsModel_ResetAllSettings 0x081e1e6c
#define ADDR_SettingsModel_ResetMainMenu 0x081e1024
#define ADDR_SettingsModel_ResetMusicMenu 0x081e1134
#define ADDR_SettingsModel_SelectEQMenuIndex 0x081e4008
#define ADDR_SettingsModel_SetBacklightPreviewIndex 0x081e39e4
#define ADDR_SettingsModel_SetBacklightTimer 0x081e3848
#define ADDR_SettingsModel_SetLanguage 0x081e226c
#define ADDR_SettingsModel_SetPreviewIndex 0x081e11d4
#define ADDR_SettingsModel_SetSlideshowTransition 0x081e3d2c
#define ADDR_SettingsModel_ToggleClicker 0x081e300c
#define ADDR_SettingsModel_ToggleMainMenuItem 0x081e3460
#define ADDR_SettingsModel_ToggleMusicMenuItem 0x081e36ac
#define ADDR_SettingsModel_ToggleRepeat 0x081e2b44
#define ADDR_SettingsModel_ToggleShuffle 0x081e3040
#define ADDR_SettingsModel_ToggleSortBy 0x081e2b78
#define ADDR_SettingsModel_ToggleSoundCheck 0x081e37e0
#define ADDR_SettingsMusicMenu_HandleAction 0x081dd60c
#define ADDR_SettingsReset_HandleAction 0x08212764
#define ADDR_SettingsReset_HandleLanguage 0x08212944
#define ADDR_SettingsVolumeLimit_Activate 0x081f8f80
#define ADDR_SettingsVolumeLimit_Finish 0x081f9034
#define ADDR_SettingsVolumeLimit_HandleCenter 0x081f8fb0
#define ADDR_SettingsVolumeLimit_HandleEvent 0x081f9164
#define ADDR_SettingsVolumeLimit_HandleMenu 0x081f8f34
#define ADDR_SettingsVolumeLimit_HandlePlay 0x081f90d8
#define ADDR_SettingsVolumeLimit_HandleWheel 0x081f8f00
#define ADDR_Settings_CollectPropertyResources 0x08295174
#define ADDR_Settings_FormatByteCount 0x081e1f24
#define ADDR_Settings_GetEUVolumeLimit 0x0804b06c
#define ADDR_Settings_HandleAction 0x0821daf4
#define ADDR_Settings_HandleLanguage 0x0821e360
#define ADDR_Settings_OpenVolumeLimitOrLock 0x0821e584
#define ADDR_Settings_OpenVolumeLimitOrLockOrEU 0x0821e634
#define ADDR_Settings_RegisterControllerFactories 0x08167508
#define ADDR_Settings_SetEQPreset 0x0805c0b8
#define ADDR_Settings_SetEUVolumeLimit 0x0805ce10
#define ADDR_Settings_ShowBacklightTimer 0x0821e504
#define ADDR_Settings_ToggleRecommendedVolumeLimit 0x0821e714
#define ADDR_Settings_UpdateRadioItems 0x082851cc
#define ADDR_Sha1HwStream_Create 0x08040ecc
#define ADDR_Sha1HwStream_Finish 0x082bd344
#define ADDR_Sha1HwStream_Update 0x0804bafc
#define ADDR_Sha1Hw_Process 0x0805a11c
#define ADDR_Sha1_Digest 0x0805a0c4
#define ADDR_Sha1_Final 0x0805a1b8
#define ADDR_Sha1_Init 0x0805a334
#define ADDR_Sha1_Update 0x0805a388
#define ADDR_SilverGlobalController_HandleMikeyCenterDoubleClick 0x081c6314
#define ADDR_SilverGlobalController_HandleMikeyCenterTripleClick 0x081c6348
#define ADDR_SilverGlobalController_HandleNext 0x081c39b8
#define ADDR_SilverGlobalController_HandlePrevious 0x081c4f68
#define ADDR_SingleAppDataLoader_Run 0x081e40e8
#define ADDR_SleepService_Get 0x08280088
#define ADDR_SleepService_HandleTimer 0x0828049c
#define ADDR_SlideTransition_Construct 0x08139a0c
#define ADDR_SlideshowLCD_ShowPhoto 0x0814bac4
#define ADDR_SlideshowModel_Get 0x080f8764
#define ADDR_SlideshowModel_OpenScreen 0x080f877c
#define ADDR_Slideshow_PickTransition 0x08101e2c
#define ADDR_SmallFormat_Snprintf 0x080e8dc8
#define ADDR_SmallFormat_Vsnprintf 0x08069d64
#define ADDR_SmallFormat_Vsprintf 0x080e8e04
#define ADDR_SmallFormat_Write 0x0806ce58
#define ADDR_SocClock_Configure 0x2200200c
#define ADDR_SocClock_GetMHz 0x0836193c
#define ADDR_SocClock_SetEnabled 0x083617dc
#define ADDR_SocTimer_ClearHandler 0x083646d0
#define ADDR_SocTimer_HandleInterrupt 0x22002608
#define ADDR_SocTimer_ReadCounter_thunk 0x0802d368
#define ADDR_SocTimer_SetHandler 0x0836474c
#define ADDR_SocTimer_SetMilliseconds 0x083645e4
#define ADDR_SocTimer_SetRate 0x08364648
#define ADDR_SocTimer_Start 0x083647c4
#define ADDR_SocTimer_Stop 0x083647f0
#define ADDR_SongArtworkProvider_Create 0x081fed64
#define ADDR_SongArtworkProvider_GetArtworkId 0x081fec20
#define ADDR_SongArtworkProvider_GetCount 0x081feabc
#define ADDR_SongList_BuildAndShowContextualMenu 0x08219478
#define ADDR_SongList_DispatchAction 0x08218b24
#define ADDR_SongList_ViewAlbum 0x08218e00
#define ADDR_SongList_ViewArtist 0x08218f74
#define ADDR_SongRecord_CompareField 0x0803a63c
#define ADDR_SongRecord_CopyStrings 0x0805ff40
#define ADDR_SongRecord_CopyToTrackData 0x0805f80c
#define ADDR_SongRecord_Destroy 0x080bb178
#define ADDR_SongRecord_EnsurePrivateExtension 0x08031450
#define ADDR_SongRecord_FindEntryInList 0x08045d64
#define ADDR_SongRecord_GetAlbumView 0x0804a828
#define ADDR_SongRecord_GetArtistView 0x0804a874
#define ADDR_SongRecord_GetCategoryView 0x0804a8c0
#define ADDR_SongRecord_GetCommentView 0x0804a90c
#define ADDR_SongRecord_GetComposerView 0x0804a958
#define ADDR_SongRecord_GetDisplayArtistView 0x0804aa10
#define ADDR_SongRecord_GetEQView 0x0804aa7c
#define ADDR_SongRecord_GetEpisodeNumberView 0x0804aab4
#define ADDR_SongRecord_GetFullPath 0x0806066c
#define ADDR_SongRecord_GetGenreView 0x0804ab08
#define ADDR_SongRecord_GetGroupingView 0x0804ab54
#define ADDR_SongRecord_GetKindView 0x0804aba0
#define ADDR_SongRecord_GetSeriesNameView 0x0804ac60
#define ADDR_SongRecord_GetTitleView 0x0804abec
#define ADDR_SongRecord_IsInList 0x0804ed9c
#define ADDR_SongRecord_IsValid 0x080605dc
#define ADDR_SongRecord_PostChanged 0x080524e8
#define ADDR_SongRecord_ReadAlbumUtf16 0x0804a814
#define ADDR_SongRecord_ReadArtistUtf16 0x0804a860
#define ADDR_SongRecord_ReadCategoryUtf16 0x0804a8ac
#define ADDR_SongRecord_ReadCommentUtf16 0x0804a8f8
#define ADDR_SongRecord_ReadComposerUtf16 0x0804a944
#define ADDR_SongRecord_ReadEQUtf16 0x0804aa68
#define ADDR_SongRecord_ReadGenreUtf16 0x0804aaf4
#define ADDR_SongRecord_ReadGroupingUtf16 0x0804ab40
#define ADDR_SongRecord_ReadKindUtf16 0x0804ab8c
#define ADDR_SongRecord_ReadTitleUtf16 0x0804abd8
#define ADDR_SongRecord_ReleaseStrings 0x080bfb00
#define ADDR_SongRecord_SetTitle 0x0805cdac
#define ADDR_SongRecord_StorePath 0x080dc4c8
#define ADDR_SongRecord_UpdateDerivedDisplayArtist 0x080d1c20
#define ADDR_SongText_CompareByWeight 0x08060afc
#define ADDR_SongText_CompareUtf16 0x0803a574
#define ADDR_SongText_CompareUtf16WithOptions 0x0803a5b4
#define ADDR_SongText_CompareWeights 0x080ea4c0
#define ADDR_SongText_GetWeight 0x08294540
#define ADDR_Source_LoadDescriptors 0x0817a50c
#define ADDR_SpeakersMenu_Get 0x0812aa40
#define ADDR_SpeakersMenu_HandleEvent 0x0812ac78
#define ADDR_SpeakersMenu_Hide 0x0812aac4
#define ADDR_SpeakersMenu_Show 0x0812ab24
#define ADDR_Speakers_CycleBacklight 0x080f45e4
#define ADDR_Speakers_CycleLargeAlbumArt 0x080f464c
#define ADDR_Speakers_HandleAction 0x080f4420
#define ADDR_SportTimerChosenDispatcher_Activate 0x0821abc4
#define ADDR_SpriteView_CreateFromDescriptor 0x08112d58
#define ADDR_SqliteDatabase_BindInt64 0x0820c018
#define ADDR_SqliteDatabase_Close 0x08134170
#define ADDR_SqliteDatabase_Construct 0x081341ac
#define ADDR_SqliteDatabase_Finalize 0x0820be3c
#define ADDR_SqliteDatabase_Open 0x0813412c
#define ADDR_SqliteDatabase_Prepare 0x0820bde0
#define ADDR_SqliteDatabase_Reset 0x0820bdd8
#define ADDR_SqliteDatabase_Run 0x0820be44
#define ADDR_SqliteVfs_Access 0x0822d5a8
#define ADDR_SqliteVfs_FullPathname 0x0822d1dc
#define ADDR_SqliteVfs_Open 0x0822d244
#define ADDR_Sqlite_BindBlob 0x08385944
#define ADDR_Sqlite_BindDouble 0x0838596c
#define ADDR_Sqlite_BindInt 0x083859b0
#define ADDR_Sqlite_BindInt64 0x083859b8
#define ADDR_Sqlite_BindNull 0x083859fc
#define ADDR_Sqlite_BindParameterCount 0x08385a00
#define ADDR_Sqlite_BindParameterIndex 0x08385a0c
#define ADDR_Sqlite_BindText 0x08385ab0
#define ADDR_Sqlite_BlobBytes 0x08385b90
#define ADDR_Sqlite_BlobClose 0x08385b98
#define ADDR_Sqlite_BlobOpen 0x08385bbc
#define ADDR_Sqlite_BlobRead 0x083860bc
#define ADDR_Sqlite_BlobWrite 0x083860dc
#define ADDR_Sqlite_BusyHandler 0x083860fc
#define ADDR_Sqlite_BusyTimeout 0x08386114
#define ADDR_Sqlite_Changes 0x08386144
#define ADDR_Sqlite_ClearBindings 0x0838614c
#define ADDR_Sqlite_Close 0x08386198
#define ADDR_Sqlite_ColumnBlob 0x083863e4
#define ADDR_Sqlite_ColumnBytes 0x08386408
#define ADDR_Sqlite_ColumnCount 0x08386450
#define ADDR_Sqlite_ColumnDouble 0x0838647c
#define ADDR_Sqlite_ColumnInt 0x083864a8
#define ADDR_Sqlite_ColumnInt64 0x083864cc
#define ADDR_Sqlite_ColumnName 0x083864f8
#define ADDR_Sqlite_ColumnText 0x08386518
#define ADDR_Sqlite_ColumnType 0x08386560
#define ADDR_Sqlite_CreateFunction 0x08386a18
#define ADDR_Sqlite_DbHandle 0x08386b10
#define ADDR_Sqlite_Errcode 0x08386c40
#define ADDR_Sqlite_Errmsg 0x08386c80
#define ADDR_Sqlite_Exec 0x08386d80
#define ADDR_Sqlite_Finalize 0x08387108
#define ADDR_Sqlite_Free 0x08387128
#define ADDR_Sqlite_FreeTable 0x08387168
#define ADDR_Sqlite_GetAutocommit 0x083871a8
#define ADDR_Sqlite_GetTable 0x083871dc
#define ADDR_Sqlite_Interrupt 0x08387504
#define ADDR_Sqlite_LastInsertRowid 0x08387520
#define ADDR_Sqlite_Libversion 0x08387530
#define ADDR_Sqlite_LibversionNumber 0x0838753c
#define ADDR_Sqlite_Malloc 0x08387548
#define ADDR_Sqlite_MemoryHighwater 0x08387658
#define ADDR_Sqlite_MemoryUsed 0x08387688
#define ADDR_Sqlite_Mprintf 0x083876a0
#define ADDR_Sqlite_Open 0x083876bc
#define ADDR_Sqlite_OpenV2 0x0838777c
#define ADDR_Sqlite_Prepare 0x08387800
#define ADDR_Sqlite_PrepareV2 0x0838786c
#define ADDR_Sqlite_ProgressHandler 0x083878a4
#define ADDR_Sqlite_Realloc 0x08387920
#define ADDR_Sqlite_ReleaseMemory 0x08387a40
#define ADDR_Sqlite_Reset 0x08387ad8
#define ADDR_Sqlite_ResultDouble 0x08387b70
#define ADDR_Sqlite_ResultInt 0x08387c34
#define ADDR_Sqlite_ResultInt64 0x08387c44
#define ADDR_Sqlite_ResultNull 0x08387c4c
#define ADDR_Sqlite_ResultText 0x08387c54
#define ADDR_Sqlite_Sleep 0x08387dc0
#define ADDR_Sqlite_Snprintf 0x08387de8
#define ADDR_Sqlite_SoftHeapLimit 0x08387e3c
#define ADDR_Sqlite_Step 0x08387ea4
#define ADDR_Sqlite_Threadsafe 0x08388058
#define ADDR_Sqlite_TotalChanges 0x08388060
#define ADDR_Sqlite_Trace 0x08388068
#define ADDR_Sqlite_UserData 0x0838813c
#define ADDR_Sqlite_ValueInt 0x083881ac
#define ADDR_Sqlite_ValueText 0x083881d0
#define ADDR_Sqlite_ValueType 0x08388204
#define ADDR_Sqlite_VfsFind 0x0838820c
#define ADDR_Sqlite_VfsRegister 0x08388270
#define ADDR_Sqlite_VfsUnregister 0x083882c8
#define ADDR_StarView_Construct 0x0817bac4
#define ADDR_StarView_CreateFromDescriptor 0x081f12fc
#define ADDR_StarView_Draw 0x0817b96c
#define ADDR_StarView_InitOptionsFromDescriptor 0x082677ec
#define ADDR_Startup_CopyImageToRuntimeRegions 0x22004700
#define ADDR_StatusBarLock_GetBitmapProperty 0x0819b7f0
#define ADDR_StopwatchService_AllowDiskMode 0x08152d50
#define ADDR_StopwatchService_ClearAll 0x08152b70
#define ADDR_StopwatchService_DeleteSelected 0x08153340
#define ADDR_StopwatchService_EndCurrent 0x08153cbc
#define ADDR_StopwatchService_Get 0x08153834
#define ADDR_StopwatchService_GetSelectedSession 0x08152f10
#define ADDR_StopwatchService_HandleTimer 0x08152228
#define ADDR_StopwatchService_HasCurrent 0x08152e5c
#define ADDR_StopwatchService_Lap 0x081531dc
#define ADDR_StopwatchService_PrepareSleep 0x08152194
#define ADDR_StopwatchService_Resume 0x08153864
#define ADDR_StopwatchService_Save 0x08063aec
#define ADDR_StopwatchService_SelectSession 0x081538cc
#define ADDR_StopwatchService_StartNew 0x081537bc
#define ADDR_StopwatchService_Stop 0x081534e0
#define ADDR_StopwatchService_SyncFile 0x08153ec0
#define ADDR_StopwatchSession_GetLap 0x081c6d78
#define ADDR_StopwatchSession_Update 0x081c6ee4
#define ADDR_StopwatchSessions_Get 0x081c69c0
#define ADDR_StorageArbiter_Activate 0x0815dde4
#define ADDR_StorageArbiter_Get 0x0807bf3c
#define ADDR_StorageArbiter_Release 0x0815dc58
#define ADDR_StorageArbiter_Request 0x0815dcec
#define ADDR_StorageArbiter_SetOwner 0x0815dc00
#define ADDR_StreamBlockPool_CountFree 0x08202e94
#define ADDR_StreamBlockPool_FreeChain 0x08202c10
#define ADDR_StreamBlockPool_GetBlock 0x08202ddc
#define ADDR_StreamBlockPool_GetNext 0x082029bc
#define ADDR_StreamBlockPool_Take 0x08202cc8
#define ADDR_StreamCacheReadTask_Run 0x080a1318
#define ADDR_StreamCache_RunReadPass 0x081a4f50
#define ADDR_StreamController_FetchFrame 0x08212508
#define ADDR_StreamController_Get 0x08200124
#define ADDR_StreamController_ReleaseFrame 0x08212480
#define ADDR_StreamController_Seek 0x0821233c
#define ADDR_StreamController_SelectTracks 0x0821229c
#define ADDR_StreamEngine_Get 0x081bde60
#define ADDR_StreamEngine_GetStreamInfo 0x082034f4
#define ADDR_StreamEngine_OpenStream 0x081be33c
#define ADDR_StreamEngine_WakeReadTask 0x081bdee8
#define ADDR_StringCacheEntry_IsUsed 0x080a1334
#define ADDR_StringCache_AcquireReadAccess 0x08083330
#define ADDR_StringCache_Compact 0x0809b698
#define ADDR_StringCache_CopyCountedUtf16 0x080b2a90
#define ADDR_StringCache_CopyToken 0x080b39fc
#define ADDR_StringCache_Destroy 0x08093328
#define ADDR_StringCache_FinalizeAll 0x080d799c
#define ADDR_StringCache_GetTokenView 0x08093598
#define ADDR_StringCache_GetTokenViewWithPolicy 0x080cbf60
#define ADDR_StringCache_GetUsedBytes 0x080c75d0
#define ADDR_StringCache_Initialize 0x08092fa8
#define ADDR_StringCache_Insert 0x080bac60
#define ADDR_StringCache_IsValid 0x0809c8e8
#define ADDR_StringCache_PeekTokenView 0x080cc01c
#define ADDR_StringCache_ReadToken 0x080a94ec
#define ADDR_StringCache_ReleaseReadAccess 0x08094920
#define ADDR_StringCache_ReleaseToken 0x080bb0c8
#define ADDR_StringCache_ReplaceCountedUtf16 0x080b39e8
#define ADDR_StringCache_ReplaceToken 0x080aa034
#define ADDR_StringCache_TrimData 0x0806b270
#define ADDR_StringInputStream_Destroy 0x0829e81c
#define ADDR_StringInputStream_Init 0x0829e7b8
#define ADDR_String_CompareCString 0x0838886c
#define ADDR_String_CompareUtf8 0x0826d75c
#define ADDR_String_CompareUtf8IgnoreCase 0x0826ca94
#define ADDR_String_CompareUtf8IgnoreCaseBounded 0x0826caec
#define ADDR_String_ConvertCountedUtf16 0x0803be14
#define ADDR_Surface_CopyRect 0x080e67e0
#define ADDR_Surface_DrawCharacters 0x080e79f4
#define ADDR_Surface_DrawGlyph 0x080697d0
#define ADDR_Surface_DrawLine 0x080dca50
#define ADDR_Surface_DrawSmoothLine 0x080df614
#define ADDR_Surface_DrawUtf8 0x0806c334
#define ADDR_Surface_FillRect 0x08069a5c
#define ADDR_Surface_FillRows 0x080e6384
#define ADDR_SvcVector 0x0802dd14
#define ADDR_SysInfo_BuildExtendedXml 0x08145938
#define ADDR_SysInfo_GenerateExtendedXml 0x08147930
#define ADDR_SysInfo_HandleVpdPage 0x080f2e04
#define ADDR_SysInfo_PopulateDeviceCapabilities 0x081451c8
#define ADDR_SystemEvent_Construct 0x080f8644
#define ADDR_SystemInput_EmitEvent 0x0815c914
#define ADDR_SystemUI_DispatchSystemEvent 0x0810acd0
#define ADDR_SystemUI_HandleEvent 0x0810c160
#define ADDR_SystemUI_HandleHoldChange 0x08108c14
#define ADDR_System_CheckVolumeOrRestart 0x081dc1d0
#define ADDR_System_Create 0x0804d9a8
#define ADDR_System_CreateAndStartConfiguredTasks 0x0805d5f4
#define ADDR_System_PrepareDiskMode 0x0805df34
#define ADDR_System_QueueTone 0x0807c718
#define ADDR_System_ReleaseVolumesForDiskMode 0x08059658
#define ADDR_System_SaveAll 0x080638d8
#define ADDR_TT_Load_Glyph 0x08076658
#define ADDR_TVEpisodes_DispatchAction 0x0822ad5c
#define ADDR_TVOutSlideshowAsk_HandleSelect 0x081dd920
#define ADDR_TVOutSlideshow_Enter 0x08190014
#define ADDR_TVOutSlideshow_FinishFade 0x081901bc
#define ADDR_TVOutSlideshow_Leave 0x081900e0
#define ADDR_TVOutSlideshow_ShowPhoto 0x0818f1a8
#define ADDR_TVOut_ApplyPictureSettings 0x0828416c
#define ADDR_TVOut_ConfigureWindow 0x0815e3d4
#define ADDR_TVOut_DisableFieldInterrupt 0x080bc584
#define ADDR_TVOut_EnableFieldInterrupt 0x080b392c
#define ADDR_TVOut_FitVideo 0x0815e960
#define ADDR_TVOut_Get 0x0815e904
#define ADDR_TVOut_GetWindowPlanes 0x0815ef88
#define ADDR_TVOut_OnFieldInterrupt 0x0808b66c
#define ADDR_TVOut_ResetScaler 0x0815ec94
#define ADDR_TVOut_ResetWindows 0x0815ff2c
#define ADDR_TVOut_SetBackgroundColor 0x0815f3d4
#define ADDR_TVOut_SetConnection 0x0815fce8
#define ADDR_TVOut_SetCopyLevel 0x0815fe40
#define ADDR_TVOut_SetPower 0x0815e7a8
#define ADDR_TVOut_SetScan 0x0815fc5c
#define ADDR_TVOut_SetStandard 0x0815fb9c
#define ADDR_TVOut_SetVideoFit 0x0815f55c
#define ADDR_TVOut_SetWideScreen 0x0815f4cc
#define ADDR_TVOut_SetWindowBlendMode 0x0815f2cc
#define ADDR_TVOut_SetWindowEnable 0x0815e730
#define ADDR_TVOut_SetWindowFormat 0x0815fb04
#define ADDR_TVOut_SetWindowPosition 0x0815f15c
#define ADDR_TVOut_SetWindowPriority 0x0815f1e8
#define ADDR_TVOut_SetWindowRect 0x0815f414
#define ADDR_TVOut_SetWindowSource 0x0815f030
#define ADDR_TVOut_Start 0x0815fe6c
#define ADDR_TVOut_Stop 0x0815ff18
#define ADDR_TVOut_WriteSignalling 0x0806be80
#define ADDR_TaskMessage_PostBegin 0x0803d124
#define ADDR_TaskMessage_PostBeginFlagged 0x0803d188
#define ADDR_TaskMessage_PostBeginIfPowered 0x0803ceb4
#define ADDR_TaskMessage_PostEndAfter 0x0803d064
#define ADDR_TaskMessage_PostKind3 0x0803d000
#define ADDR_TaskMessage_PostKind4 0x0803d0cc
#define ADDR_TaskMessage_PostKind5 0x0803cf18
#define ADDR_TaskMessage_PostKind6 0x0803cf74
#define ADDR_TemplateView_DrawClipped 0x08123fe0
#define ADDR_TemplateView_HandleInput 0x08123ff0
#define ADDR_TemplateView_HandleWheel 0x08123e8c
#define ADDR_TemplateView_ScrollParent 0x08123db4
#define ADDR_TemplateView_SetShown 0x081dfae8
#define ADDR_TextDecoder_Create 0x081d7554
#define ADDR_TextEncoding_Choose 0x080cfe24
#define ADDR_TextEncoding_FromName 0x08268f00
#define ADDR_TextEncoding_GetDefault 0x0813db98
#define ADDR_TextEncoding_GetName 0x08268f50
#define ADDR_TextEncoding_ReadMark 0x0809fa1c
#define ADDR_TextFilter_Read 0x0812adb8
#define ADDR_TextMenuRow_Initialize 0x0820f2c4
#define ADDR_TextSource_Create 0x081c72c4
#define ADDR_TextView_CreateFromDescriptor 0x0817b238
#define ADDR_TextView_Draw 0x08288370
#define ADDR_TextView_DrawString 0x082883f8
#define ADDR_TextView_DrawTextLayout 0x082872f8
#define ADDR_TextView_DrawTextWithColor 0x08287218
#define ADDR_TextView_GetModelText 0x08287d54
#define ADDR_TextView_InitOptionsFromDescriptor 0x08266ef0
#define ADDR_TextView_LoadText 0x082881f8
#define ADDR_TextView_PreloadDateFormatGlyphs 0x0819cf64
#define ADDR_TextView_PreloadGlyphs 0x0817b3c0
#define ADDR_TextView_Refresh 0x08288054
#define ADDR_TextView_SizeToText 0x08287a64
#define ADDR_TextView_UpdateCachedText 0x08287fdc
#define ADDR_Text_CountCharacters 0x080e5228
#define ADDR_Text_DrawLine 0x08259b88
#define ADDR_Text_FitTruncated 0x080846f4
#define ADDR_Text_FitWidth 0x0809cc74
#define ADDR_Text_MeasureCharacters 0x080703b8
#define ADDR_Text_ReadCharacter 0x0806f28c
#define ADDR_ThreadRecord_Destroy 0x080a9e20
#define ADDR_Thread_Create 0x0804b4f4
#define ADDR_Thread_GetCurrentPthread 0x08099044
#define ADDR_Thread_GetCurrentRecord 0x0804b744
#define ADDR_Thread_PriorityForClass 0x080d951c
#define ADDR_Thread_RegisterName 0x08058460
#define ADDR_Thread_SetContext 0x0804ba24
#define ADDR_TimeManager_Arm 0x0806f3ec
#define ADDR_TimeManager_Disarm 0x0806bb18
#define ADDR_TimeManager_FinishExpiry 0x08083420
#define ADDR_TimeManager_Init 0x080b3100
#define ADDR_TimeManager_Run 0x08084884
#define ADDR_TimeManager_Unlink 0x080937fc
#define ADDR_TimeZone_BuildSortedList 0x080f4f10
#define ADDR_TimeZone_FindByCity 0x080f4c8c
#define ADDR_TimeZone_FindSortedRow 0x080f4d44
#define ADDR_TimeZone_FreeSortedList 0x080f5048
#define ADDR_TimeZone_GetCityName 0x080f4be8
#define ADDR_TimeZone_GetOffsetMinutes 0x080f4ed0
#define ADDR_TimeZone_GetSortedRecord 0x080f4cc8
#define ADDR_TimeZone_IsDSTActive 0x080f5080
#define ADDR_TimerEventManager_Run 0x0812170c
#define ADDR_TimerEvent_Init 0x08288a44
#define ADDR_Timer_IsRunning 0x081216d0
#define ADDR_Timer_PostExpiry 0x08121504
#define ADDR_Timer_SetPeriod 0x0812195c
#define ADDR_Timer_Start 0x08121268
#define ADDR_Timer_Stop 0x081219d0
#define ADDR_TitleClock_Construct 0x0819d01c
#define ADDR_TitleClock_GetResource 0x0819ce88
#define ADDR_TitleClock_HandleEvent 0x0819cf94
#define ADDR_TitleClock_ObserveInput 0x0819cdd8
#define ADDR_TitleClock_RefreshTime 0x0819d000
#define ADDR_TitleClock_RestartTitleTimer 0x0819cf48
#define ADDR_TitleClock_SetModel 0x0819cda8
#define ADDR_TitleClock_ShowTime 0x0819cdb4
#define ADDR_TitleClock_ShowTitle 0x0819ce5c
#define ADDR_Tone_AddNote 0x08263244
#define ADDR_Tone_InitFromFile 0x082632c4
#define ADDR_Tone_Play 0x08263210
#define ADDR_TopPlugTask_Run 0x0838a47c
#define ADDR_TrackData_AcquireStringCaches 0x08051370
#define ADDR_TrackData_BuildRecordIndex 0x08092b54
#define ADDR_TrackData_ClearImportIds 0x08061370
#define ADDR_TrackData_ClearTrackIds 0x080613c4
#define ADDR_TrackData_Create 0x0803cd24
#define ADDR_TrackData_CreateFileRecord 0x0805f798
#define ADDR_TrackData_Destroy 0x0803e58c
#define ADDR_TrackData_DestroyStorage 0x080cfaf4
#define ADDR_TrackData_FindRecordByDbid 0x08045e2c
#define ADDR_TrackData_FindRecordByGeniusId 0x08045db8
#define ADDR_TrackData_FindRecordByTrackId 0x08045ea0
#define ADDR_TrackData_FindSongByPath 0x080da1ac
#define ADDR_TrackData_FreeRecordIndex 0x080d7efc
#define ADDR_TrackData_GetRecordIndexByDbid 0x0804a780
#define ADDR_TrackData_HandleListEvent 0x080c140c
#define ADDR_TrackData_InitializeStorage 0x080c77a0
#define ADDR_TrackData_IsValid 0x0805fc08
#define ADDR_TrackData_LinkRecord 0x08074728
#define ADDR_TrackData_NotifyListsChanged 0x0805fb60
#define ADDR_TrackData_ReleaseStringCaches 0x08061284
#define ADDR_TrackData_SetChanged 0x0805ccb0
#define ADDR_TrackLoader_AdvanceToNext 0x081f7cac
#define ADDR_TrackLoader_OpenUpcoming 0x081f7820
#define ADDR_TrackLoader_SelectIndex 0x081f7450
#define ADDR_TrackLoader_StartStream 0x081f7774
#define ADDR_TrainerScreen_Create 0x081d6e58
#define ADDR_TrainerScreen_HandleAction 0x081d6d98
#define ADDR_U32Vector_Append 0x083dd1a0
#define ADDR_U32Vector_Size 0x083ce718
#define ADDR_UART_EnableInterrupts 0x0836481c
#define ADDR_UART_Init 0x08364a2c
#define ADDR_UART_ServiceInterrupts 0x0836485c
#define ADDR_UART_SetClockGate 0x08364abc
#define ADDR_UART_StartAutobaud 0x08364adc
#define ADDR_UART_WaitTransmitterEmpty 0x080d0170
#define ADDR_UART_WriteBytes 0x080b0bc0
#define ADDR_UIEventBinding_Destruct 0x0818d610
#define ADDR_UIEventMap_Assign 0x083b8e00
#define ADDR_UIEventMap_Destruct 0x0829e9e4
#define ADDR_UIEventMap_EraseRange 0x083b890c
#define ADDR_UIEventMap_GetOrInsert 0x083d1ffc
#define ADDR_UIEventMap_InsertUnique 0x083b89ec
#define ADDR_UIEventMap_Merge 0x080d929c
#define ADDR_UIEventMap_ReadStream 0x082a191c
#define ADDR_UITask_Create 0x081391b8
#define ADDR_UITask_Main 0x08139118
#define ADDR_UI_AddFrameClient 0x08289190
#define ADDR_UI_AddWindowMove 0x08178b5c
#define ADDR_UI_AnimateInstanceIn 0x081774c8
#define ADDR_UI_AnimateInstanceOut 0x08177d84
#define ADDR_UI_AnimateListClips 0x08179af0
#define ADDR_UI_AnimateSharedInstance 0x08176b28
#define ADDR_UI_AnimateViewEdge 0x0817736c
#define ADDR_UI_ApplyInstanceResources 0x081781c0
#define ADDR_UI_ApplyLinkedViewResources 0x08179004
#define ADDR_UI_BuildFontGlyphs 0x081af248
#define ADDR_UI_CallFrameClients 0x08289048
#define ADDR_UI_ClearLayoutEventTables 0x081d647c
#define ADDR_UI_CompositeRoots 0x08288cb8
#define ADDR_UI_ConstructLayout 0x081d6adc
#define ADDR_UI_ConstructScreenDefinition 0x0813ca44
#define ADDR_UI_CreateScreenController 0x081d59e0
#define ADDR_UI_CreateTemplateFromResource 0x081df580
#define ADDR_UI_CreateTransitionAnimation 0x081769b8
#define ADDR_UI_DisplayPreparedLayout 0x08174464
#define ADDR_UI_DrawStatsBar 0x08288d04
#define ADDR_UI_EmitControllerEvent 0x0812a150
#define ADDR_UI_FindServiceById 0x081c7d44
#define ADDR_UI_FindTemplateView 0x081af514
#define ADDR_UI_FinishRunningAnimations 0x0817729c
#define ADDR_UI_FinishTransition 0x081798ec
#define ADDR_UI_FlashRow 0x082896f4
#define ADDR_UI_GetCompositorLayer 0x0826dfec
#define ADDR_UI_GetControllerRegistry 0x081d5950
#define ADDR_UI_GetFirstChildList 0x080cda2c
#define ADDR_UI_GetLayoutEventTable 0x081d63e0
#define ADDR_UI_GetLayoutManager 0x081747ec
#define ADDR_UI_GetResourceBank 0x0819579c
#define ADDR_UI_GetResourceService 0x08268d34
#define ADDR_UI_GetRootController 0x081c7dc4
#define ADDR_UI_GetRootOwner 0x0813e204
#define ADDR_UI_GetRootView 0x08113600
#define ADDR_UI_GetScreenState 0x08178660
#define ADDR_UI_GetSelectionModel 0x0817dde4
#define ADDR_UI_HandleSendEventMessage 0x08105e40
#define ADDR_UI_HandleTimerMessage 0x08105a98
#define ADDR_UI_HideInstanceView 0x081749d0
#define ADDR_UI_HoldViewInBackgroundLayer 0x08179dbc
#define ADDR_UI_InitGL 0x08252724
#define ADDR_UI_InitResourceProviders 0x081c7e68
#define ADDR_UI_InitializeEventTimer 0x0810635c
#define ADDR_UI_InitializeViewTemplates 0x081af5b4
#define ADDR_UI_InstanceEnterStyle 0x08179d04
#define ADDR_UI_InstanceLeaveStyle 0x0817a040
#define ADDR_UI_IsListSliding 0x08177334
#define ADDR_UI_LoadLayoutEventTables 0x081d61b0
#define ADDR_UI_LoadLayoutInstances 0x081d64cc
#define ADDR_UI_LoadScreenLayouts 0x0813c91c
#define ADDR_UI_MoveViewToLayer 0x08179684
#define ADDR_UI_PostEventKind 0x081c7bd8
#define ADDR_UI_PostRootEvent 0x081c7bb4
#define ADDR_UI_PostSystemEvent 0x081c7fc8
#define ADDR_UI_PreloadScreenDefinitionGlyphs 0x081af798
#define ADDR_UI_PreloadScreenGlyphs 0x081af324
#define ADDR_UI_ProcessMessage 0x081215d8
#define ADDR_UI_RegisterBuiltinViewFactories 0x081d7110
#define ADDR_UI_RegisterControllerFactories 0x081d5ac8
#define ADDR_UI_RegisterMessageHandlers 0x08105f24
#define ADDR_UI_RegisterService 0x081c7fb8
#define ADDR_UI_RegisterViewFactory 0x081d70d8
#define ADDR_UI_RemoveFrameClient 0x082892e0
#define ADDR_UI_RemovePendingAnimation 0x081743a0
#define ADDR_UI_ResolveTemplateView 0x0817481c
#define ADDR_UI_RestoreScreenState 0x08174878
#define ADDR_UI_RunAnimationEndAction 0x08179abc
#define ADDR_UI_RunMessageLoop 0x08288a94
#define ADDR_UI_SaveScreenState 0x0817a17c
#define ADDR_UI_SendEventKind 0x081c7938
#define ADDR_UI_SendSystemEvent 0x081c7d18
#define ADDR_UI_SetResourceBank 0x081957c0
#define ADDR_UI_SetRootEventHandler 0x081c7e40
#define ADDR_UI_SetScreenState 0x08176af8
#define ADDR_UI_SetScreenStateIndex 0x08179338
#define ADDR_UI_SetSlideMemoryWindow 0x08174ba8
#define ADDR_UI_ShowContextMenuItems 0x08129d78
#define ADDR_UI_ShowInstanceView 0x08174abc
#define ADDR_UI_SlideChildrenIn 0x08178c80
#define ADDR_UI_SlideChildrenOut 0x08179380
#define ADDR_UI_SlideLayerFromPane 0x081790ec
#define ADDR_UI_SlideLayerIn 0x081786c8
#define ADDR_UI_SlideLayerOut 0x08178924
#define ADDR_UI_SlideScreens 0x081766c8
#define ADDR_UI_SlideStatusBarChildren 0x08178e2c
#define ADDR_UI_SlideStatusBarChildrenOut 0x081794fc
#define ADDR_UI_StartPendingAnimations 0x081788ac
#define ADDR_UI_TransitionToLayout 0x0817518c
#define ADDR_UIntPointerMap_GetOrInsert 0x083d25fc
#define ADDR_USBAudioStream_Activate 0x080fa508
#define ADDR_USBAudioStream_FillPackets 0x080f9ec0
#define ADDR_USBAudioStream_HandleControlWrite 0x080fa414
#define ADDR_USBAudioStream_HandleSetInterface 0x080fa308
#define ADDR_USBAudioStream_Start 0x080fa144
#define ADDR_USBAudioStream_Stop 0x080fa100
#define ADDR_USBAudioTask_Run 0x080fa060
#define ADDR_USBController_AbortTransfer 0x080fc5d8
#define ADDR_USBController_ApplyTestMode 0x080fd1c0
#define ADDR_USBController_AreBothLinesHigh 0x080fc5bc
#define ADDR_USBController_ArmSetup 0x080e4d74
#define ADDR_USBController_ConfigureEndpoint 0x080fc3cc
#define ADDR_USBController_ConfigureFifos 0x080fd810
#define ADDR_USBController_DeactivateEndpoint 0x080fc8e0
#define ADDR_USBController_DisconnectAndReset 0x080fd694
#define ADDR_USBController_FlushTxFifo 0x080e9b98
#define ADDR_USBController_GetFrameNumber 0x0807dc70
#define ADDR_USBController_HandleInterrupt 0x08076854
#define ADDR_USBController_Init 0x080fd984
#define ADDR_USBController_IsEndpointStalled 0x080fc544
#define ADDR_USBController_IsHighSpeed 0x080fd0e4
#define ADDR_USBController_IsSessionValid 0x080fcb7c
#define ADDR_USBController_IsSuspended 0x080fc8d0
#define ADDR_USBController_PickTxFifo 0x080fd5e4
#define ADDR_USBController_QueueIsoPackets 0x080fc76c
#define ADDR_USBController_ReadHardwareConfig 0x0817e574
#define ADDR_USBController_RequestTestMode 0x080fd0d8
#define ADDR_USBController_ResetCore 0x080fd4f8
#define ADDR_USBController_ResetDataToggles 0x080fcba8
#define ADDR_USBController_SetAddress 0x080fc398
#define ADDR_USBController_SetEndpointStall 0x080fd7b0
#define ADDR_USBController_Shutdown 0x080fd460
#define ADDR_USBController_Start 0x080fd3b4
#define ADDR_USBController_StartNextIsoPacket 0x0809c910
#define ADDR_USBController_StartPhyClock 0x080b081c
#define ADDR_USBController_StartTransfer 0x080fcd08
#define ADDR_USBController_StopInEndpoint 0x080a3a94
#define ADDR_USBController_StopPhyClock 0x080a6d10
#define ADDR_USBController_TakeCompletion 0x080fd200
#define ADDR_USBController_TakeReset 0x080fd1a4
#define ADDR_USBController_TakeSetupPacket 0x080fc930
#define ADDR_USBController_WaitEvent 0x080fca48
#define ADDR_USBDeviceTask_Create 0x0813e644
#define ADDR_USBDeviceTask_IsPowered 0x0813e558
#define ADDR_USBDeviceTask_RequestStop 0x0813e578
#define ADDR_USBDeviceTask_Run 0x0813e598
#define ADDR_USBDeviceTask_SetState 0x0813e524
#define ADDR_USBDeviceTask_Start 0x0813e590
#define ADDR_USBHIDTransport_SendFramedBytes 0x082a16a0
#define ADDR_USBHID_Activate 0x081d79dc
#define ADDR_USBHID_CheckLinkControl 0x081d7814
#define ADDR_USBHID_Deactivate 0x081d796c
#define ADDR_USBHID_FreeBuffers 0x081d7704
#define ADDR_USBHID_HandleControlWrite 0x081d7944
#define ADDR_USBHID_Init 0x081d7cbc
#define ADDR_USBHID_ReceiveReport 0x081d7660
#define ADDR_USBHID_ResumeReceive 0x081d7898
#define ADDR_USBHID_SendFramedBytes 0x081d7b4c
#define ADDR_USBMSC_Activate 0x081564c8
#define ADDR_USBMSC_Deactivate 0x08156494
#define ADDR_USBMSC_ProcessCommandBlockWrapper 0x08156174
#define ADDR_USBMSC_Receive 0x081566c0
#define ADDR_USBMSC_Run 0x081565f4
#define ADDR_USBMSC_Send 0x08156710
#define ADDR_USBPhy_IsSessionValid 0x08364b98
#define ADDR_USBPhy_PowerDown 0x08364ba8
#define ADDR_USBPhy_PowerUp 0x08364bdc
#define ADDR_USBPhy_ResetAndTune 0x08087580
#define ADDR_USBPhy_SetMode 0x08364b4c
#define ADDR_USBReportMap_FindInReport 0x0815b7b4
#define ADDR_USBReportMap_GetLargestReport 0x0815b758
#define ADDR_USBReportMap_SetSpeed 0x0815b82c
#define ADDR_USBRoleClient_Init 0x0826e378
#define ADDR_USBRoleManager_Enter 0x08156920
#define ADDR_USBRoleManager_Get 0x0804afd4
#define ADDR_USBRoleManager_GetRole 0x081569bc
#define ADDR_USBRoleManager_Init 0x08156b90
#define ADDR_USBRoleManager_Leave 0x081568ec
#define ADDR_USBRoleManager_Register 0x08156b5c
#define ADDR_USBRoleManager_Run 0x08060b60
#define ADDR_USB_AbortEndpoint 0x08289bf0
#define ADDR_USB_ActivateInterfaces 0x0828b5d8
#define ADDR_USB_AdvanceIsoQueue 0x0828a304
#define ADDR_USB_ApplyConfiguration 0x0828a4dc
#define ADDR_USB_BuildConfigurationDescriptor 0x0828ae0c
#define ADDR_USB_ConfigureEndpoint 0x0828a1cc
#define ADDR_USB_ContinueControlWrite 0x0828acd4
#define ADDR_USB_DeactivateConfiguration 0x0828b4a0
#define ADDR_USB_DispatchClassRead 0x082899e8
#define ADDR_USB_DispatchControlRead 0x0828a7d4
#define ADDR_USB_DispatchNoDataRequest 0x0828a780
#define ADDR_USB_EnableEndpoint 0x08289d28
#define ADDR_USB_FindEndpointSlot 0x08289a54
#define ADDR_USB_FindInterface 0x0828abb4
#define ADDR_USB_FindInterfaceByEndpoint 0x0828aabc
#define ADDR_USB_GetControlWriteBuffer 0x0828a8f8
#define ADDR_USB_HandleAppleVendorCommand 0x0828a054
#define ADDR_USB_HandleBusReset 0x0828b458
#define ADDR_USB_HandleGetDescriptor 0x0828abf0
#define ADDR_USB_HandleResume 0x0828b53c
#define ADDR_USB_HandleSetConfiguration 0x0828adac
#define ADDR_USB_HandleSetupPacket 0x0828a404
#define ADDR_USB_HandleStandardDeviceRead 0x08289bac
#define ADDR_USB_HandleSuspend 0x0828b72c
#define ADDR_USB_HandleVendorDeviceRead 0x0828a27c
#define ADDR_USB_InitDevice 0x0828b8e0
#define ADDR_USB_IsAccessoryMode 0x0813e560
#define ADDR_USB_QueueIsoPackets 0x0828b7b4
#define ADDR_USB_ReadLineState 0x080d08c4
#define ADDR_USB_ReleaseEndpoint 0x08289d90
#define ADDR_USB_RequestStop 0x0828b330
#define ADDR_USB_RunDeviceLoop 0x0828afd8
#define ADDR_USB_SelectConfigurationOrder 0x0828b668
#define ADDR_USB_SetClocks 0x080bd9a0
#define ADDR_USB_SetEndpointStall 0x082899a8
#define ADDR_USB_SetHostCurrent 0x08289ca8
#define ADDR_USB_StartControlTransfer 0x0828a3b4
#define ADDR_USB_SubmitInTransfer 0x0828b390
#define ADDR_USB_SubmitOutTransfer 0x0828b300
#define ADDR_USB_SubmitTransfer 0x08289dec
#define ADDR_USB_WaitTransfer 0x0828ab6c
#define ADDR_UndefinedVector 0x0802dcfc
#define ADDR_Unicode_ComposeCounted 0x081066a8
#define ADDR_Unicode_ComposePair 0x080884d0
#define ADDR_Unicode_ComposeUtf16 0x0803afa8
#define ADDR_Unicode_ToUpperLatin1 0x0826d9b4
#define ADDR_UsbPower_DetectCharger 0x080c8eac
#define ADDR_UsbPower_GetCurrentLevel 0x080c1b1c
#define ADDR_UsbPower_ReduceForSleep 0x080817e0
#define ADDR_UsbPower_RestoreAfterSleep 0x0807b440
#define ADDR_UsbPower_SetCurrentLevel 0x080c1b44
#define ADDR_Utf16Array_Append 0x083955c0
#define ADDR_Utf16Array_GetData 0x083cce08
#define ADDR_Utf16Array_Init 0x083955d8
#define ADDR_Utf8_CopyBounded 0x0826c6f8
#define ADDR_Utf8_CountCharacters 0x0826dad8
#define ADDR_Utf8_FromUtf16 0x0826d154
#define ADDR_Utf8_GetCharacterBytes 0x0826cd78
#define ADDR_Utf8_IsValid 0x0826d614
#define ADDR_Utf8_IsValidBytes 0x0826c9e4
#define ADDR_Utf8_ReadNext 0x0826cc0c
#define ADDR_Utf8_ReadPrevious 0x0826cc80
#define ADDR_Utf8_ToUtf16Bounded 0x0826d1f4
#define ADDR_Utf8_Write 0x0826c8c4
#define ADDR_VideoCodec_Reset 0x08074764
#define ADDR_VideoCodec_StartUnit 0x08083358
#define ADDR_VideoHeap_Allocate 0x0826610c
#define ADDR_VideoHeap_Create 0x08265fe4
#define ADDR_VideoHeap_Destruct 0x08266170
#define ADDR_VideoHeap_Free 0x082a1740
#define ADDR_VideoPicturePool_Construct 0x081cbbb8
#define ADDR_VideoPicturePool_Destruct 0x081cbcec
#define ADDR_VideoPicturePool_Return 0x081cbae4
#define ADDR_VideoPicturePool_Take 0x081cbb44
#define ADDR_VideoPicture_AddReference 0x08113cf4
#define ADDR_VideoPicture_Construct 0x08113d90
#define ADDR_VideoPicture_Release 0x08113d1c
#define ADDR_VideoPlaylistsController_Activate 0x0822d700
#define ADDR_VideoSession_Close 0x081b1730
#define ADDR_VideoSession_Construct 0x081b17d4
#define ADDR_VideoSession_GetPictureInfo 0x081b1278
#define ADDR_VideoSession_Open 0x081b13e0
#define ADDR_VideoSession_Start 0x081b1338
#define ADDR_VideoSession_Stop 0x081b1690
#define ADDR_VideosMenu_DispatchAction 0x0822a780
#define ADDR_VideosMenu_InitController 0x0822a8ec
#define ADDR_View_ApplyPropertyBindings 0x08175b7c
#define ADDR_View_AttachWindow 0x0813c2a0
#define ADDR_View_BindGraphicsContext 0x08264bdc
#define ADDR_View_BindGraphicsContextToBounds 0x082654e8
#define ADDR_View_CenterInParent 0x08263334
#define ADDR_View_Construct 0x08265bf8
#define ADDR_View_CreateWindow 0x08264524
#define ADDR_View_DecodeEdgeConstraint 0x0826797c
#define ADDR_View_DeleteWindow 0x08264774
#define ADDR_View_DetachWindow 0x0813c2d4
#define ADDR_View_Draw 0x0826576c
#define ADDR_View_DrawBackgroundAndBorder 0x08263530
#define ADDR_View_DrawClipped 0x08265388
#define ADDR_View_DrawFrame 0x082642c0
#define ADDR_View_FindViewById 0x08292580
#define ADDR_View_GetFrameWidth 0x08298e78
#define ADDR_View_GetLocalBounds 0x08298f04
#define ADDR_View_GetLocalContentRect 0x08299014
#define ADDR_View_GetWindow 0x08299080
#define ADDR_View_GetWindowBounds 0x08298fe8
#define ADDR_View_HandleModelNotification 0x08265a2c
#define ADDR_View_HeightFollowsContent 0x08298f6c
#define ADDR_View_InitOptionsFromDescriptor 0x0829b090
#define ADDR_View_InvalidateBounds 0x08264ccc
#define ADDR_View_InvalidateBounds_direct 0x08265628
#define ADDR_View_InvalidateRect 0x082655a0
#define ADDR_View_IsVisible 0x082990d8
#define ADDR_View_Offset 0x082656fc
#define ADDR_View_OffsetBounds 0x08263eec
#define ADDR_View_OffsetChildren 0x0814d208
#define ADDR_View_Reload 0x08264f4c
#define ADDR_View_ReloadTree 0x0814d8f4
#define ADDR_View_RequestLayout 0x082644c4
#define ADDR_View_ResolveBounds 0x08264f9c
#define ADDR_View_ScrollBy 0x0814cd44
#define ADDR_View_ScrollChildren 0x0814d40c
#define ADDR_View_SetBounds 0x08265b30
#define ADDR_View_SetEdgeConstraints 0x082641dc
#define ADDR_View_SetEnabled 0x08265630
#define ADDR_View_SetHeight 0x08264208
#define ADDR_View_SetModel 0x08265914
#define ADDR_View_SetShown 0x08265428
#define ADDR_View_SetWidth 0x08264074
#define ADDR_View_UpdatePendingBounds 0x08263f98
#define ADDR_View_WidthFollowsContent 0x08298f2c
#define ADDR_VoiceDictionary_Create 0x081418bc
#define ADDR_VoiceDictionary_GetPhrase 0x08141c04
#define ADDR_VoiceDictionary_LoadClip 0x0814198c
#define ADDR_VoiceDictionary_LoadNextClip 0x081414a8
#define ADDR_VoiceDictionary_ReadClip 0x08141a54
#define ADDR_VoiceDictionary_Release 0x08141724
#define ADDR_VoiceMemosController_HandleAction 0x0811b518
#define ADDR_VoiceMemosController_HandleEvent 0x08398628
#define ADDR_VoiceMemosController_StartOnShown 0x0811b7dc
#define ADDR_VoiceMemosMainMenu_HandleAction 0x081ddb00
#define ADDR_VoiceMemosMainMenu_StartRecording 0x081dda7c
#define ADDR_VoiceMemosMenu_HandleAction 0x08190b3c
#define ADDR_VoiceMemosMenu_Resume 0x08190c78
#define ADDR_VoiceMemosMenu_ResumeNow 0x08190dfc
#define ADDR_VoiceMemos_AddRecording 0x08030fc8
#define ADDR_VoiceMemos_DiscardRecording 0x08198a40
#define ADDR_VoiceMemos_FinishRecording 0x0819965c
#define ADDR_VoiceMemos_Get 0x08155688
#define ADDR_VoiceMemos_GetRecordingCount 0x08198b64
#define ADDR_VoiceMemos_GetState 0x081998c0
#define ADDR_VoiceMemos_HasMicrophone 0x08199bfc
#define ADDR_VoiceMemos_PrepareRecording 0x081993f4
#define ADDR_VoiceMemos_RefreshElapsed 0x0819a1c0
#define ADDR_VoiceMemos_ResetElapsed 0x08199fb0
#define ADDR_VoiceMemos_ToggleQuality 0x0819a088
#define ADDR_VoiceMemos_ToggleRecording 0x08199a30
#define ADDR_VoicePromptPlayer_AddClip 0x081fd26c
#define ADDR_VoicePromptPlayer_Destroy 0x081fd728
#define ADDR_VoicePromptPlayer_Play 0x081fd484
#define ADDR_VoicePromptPlayer_ReportEnd 0x081fd23c
#define ADDR_VoicePromptPlayer_Stop 0x081fd078
#define ADDR_VoicePrompts_Get 0x081f1c28
#define ADDR_VoicePrompts_GetFolder 0x081f1504
#define ADDR_VoicePrompts_GetTypeName 0x081f1720
#define ADDR_VoicePrompts_HandleEvent 0x081f1c38
#define ADDR_VoicePrompts_LoadVoice 0x081f1c7c
#define ADDR_VoicePrompts_PlayRequest 0x081f1738
#define ADDR_VoicePrompts_Post 0x081f1520
#define ADDR_VoicePrompts_Start 0x081f1b20
#define ADDR_Voice_PauseRecording 0x081a6518
#define ADDR_Voice_ResumeRecording 0x081a65d4
#define ADDR_Voice_StartRecording 0x081a6540
#define ADDR_Voice_StopRecording 0x081a6500
#define ADDR_VolumeAccess_Destroy 0x081fcf88
#define ADDR_VolumeAccess_Init 0x081fcf5c
#define ADDR_VolumeLimitLockScreen_HandleSelect 0x082049d8
#define ADDR_VolumePolicy_AcknowledgeWarning 0x08155aa4
#define ADDR_VolumePolicy_ClearWarningAcknowledgment 0x08155ab4
#define ADDR_VolumePolicy_GetWarningThreshold 0x08155ac8
#define ADDR_VolumePolicy_IsWarningAcknowledged 0x08155a88
#define ADDR_VolumePolicy_Save 0x0815594c
#define ADDR_VolumePolicy_SaveWarning 0x08155ba4
#define ADDR_Volume_Apply 0x08155d00
#define ADDR_Volume_Construct 0x08155e18
#define ADDR_Volume_Get 0x081557d0
#define ADDR_Volume_GetDefaultLimit 0x08155ad0
#define ADDR_Volume_GetLimit 0x0815584c
#define ADDR_Volume_GetRegionalCeiling 0x081558c0
#define ADDR_Volume_LoadPreferences 0x0815590c
#define ADDR_Volume_SetLimit 0x08155854
#define ADDR_WAVParser_BytesToMs 0x0828c2e8
#define ADDR_WAVParser_Close 0x0828c2a4
#define ADDR_WAVParser_Construct 0x0828c33c
#define ADDR_WAVParser_Delete 0x0828c3a8
#define ADDR_WAVParser_Destroy 0x0828c3c0
#define ADDR_WAVParser_GetInfo 0x0828bbac
#define ADDR_WAVParser_Open 0x0828c214
#define ADDR_WAVParser_ParseHeader 0x0828be90
#define ADDR_WAVParser_ReadChunks 0x0828ba94
#define ADDR_WAVParser_ReadSamples 0x0828bc00
#define ADDR_WAVParser_SeekToTime 0x0828bdb8
#define ADDR_WakeAlarm_Clear 0x080393fc
#define ADDR_WakeAlarm_FindEarliest 0x080bfbf4
#define ADDR_WakeAlarm_IsDue 0x08039b6c
#define ADDR_WakeAlarm_ProgramEarliest 0x080d6eec
#define ADDR_WakeAlarm_ResetSlots 0x0804d658
#define ADDR_WakeAlarm_Set 0x0805aeb8
#define ADDR_WakeAlarm_SetSleepTimeout 0x0805d654
#define ADDR_WakeAlarm_SetSlot 0x0805c668
#define ADDR_WavWriter_Close 0x081571a8
#define ADDR_WavWriter_Construct 0x081572e8
#define ADDR_WavWriter_Open 0x08156ddc
#define ADDR_WavWriter_UpdateHeader 0x08157088
#define ADDR_WavWriter_Write 0x081571e0
#define ADDR_WheelAccumulator_AccumulateMotion 0x081b0d4c
#define ADDR_WheelAccumulator_ConsumeMotion 0x081b0e4c
#define ADDR_WheelAccumulator_Init 0x081b0efc
#define ADDR_WheelAccumulator_IsFastTurn 0x081b0e9c
#define ADDR_WheelAccumulator_IsSlowTurn 0x081b0ebc
#define ADDR_WheelAccumulator_Reset 0x081b0e7c
#define ADDR_WheelAccumulator_SetMaxMultiplier 0x081b0d38
#define ADDR_WheelAccumulator_SetThreshold 0x081b0d40
#define ADDR_WheelEvent_DecodeMotion 0x08289490
#define ADDR_WheelEvent_GetSpeed 0x082894e8
#define ADDR_WheelEvent_IsTouched 0x08289478
#define ADDR_WheelInput_QuantizeMotion 0x08289794
#define ADDR_WheelSpeed_GetMean 0x080b2ac4
#define ADDR_WheelSpeed_RecordStep 0x0807c964
#define ADDR_Wheel_DispatchButtonChanges 0x0807443c
#define ADDR_Wheel_HandleInterrupt 0x0805f688
#define ADDR_Wheel_InitController 0x0806dc3c
#define ADDR_Wheel_Query 0x08364318
#define ADDR_Wheel_ReadButtons 0x083643a8
#define ADDR_Wheel_RunTask 0x0805f738
#define ADDR_Wheel_SendCommand 0x083644dc
#define ADDR_Wheel_SetPowerState 0x08364564
#define ADDR_WindowManager_DrawDebugText 0x0813e224
#define ADDR_WindowManager_Init 0x0813e10c
#define ADDR_WindowManager_PrintDebugText 0x0806fa24
#define ADDR_WindowManager_RouteMessage 0x0813e460
#define ADDR_WindowManager_Run 0x0813e354
#define ADDR_WindowManager_SetDebugText 0x0813e1b4
#define ADDR_Window_ApplyDisplayLayer 0x08283b08
#define ADDR_Window_AttachToLayer 0x082836c4
#define ADDR_Window_Construct 0x08284dcc
#define ADDR_Window_ConstructForBitmap 0x08284bcc
#define ADDR_Window_ConstructWithBitmap 0x082849cc
#define ADDR_Window_CreateBackBitmap 0x08283644
#define ADDR_Window_CreateBitmap 0x082830f8
#define ADDR_Window_CreateBitmapSurface 0x08283e50
#define ADDR_Window_Destroy 0x08284fa8
#define ADDR_Window_InvalidateRect 0x082843ac
#define ADDR_Window_Present 0x08284508
#define ADDR_Window_Redraw 0x08284240
#define ADDR_Window_RedrawAndHold 0x08283204
#define ADDR_Window_SetHidden 0x08284798
#define ADDR_Window_SetOrigin 0x08282ff8
#define ADDR_Window_SwapBuffers 0x0828307c
#define ADDR_Window_TakeDirtyRect 0x08282f70
#define ADDR_WipeTransition_Construct 0x08113af4
#define ADDR_WordArray_Destroy 0x08268724
#define ADDR_WordArray_Init 0x082686e4
#define ADDR_WordArray_InitCopy 0x08268690
#define ADDR_Word_BitLength 0x08035604
#define ADDR_WorldClockArray_Get 0x083cd540
#define ADDR_WorldClockService_Add 0x0827b4cc
#define ADDR_WorldClockService_Get 0x0827b824
#define ADDR_WorldClockService_GetSelectedIndex 0x0827bb58
#define ADDR_WorldClockService_PushTriggeredAlarm 0x0827b5ac
#define ADDR_WorldClockService_Remove 0x0827b538
#define ADDR_WorldClockService_SaveChanges 0x0827b624
#define ADDR_WorldClockService_Select 0x0827b5a4
#define ADDR_WorldClockService_SetPreviewZone 0x0827b878
#define ADDR_WorldClockService_SetSelectedZone 0x0827bee0
#define ADDR_WorldClockService_SyncFile 0x0827c100
#define ADDR_WorldClock_Init 0x08113c94
#define ADDR_WorldClock_IsDSTActive 0x08113b50
#define ADDR_WorldClock_SetZone 0x08113b68
#define ADDR_XmlDocument_LoadFile 0x08252b5c
#define ADDR_XmlFileStream_Construct 0x08181860
#define ADDR_XmlFileStream_Open 0x081816d8
#define ADDR_XmlNode_Construct 0x082530dc
#define ADDR_XmlNode_Destroy 0x0825311c
#define ADDR_XmlNode_GetChildCount 0x082985d4
#define ADDR_Yuv420_Scale 0x08084c00
#define ADDR_Yuv420_ToBgra8888 0x080dafe8
#define ADDR_Yuv420_ToRgb565 0x080d97a0
#define ADDR_Zlib_Adler32 0x082a99bc
#define ADDR_Zlib_Crc32 0x082bbbf4
#define ADDR_Zlib_Inflate 0x082cb8bc
#define ADDR_Zlib_InflateEnd 0x082cceb8
#define ADDR_Zlib_InflateInit 0x082ccff8
#define ADDR_Zlib_InflateInit2 0x082ccf04
#define ADDR_Zlib_InflateReset 0x082cd008
#define ADDR_eglBindTexImage 0x082c17a8
#define ADDR_eglChooseConfig 0x082c17b0
#define ADDR_eglCopyBuffers 0x082c17c4
#define ADDR_eglCreateContext 0x082c17e8
#define ADDR_eglCreatePbufferSurface 0x082c1808
#define ADDR_eglCreatePixmapSurface 0x082c1850
#define ADDR_eglCreateWindowSurface 0x082c18f4
#define ADDR_eglDestroyContext 0x082c1998
#define ADDR_eglDestroySurface 0x082c19ac
#define ADDR_eglGetConfigAttrib 0x082c19c0
#define ADDR_eglGetConfigs 0x082c19e0
#define ADDR_eglGetCurrentContext 0x082c19f0
#define ADDR_eglGetCurrentDisplay 0x082c19f4
#define ADDR_eglGetCurrentSurface 0x082c19fc
#define ADDR_eglGetDisplay 0x082c1a38
#define ADDR_eglGetError 0x082c1a3c
#define ADDR_eglInitialize 0x082c1a4c
#define ADDR_eglMakeCurrent 0x082c1a6c
#define ADDR_eglQueryContext 0x082c1aac
#define ADDR_eglQueryString 0x082c1ad0
#define ADDR_eglQuerySurface 0x082c1b4c
#define ADDR_eglReleaseTexImage 0x082c1b6c
#define ADDR_eglSaveSurfaceHM 0x0808fa08
#define ADDR_eglSurfaceAttrib 0x082c1b78
#define ADDR_eglSwapBuffers 0x082c1b80
#define ADDR_eglSwapInterval 0x082c1ba0
#define ADDR_eglTerminate 0x082c1ba8
#define ADDR_eglWaitGL 0x082c1bb0
#define ADDR_eglWaitNative 0x082c1bb8
#define ADDR_ft_input_stream_new 0x0804436c
#define ADDR_ft_mem_free 0x082c651c
#define ADDR_ft_mem_qalloc 0x082c652c
#define ADDR_ft_smooth_init 0x0807dc40
#define ADDR_ft_smooth_render 0x0808fbc4
#define ADDR_ft_smooth_render_generic 0x080c9530
#define ADDR_glActiveTexture 0x082c767c
#define ADDR_glAlphaFunc 0x082c769c
#define ADDR_glAlphaFuncx 0x082c76c4
#define ADDR_glBindBuffer 0x082c76ec
#define ADDR_glBindTexture 0x082c7714
#define ADDR_glBlendFunc 0x082c773c
#define ADDR_glBufferData 0x082c7764
#define ADDR_glBufferSubData 0x082c7798
#define ADDR_glClear 0x082c77cc
#define ADDR_glClearColor 0x082c77ec
#define ADDR_glClearColorx 0x082c7820
#define ADDR_glClearDepthf 0x082c7854
#define ADDR_glClearDepthx 0x082c7874
#define ADDR_glClearStencil 0x082c7894
#define ADDR_glClientActiveTexture 0x082c78b4
#define ADDR_glClipPlanef 0x082c78d4
#define ADDR_glClipPlanex 0x082c78fc
#define ADDR_glColor4f 0x082c7924
#define ADDR_glColor4x 0x082c7958
#define ADDR_glColorMask 0x082c798c
#define ADDR_glColorPointer 0x082c79c0
#define ADDR_glCompressedTexImage2D 0x082c79f4
#define ADDR_glCompressedTexSubImage2D 0x082c7a40
#define ADDR_glCopyTexImage2D 0x082c7a88
#define ADDR_glCopyTexSubImage2D 0x082c7ad4
#define ADDR_glCullFace 0x082c7b20
#define ADDR_glDeleteBuffers 0x082c7b40
#define ADDR_glDeleteTextures 0x082c7b68
#define ADDR_glDepthFunc 0x082c7b90
#define ADDR_glDepthMask 0x082c7bb0
#define ADDR_glDepthRangef 0x082c7bd0
#define ADDR_glDepthRangex 0x082c7bf8
#define ADDR_glDisable 0x082c7c20
#define ADDR_glDisableClientState 0x082c7c40
#define ADDR_glDrawArrays 0x082c7c60
#define ADDR_glDrawElements 0x082c7c90
#define ADDR_glEnable 0x082c7cc4
#define ADDR_glEnableClientState 0x082c7ce4
#define ADDR_glFinish 0x082c7d04
#define ADDR_glFlush 0x082c7d1c
#define ADDR_glFogf 0x082c7d34
#define ADDR_glFogfv 0x082c7d5c
#define ADDR_glFogx 0x082c7d84
#define ADDR_glFogxv 0x082c7dac
#define ADDR_glFrontFace 0x082c7dd4
#define ADDR_glFrustumf 0x082c7df4
#define ADDR_glFrustumx 0x082c7e30
#define ADDR_glGenBuffers 0x082c7e6c
#define ADDR_glGenTextures 0x082c7e94
#define ADDR_glGetBooleanv 0x082c7ebc
#define ADDR_glGetBufferParameteriv 0x082c7ee4
#define ADDR_glGetClipPlanef 0x082c7f34
#define ADDR_glGetClipPlanex 0x082c7f5c
#define ADDR_glGetError 0x082c7f84
#define ADDR_glGetFixedv 0x082c7f9c
#define ADDR_glGetFloatv 0x082c7fc4
#define ADDR_glGetIntegerv 0x082c7fec
#define ADDR_glGetLightfv 0x082c8014
#define ADDR_glGetLightxv 0x082c8044
#define ADDR_glGetMaterialfv 0x082c8074
#define ADDR_glGetMaterialxv 0x082c80a4
#define ADDR_glGetPointerv 0x082c80d4
#define ADDR_glGetString 0x082c80fc
#define ADDR_glGetTexEnvfv 0x082c811c
#define ADDR_glGetTexEnviv 0x082c814c
#define ADDR_glGetTexEnvxv 0x082c817c
#define ADDR_glGetTexParameterfv 0x082c81ac
#define ADDR_glGetTexParameteriv 0x082c81dc
#define ADDR_glGetTexParameterxv 0x082c820c
#define ADDR_glHint 0x082c823c
#define ADDR_glIsBuffer 0x082c8264
#define ADDR_glIsEnabled 0x082c8284
#define ADDR_glIsTexture 0x082c82a4
#define ADDR_glLightModelf 0x082c82c4
#define ADDR_glLightModelfv 0x082c82ec
#define ADDR_glLightModelx 0x082c8314
#define ADDR_glLightModelxv 0x082c833c
#define ADDR_glLightf 0x082c8364
#define ADDR_glLightfv 0x082c8394
#define ADDR_glLightx 0x082c83c4
#define ADDR_glLightxv 0x082c83f4
#define ADDR_glLineWidth 0x082c8424
#define ADDR_glLineWidthx 0x082c8444
#define ADDR_glLoadIdentity 0x082c8464
#define ADDR_glLoadMatrixf 0x082c847c
#define ADDR_glLoadMatrixx 0x082c849c
#define ADDR_glLogicOp 0x082c84bc
#define ADDR_glMaterialf 0x082c84dc
#define ADDR_glMaterialfv 0x082c850c
#define ADDR_glMaterialx 0x082c853c
#define ADDR_glMaterialxv 0x082c856c
#define ADDR_glMatrixMode 0x082c859c
#define ADDR_glMultMatrixf 0x082c85bc
#define ADDR_glMultMatrixx 0x082c85dc
#define ADDR_glMultiTexCoord4f 0x082c85fc
#define ADDR_glMultiTexCoord4x 0x082c8638
#define ADDR_glNormal3f 0x082c8674
#define ADDR_glNormal3x 0x082c86a4
#define ADDR_glNormalPointer 0x082c86d4
#define ADDR_glOrthof 0x082c8704
#define ADDR_glOrthox 0x082c8740
#define ADDR_glPixelStorei 0x082c877c
#define ADDR_glPointParameterf 0x082c87a4
#define ADDR_glPointParameterfv 0x082c87cc
#define ADDR_glPointParameterx 0x082c87f4
#define ADDR_glPointParameterxv 0x082c881c
#define ADDR_glPointSize 0x082c8844
#define ADDR_glPointSizePointerOES 0x082c8864
#define ADDR_glPointSizex 0x082c8894
#define ADDR_glPolygonOffset 0x082c88b4
#define ADDR_glPolygonOffsetx 0x082c88dc
#define ADDR_glPopMatrix 0x082c8904
#define ADDR_glPushMatrix 0x082c891c
#define ADDR_glQueryMatrixxOES 0x082c8934
#define ADDR_glReadPixels 0x082c895c
#define ADDR_glRegisterBinaryShaderAPPLE 0x082c89a0
#define ADDR_glRotatef 0x082c89c8
#define ADDR_glRotatex 0x082c89fc
#define ADDR_glSampleCoverage 0x082c8a30
#define ADDR_glSampleCoveragex 0x082c8a58
#define ADDR_glScalef 0x082c8a80
#define ADDR_glScalex 0x082c8ab0
#define ADDR_glScissor 0x082c8ae0
#define ADDR_glShadeModel 0x082c8b3c
#define ADDR_glStencilFunc 0x082c8b5c
#define ADDR_glStencilMask 0x082c8b8c
#define ADDR_glStencilOp 0x082c8bac
#define ADDR_glTexCoordPointer 0x082c8bdc
#define ADDR_glTexEnvf 0x082c8c10
#define ADDR_glTexEnvfv 0x082c8c40
#define ADDR_glTexEnvx 0x082c8c70
#define ADDR_glTexEnvxv 0x082c8ca0
#define ADDR_glTexImage2D 0x082c8cd0
#define ADDR_glTexParameterf 0x082c8d18
#define ADDR_glTexParameteri 0x082c8d48
#define ADDR_glTexParameterx 0x082c8d78
#define ADDR_glTexSubImage2D 0x082c8da8
#define ADDR_glTranslatef 0x082c8df0
#define ADDR_glTranslatex 0x082c8e20
#define ADDR_glUnregisterBinaryShaderAPPLE 0x082c8e50
#define ADDR_glVertexPointer 0x082c8e70
#define ADDR_glViewport 0x082c8ea4
#define ADDR_gray_raster_new 0x08085cf8
#define ADDR_gray_raster_render 0x0809de88
#define ADDR_gray_raster_reset 0x08097528
#define ADDR_tt_face_done 0x08072bcc
#define ADDR_tt_face_init 0x08072c7c
#define ADDR_tt_face_load_cmap 0x080997b8
#define ADDR_tt_face_load_hdmx 0x08099b4c
#define ADDR_tt_face_load_hmtx 0x08099df0
#define ADDR_tt_face_load_kern 0x08099e70
#define ADDR_tt_face_load_loca 0x0809a074
#define ADDR_tt_face_lookup_table 0x080b09a8
#define ADDR_tt_size_init 0x08072df0
#define ADDR_AIFFParser_vtable 0x08987cb8
#define ADDR_ATA_Drive 0x089d8aa4
#define ADDR_ATA_DriverState 0x089d8a90
#define ADDR_ATA_DriverTable 0x089d313c
#define ADDR_ATA_Identify 0x08ae087c
#define ADDR_AVSManager_frame_counters 0x08a12394
#define ADDR_AlarmFrequencies 0x089d39b0
#define ADDR_AlarmLabels 0x089d39e8
#define ADDR_AlarmTriggeredScreenController_vtable 0x0899e618
#define ADDR_AlarmTriggered_vtable 0x08991950
#define ADDR_AlarmsService_vtable 0x08988804
#define ADDR_AlbumsController_vtable 0x089a756c
#define ADDR_AlbumsScreenController_vtable 0x089a3514
#define ADDR_AnimationManager_Instance 0x089d4e38
#define ADDR_App 0x089d2cb4
#define ADDR_AppDataLoader_ServiceIds 0x083f872c
#define ADDR_AppleKeyboardLayoutView_vtable 0x0899a034
#define ADDR_AppleKeyboardView_vtable 0x08994b14
#define ADDR_ArtistsController_vtable 0x089a8130
#define ADDR_ArtistsScreenController_vtable 0x089a40e4
#define ADDR_ArtworkReflection_FadeToWhite 0x089d8730
#define ADDR_ArtworkRenderer_TextureCoordinates 0x08a81ddc
#define ADDR_AudibleParser_vtable 0x0898c8c0
#define ADDR_AudioCodec_ActiveOps 0x089d2fa8
#define ADDR_AudioMixer 0x22010318
#define ADDR_AudioOutputQueue 0x22010398
#define ADDR_AudioVoice_MixMethods 0x083e41a4
#define ADDR_Audio_CurrentStreamId 0x08a12380
#define ADDR_Audio_DecodeCondition 0x220106d0
#define ADDR_Audio_DecodeLock 0x22008d78
#define ADDR_Audio_DecodePending 0x22008d6c
#define ADDR_Audio_DecodePendingLock 0x22008d80
#define ADDR_Audio_DiscardOutput 0x22008d54
#define ADDR_Audio_OutputBuffer0 0x22008dac
#define ADDR_Audio_OutputBuffer1 0x22009dac
#define ADDR_Audio_PCMBuffer0 0x08ae4e00
#define ADDR_Audio_PCMBuffer1 0x08ae8e00
#define ADDR_Audio_StreamLoader 0x22008d58
#define ADDR_AudiobookChaptersController_vtable 0x089ab188
#define ADDR_AudiobookChaptersScreenController_vtable 0x089a6a80
#define ADDR_AudiobooksController_vtable 0x089a9dc4
#define ADDR_AudiobooksScreenController_vtable 0x089a59d4
#define ADDR_Backlight_state 0x089d4f48
#define ADDR_BankResourceService_vtable 0x08992a88
#define ADDR_BatteryGauge_LowOverride 0x089d35b7
#define ADDR_BatteryGauge_State 0x089d8470
#define ADDR_BatteryGauge_vtable 0x08996c7c
#define ADDR_Battery_StepThresholds 0x089d34da
#define ADDR_BitmapShowcaseView_StepPixels 0x08a12520
#define ADDR_BitmapView_vtable 0x08988900
#define ADDR_Bitmap_vtable 0x08989298
#define ADDR_BlockCache 0x089d380c
#define ADDR_BrowserRegistry 0x08a1a6dc
#define ADDR_ButtonKeyCodes 0x089d2ec5
#define ADDR_Byte_BitLengths 0x0890e10c
#define ADDR_CEATA_Drive 0x089d8a40
#define ADDR_CEATA_DriverState 0x089d8a14
#define ADDR_CEATA_DriverTable 0x089d3170
#define ADDR_CEATA_IdentifyData 0x08ae067c
#define ADDR_CalendarService_Instance 0x089d83fc
#define ADDR_CalendarZone_local_offset 0x089d8438
#define ADDR_ClickSounds 0x089d3898
#define ADDR_ClickerRoute 0x089d2bdc
#define ADDR_ClockRegister_Control0 0x3c500000
#define ADDR_ClockRegister_Control1 0x3c500004
#define ADDR_ClockRegister_Control2 0x3c500008
#define ADDR_ClockRegister_Control3 0x3c50000c
#define ADDR_ClockRegister_Control4 0x3c500010
#define ADDR_ClockRegister_Control5 0x3c500014
#define ADDR_ClockRegister_PllMode 0x3c500044
#define ADDR_ClockRegister_PowerGate1 0x3c50004c
#define ADDR_ClockRegister_SoftReset 0x3c500050
#define ADDR_ComposersController_vtable 0x089a9428
#define ADDR_ComposersScreenController_vtable 0x089a509c
#define ADDR_CompositorLayer_DisplayLayers 0x083ee818
#define ADDR_ContactPicturePaths 0x08aed44c
#define ADDR_ContactsModel_Instance 0x089d83c0
#define ADDR_ContactsModel_Loading 0x089d83bc
#define ADDR_CoverFlowView_vtable 0x0898d750
#define ADDR_CoverFlow_CenterEaseExponent 0x08a81e38
#define ADDR_CoverFlow_EaseExponent 0x08a81e20
#define ADDR_CpuSpeed_dividers 0x2200add8
#define ADDR_CpuSpeed_level 0x2200add4
#define ADDR_CpuSpeed_state 0x2200af7c
#define ADDR_Crc32Msb_Table 0x08adfec4
#define ADDR_DMA_ChannelEvents 0x2200af3c
#define ADDR_DMA_ChannelInUse 0x22010000
#define ADDR_DMA_DestinationBurstBits 0x22008b64
#define ADDR_DMA_DestinationWidthBits 0x22008b24
#define ADDR_DMA_PeripheralAddresses 0x22008b98
#define ADDR_DMA_PeripheralControllers 0x22008c0c
#define ADDR_DMA_PeripheralRequests 0x22008c2c
#define ADDR_DMA_SourceBurstBits 0x22008b30
#define ADDR_DMA_SourceWidthBits 0x22008b18
#define ADDR_DaisyView_vtable 0x08992b3c
#define ADDR_DebugOptions 0x089d3590
#define ADDR_DiskClient 0x08a7e920
#define ADDR_DiskClient_vtable 0x08996b78
#define ADDR_DiskDevice_shared_lock 0x089d8a08
#define ADDR_DiskHoldTask_held 0x08a1a5a8
#define ADDR_DiskHoldTask_status 0x089d2bc4
#define ADDR_DiskModeController_Instance 0x089d4dec
#define ADDR_DiskModeController_vtable 0x0898ed9c
#define ADDR_DiskModeModel_Instance 0x089d4df4
#define ADDR_DiskModeModel_vtable 0x0898eec8
#define ADDR_DiskModeScreenController_vtable 0x0899e154
#define ADDR_DiskReader_instance 0x08a12650
#define ADDR_Disk_Driver 0x089d3134
#define ADDR_Disk_Handle 0x089d3138
#define ADDR_Disk_PowerBlocked 0x089d3130
#define ADDR_DisplayBlendRegisters 0x083f35e0
#define ADDR_DisplayLayerOrders 0x083f35ec
#define ADDR_DisplayPipe_instance 0x08acf384
#define ADDR_DisplayPipe_register_ranges 0x089d4fd4
#define ADDR_DisplayPipe_saved_registers 0x08acf570
#define ADDR_EGL_ProcedureTable 0x083e3ed0
#define ADDR_EQ_PresetIds 0x083e4110
#define ADDR_EQ_PresetNameIds 0x083e40b4
#define ADDR_EQ_Presets 0x089d4b58
#define ADDR_EULimitConfirmationScreen_vtable 0x089a47dc
#define ADDR_EULimitConfirmation_vtable 0x089a89c0
#define ADDR_EventLog_Instance 0x089d4f70
#define ADDR_EventManager 0x089d38c0
#define ADDR_ExtrasMenuController_vtable 0x0898ad40
#define ADDR_ExtrasMenuScreenController_vtable 0x0899cb30
#define ADDR_FadingTextView_vtable 0x0898d8b0
#define ADDR_FairPlay_StorageHandle 0x089d2bd4
#define ADDR_FatVolume_vtable 0x089947e0
#define ADDR_Fat_drive_lock_resources 0x08ae3cc4
#define ADDR_Fat_lock_resource 0x08a11d50
#define ADDR_Fat_open_nodes 0x08a12d78
#define ADDR_Fat_sector_buffers 0x08a12d80
#define ADDR_Fat_sector_clock 0x08a12d98
#define ADDR_Fat_task_contexts 0x08ae3ce4
#define ADDR_FileVolumeTable_Instance 0x089d3848
#define ADDR_FontCache_Instance 0x089d4f2c
#define ADDR_FontFallback_GlyphIndexTest 0x083fa37c
#define ADDR_FontFallback_Table 0x083fa358
#define ADDR_FontFallback_TablePointer 0x089d87d0
#define ADDR_FontFile_slots 0x08adfeb8
#define ADDR_FontScaler_Engine 0x089d87d4
#define ADDR_GLAlbumArtView_vtable 0x08990618
#define ADDR_GPIO_PCON14 0x3cf001c0
#define ADDR_GPIO_PDAT6 0x3cf000c4
#define ADDR_GameAPI_AsyncFileIO_Module 0x08a18494
#define ADDR_GameAPI_Audio_Module 0x08a188f4
#define ADDR_GameAPI_DebugUtil_Module 0x08a18358
#define ADDR_GameAPI_InputEvents_Module 0x08a18400
#define ADDR_GameAPI_MemoryAlloc_Module 0x08a183b0
#define ADDR_GameAPI_Metadata_Module 0x08a18a10
#define ADDR_GameAPI_MiscTBD_Module 0x08a182e0
#define ADDR_GameAPI_ModuleRegistry 0x08a182e0
#define ADDR_GameAPI_OpenGLES_Module 0x08a18608
#define ADDR_GameAPI_Settings_Module 0x08a1844c
#define ADDR_GameAPI_SoundEffect_Module 0x08a1851c
#define ADDR_GameAPI_Users_Module 0x08a18cf8
#define ADDR_GameArtworkProvider_vtable 0x0898c814
#define ADDR_GameBacklight 0x089d2970
#define ADDR_GameImport_EndOfListName 0x089b10a0
#define ADDR_GameList_vtable 0x08989c54
#define ADDR_GameScreenController_vtable 0x0899cc68
#define ADDR_GameSettings_LanguageTable 0x089d2d24
#define ADDR_GameSettings_Table 0x089d29a0
#define ADDR_GameSettings_TimeFormatTable 0x089d297c
#define ADDR_GamesMenuController_vtable 0x08988dbc
#define ADDR_GamesMenuScreenController_vtable 0x0899c798
#define ADDR_GeniusMixesScreenController_vtable 0x089a5dec
#define ADDR_GeniusSliderView_vtable 0x08992d20
#define ADDR_Genius_Instance 0x089d47c4
#define ADDR_GenresController_vtable 0x089a7858
#define ADDR_GenresScreenController_vtable 0x089a3808
#define ADDR_GpioInterruptRegister_Enable 0x39a000c0
#define ADDR_GpioInterruptRegister_Level 0x39a000e0
#define ADDR_GpioInterruptRegister_Pending 0x39a000a0
#define ADDR_GpioInterruptRegister_Polarity 0x39a00080
#define ADDR_GpioPorts 0x3cf00000
#define ADDR_GpioRegister_Command 0x3cf00200
#define ADDR_Gpio_SleepConfig 0x083f6ae0
#define ADDR_Gpio_State6Config 0x083f6a60
#define ADDR_HardwareEvent_handler 0x089d2c24
#define ADDR_HeadphoneJack_state 0x089d3520
#define ADDR_HfsVolume_vtable 0x0899488c
#define ADDR_I2C0Controller 0x3c600000
#define ADDR_I2C0_LastTransferTime 0x2200adac
#define ADDR_IAPDigitalAudioState 0x089d5084
#define ADDR_IAPIncomingThread_vtable 0x08995cdc
#define ADDR_IAPManagerState 0x089d2f94
#define ADDR_IAPModelLingoes 0x083ea5e0
#define ADDR_IAPStorage_files 0x08ad2a7c
#define ADDR_IAP_AuthRecords 0x08a2dc3c
#define ADDR_IRQ_Nesting 0x22008af4
#define ADDR_IRQ_NestingPeak 0x22008af5
#define ADDR_ITunesDB_HashKeyPrefix 0x083f6d74
#define ADDR_ITunesDB_HashKeyTables 0x083f6b74
#define ADDR_ITunesUController_vtable 0x089a8574
#define ADDR_ITunesUEpisodesController_vtable 0x089aaeb8
#define ADDR_ITunesUEpisodesScreenController_vtable 0x089a67ec
#define ADDR_ITunesUScreenController_vtable 0x089a4534
#define ADDR_InputEventNameWords 0x089d2e48
#define ADDR_InterruptController 0x22010200
#define ADDR_JpegDecoder_output 0x08b24df0
#define ADDR_JpegDecoder_state 0x08a12df4
#define ADDR_JpegNaturalOrder 0x08a12fd0
#define ADDR_JpegStdChrominanceQuant 0x0890d724
#define ADDR_JpegStdLuminanceQuant 0x0890d624
#define ADDR_JpegZigzagOrder 0x08a12ed0
#define ADDR_Kernel_ResourceNames 0x083e4d64
#define ADDR_Kernel_SemaphoreNames 0x083e92f0
#define ADDR_Kernel_active_timers 0x22008b0c
#define ADDR_Kernel_boot_task_count 0x083ea5c8
#define ADDR_Kernel_current_task 0x2200adb4
#define ADDR_Kernel_free_tasks 0x22008b04
#define ADDR_Kernel_free_timers 0x22008b08
#define ADDR_Kernel_mailboxes 0x08a24084
#define ADDR_Kernel_pending_signals 0x08a240fc
#define ADDR_Kernel_queues 0x08a2437c
#define ADDR_Kernel_resources 0x08a24480
#define ADDR_Kernel_semaphores 0x08a2c760
#define ADDR_Kernel_spare_task_count 0x083ea5cc
#define ADDR_Kernel_task_count 0x22008af8
#define ADDR_Kernel_tasks 0x08a2cbc8
#define ADDR_Kernel_tick_count 0x2200adbc
#define ADDR_Kernel_tick_milliseconds 0x083e4cc0
#define ADDR_Kernel_ticks_per_step 0x083e4cc4
#define ADDR_Kernel_timers 0x08a2417c
#define ADDR_KeyRepeat 0x089d38f4
#define ADDR_KeyRepeat_modes 0x08a800e7
#define ADDR_LanguageBankImages 0x08833a00
#define ADDR_LanguageBanks_Instance 0x089d87e0
#define ADDR_LanguageResourceService_vtable 0x0898ba50
#define ADDR_LayoutManager_Instance 0x089d4ca0
#define ADDR_LcdPanelDcs0_off_sequence 0x089d3443
#define ADDR_LcdPanelDcs0_on_sequence 0x089d342f
#define ADDR_LcdPanelDcs_off_sequence 0x089d31b4
#define ADDR_LcdPanelDcs_on_sequence 0x089d31bc
#define ADDR_LcdPanelDcs_wake_sequence 0x089d3275
#define ADDR_LcdPanelReg_off_sequence 0x089d33f9
#define ADDR_LcdPanelReg_on_sequence 0x089d3280
#define ADDR_LcdPanel_descriptor_type0 0x089d34b0
#define ADDR_LcdPanel_descriptor_type1 0x089d3460
#define ADDR_LcdPanel_descriptor_type23 0x089d3488
#define ADDR_LcdPanel_state 0x089d2a94
#define ADDR_LcdPanel_type 0x089d31b0
#define ADDR_Lcd_powered_off 0x089d2c28
#define ADDR_LibraryBrowser_vtable 0x0898ca84
#define ADDR_LineBreak_Classes 0x083f21d0
#define ADDR_LineBreak_PairActions 0x083f2a50
#define ADDR_ListChildView_vtable 0x0898f038
#define ADDR_ListRow_TextHeights 0x08a12568
#define ADDR_ListViewEx_vtable 0x089893b0
#define ADDR_ListView_vtable 0x089ae744
#define ADDR_LoadProgress_Instance 0x089d2c14
#define ADDR_LocaleDateTime_English 0x083ee84d
#define ADDR_LockConfirmationScreenController_vtable 0x0899d78c
#define ADDR_LockScreenController_vtable 0x0899d8bc
#define ADDR_LockediPodScreenController_vtable 0x0899d9ec
#define ADDR_MP3Parser_BitrateTableMPEG1 0x0897f5dc
#define ADDR_MP3Parser_BitrateTableMPEG2 0x0897f690
#define ADDR_MP3Parser_vtable 0x089ae388
#define ADDR_MP4Parser_vtable 0x08994a58
#define ADDR_MPScrollBarView_Images 0x08a124c4
#define ADDR_MPScrollBarView_vtable 0x08993fd0
#define ADDR_MainHeap 0x089d2c78
#define ADDR_MainMenuSettingsRows 0x08a815f0
#define ADDR_MeCCADecoder_MuteFrames 0x22008da4
#define ADDR_MeCCADecoder_instance 0x220106dc
#define ADDR_MeCCADecoder_vtable 0x22008ab4
#define ADDR_MeCCAPlayer_state 0x089d3888
#define ADDR_MeCCATrackLoader_vtable 0x089aa428
#define ADDR_MeCCA_CodecImage_AAC 0x0894ea90
#define ADDR_MeCCA_CodecImage_ALAC 0x08973834
#define ADDR_MeCCA_CodecImage_Codec5 0x08976990
#define ADDR_MeCCA_CodecImage_Default 0x089418c4
#define ADDR_MeCCA_CodecImage_HEAAC 0x089602bc
#define ADDR_MeCCA_CodecImage_MP3 0x089460f4
#define ADDR_MeCCA_DecoderSlotRef 0x22008d64
#define ADDR_MeCCA_EndCode 0x22008d60
#define ADDR_MeCCA_EndOfStreamSemaphore 0x22008d70
#define ADDR_MeCCA_EngineBackup 0x08b2f878
#define ADDR_MeCCA_EngineConfig 0x2203ff00
#define ADDR_MeCCA_EngineState 0x08a172b4
#define ADDR_MeCCA_EngineStatus 0x2203ff28
#define ADDR_MeCCA_FrameDoneSemaphore 0x22008d74
#define ADDR_MeCCA_FrameSemaphore 0x22008da8
#define ADDR_MeCCA_InputBuffer 0x08b29864
#define ADDR_MeCCA_InputChain 0x08b29854
#define ADDR_MeCCA_InputDescriptor 0x08b2f864
#define ADDR_MeCCA_MemoryMapTemplate 0x0892796c
#define ADDR_MeCCA_OutputPCM 0x22038100
#define ADDR_MeCCA_OutputSlots 0x22038000
#define ADDR_MeCCA_State 0x220104e8
#define ADDR_MeCCA_UnreadWord 0x22008d68
#define ADDR_MediaArtworkProvider 0x089d4c74
#define ADDR_MediaArtworkShowcaseAlbumLimit 0x083ecfc0
#define ADDR_MediaArtworkShowcaseAlbumsPerBlock 0x083ecfb0
#define ADDR_MediaChunkRequest16_vtable 0x0898f9fc
#define ADDR_MediaChunkRequest_vtable 0x0898e4e0
#define ADDR_MediaEngine_Objects 0x08b37ca0
#define ADDR_MediaEngine_Registers 0x38500000
#define ADDR_MediaEngine_WindowBase 0x08927968
#define ADDR_MediaFile_vtable 0x08997e94
#define ADDR_MediaGroupAccumulator 0x089d2bcc
#define ADDR_MediaListNavigatorKeys 0x089d84a4
#define ADDR_MediaListNavigatorModel 0x089d84b8
#define ADDR_MediaListView_vtable 0x089ae504
#define ADDR_MediaObject_next_id 0x089d831c
#define ADDR_MediaOrder_TitleSortFields 0x083ea7b0
#define ADDR_MediaPlaybackSource_vtable 0x089a9298
#define ADDR_MediaPlayer_Instance 0x089d2e10
#define ADDR_MediaPlayer_ListenerList_vtable 0x08990f84
#define ADDR_MediaPlayer_vtable 0x08990da4
#define ADDR_MediaStream_vtable 0x08996bdc
#define ADDR_MemoryController 0x38100000
#define ADDR_MemoryControllerRegister_VideoSelect 0x38100314
#define ADDR_MemoryWindow 0x08a18d70
#define ADDR_MenuListModel_vtable 0x08992c70
#define ADDR_MenuList_vtable 0x08992c60
#define ADDR_MenuRowBitmapView_vtable 0x089923e4
#define ADDR_MenuRowHolder_Descriptor 0x08900494
#define ADDR_MenuRowModels 0x08ae0318
#define ADDR_MenuRow_RightOffsets 0x089092cc
#define ADDR_MenuRow_ScrollingTitleRightOffsets 0x089092d4
#define ADDR_MenuViewQuickScrollModel_vtable 0x0898f268
#define ADDR_MenuView_vtable 0x089ae9b8
#define ADDR_MicrophoneManager_instance 0x089d4fb8
#define ADDR_MicrophoneManager_vtable 0x089af508
#define ADDR_MoviesController_vtable 0x089a79cc
#define ADDR_MoviesScreenController_vtable 0x089a3980
#define ADDR_MusicLoadingTask_vtable 0x08994174
#define ADDR_MusicMenuSettingsRows 0x08a81898
#define ADDR_MusicNowPlayingScreenController_vtable 0x089a2cec
#define ADDR_NativeString_vtable 0x089adf48
#define ADDR_Navigator 0x08a822cc
#define ADDR_NavigatorKey_InVideoHierarchy 0x089b13bc
#define ADDR_NavigatorKey_LibraryToUse 0x089b1362
#define ADDR_NavigatorKey_PlaylistPtr 0x089cd5a4
#define ADDR_NavigatorKey_ResetSelection 0x089b139e
#define ADDR_NavigatorKey_ShowTrackArtwork 0x089b137e
#define ADDR_NavigatorProperties 0x08a82268
#define ADDR_Navigator_vtable 0x089892c4
#define ADDR_NestedPlaylistsController_vtable 0x089aaa58
#define ADDR_NestedPlaylistsScreenController_vtable 0x089a6380
#define ADDR_NestedVideoPlaylistsController_vtable 0x089ab330
#define ADDR_NestedVideoPlaylistsScreenController_vtable 0x089a6bfc
#define ADDR_NoteTags 0x083f7958
#define ADDR_NowPlayingModel_Instance 0x089d48e0
#define ADDR_OptionBarView_vtable 0x089979c4
#define ADDR_PCMDecoder_vtable 0x089932e0
#define ADDR_PCMParser_vtable 0x089ae3d4
#define ADDR_PMU_BacklightLevel 0x089d3515
#define ADDR_PMU_BacklightMaxLevel 0x089d3514
#define ADDR_PMU_WakeConfiguration 0x083ea728
#define ADDR_Palette_Black 0x089d4f28
#define ADDR_Palette_DarkGray 0x089d4f24
#define ADDR_Palette_Gray 0x089d4f20
#define ADDR_Palette_LightGray 0x089d4f1c
#define ADDR_Palette_White 0x089d4f18
#define ADDR_PhotosMenuController_vtable 0x08992760
#define ADDR_PhotosMenuModel_vtable 0x0899288c
#define ADDR_PhotosMenuScreenController_vtable 0x0899f3c0
#define ADDR_PlaylistsController_vtable 0x089a959c
#define ADDR_PlaylistsScreenController_vtable 0x089a5214
#define ADDR_PodcastsController_vtable 0x089a8fc0
#define ADDR_PodcastsScreenController_vtable 0x089a4cbc
#define ADDR_PowerController_Instance 0x089d4e18
#define ADDR_PowerController_StateHandlers 0x083ed3bc
#define ADDR_PowerController_Transitions 0x083ed4ec
#define ADDR_PowerStatusView_Instances 0x08aeda7c
#define ADDR_PowerStatusView_vtable 0x08992924
#define ADDR_Power_ChargeBlocked 0x089d2fcc
#define ADDR_PreferencesService_vtable 0x08990b58
#define ADDR_ProgressBarStyle8_vtable 0x0899ab84
#define ADDR_ProgressBar_vtable 0x0899a3dc
#define ADDR_QuickScrollModel_vtable 0x0898f1bc
#define ADDR_RTC_time_hook 0x089d2944
#define ADDR_RTC_zone_hook 0x089d2948
#define ADDR_RTXCbug_State 0x089d29fc
#define ADDR_RTXCbug_active 0x2200adb0
#define ADDR_RadioModel_instance 0x089d4964
#define ADDR_RadioModel_vtable 0x08989994
#define ADDR_RadioRegions 0x089d496c
#define ADDR_RadioStations_vtable 0x089967dc
#define ADDR_RadioTunerService_vtable 0x089afd68
#define ADDR_RadioTuner_instance 0x089d88f8
#define ADDR_RadioTuner_vtable 0x089afb84
#define ADDR_Recorder_object 0x08ad9e18
#define ADDR_RecordingBuffer_object 0x08ada288
#define ADDR_RentalsScreenController_vtable 0x089a425c
#define ADDR_ResistorAccessoryState 0x089d3570
#define ADDR_ResourceNameMap 0x08ae02c4
#define ADDR_ResourceNameTable 0x083fa38c
#define ADDR_ResourceRomImage 0x084020dc
#define ADDR_ResourceScreenController_vtable 0x0899d3fc
#define ADDR_RootView_vtable 0x0898a99c
#define ADDR_SQLite_iPod_VFS 0x08a12dac
#define ADDR_SbitFont_vtable 0x089af018
#define ADDR_ScalableFont_vtable 0x0898baec
#define ADDR_ScreenBitmap 0x08a80294
#define ADDR_ScrollBarView_vtable 0x0898f420
#define ADDR_ScsiDiskClient_vtable 0x0898c96c
#define ADDR_SearchController_vtable 0x0898bee4
#define ADDR_SearchService_Instance 0x089d8694
#define ADDR_SearchService_vtable 0x0898c044
#define ADDR_SelectedRowTextView_vtable 0x08993504
#define ADDR_SelectionBar_RamGradientEnd 0x089d4eec
#define ADDR_SelectionBar_RamGradientStart 0x089d4ee8
#define ADDR_SelectionGradient_Bitmap 0x08a82324
#define ADDR_SerialContext 0x08a7dc94
#define ADDR_SerialTransport_vtable 0x0898e548
#define ADDR_SerialTransports 0x089d5280
#define ADDR_SettingsBacklightRows 0x089d4b20
#define ADDR_SettingsMenuListController_vtable 0x089a7b28
#define ADDR_SettingsMenuListScreenController_vtable 0x089a3ae0
#define ADDR_Settings_LanguageTable 0x089d4a24
#define ADDR_SilverGlobalController_Events 0x08419d9c
#define ADDR_SleepTimerChoices 0x089d3980
#define ADDR_SlideshowRandomTransitions 0x08907aa4
#define ADDR_SocClock_dividers 0x089d2b71
#define ADDR_SocClock_source_mhz 0x089d2ab8
#define ADDR_SocClock_sources 0x089d2b60
#define ADDR_SocTimerRegister_Status32 0x3c700118
#define ADDR_SocTimers 0x3c700000
#define ADDR_SongArtworkProvider_vtable 0x089996ec
#define ADDR_SongText_CompareOptions 0x089d37fc
#define ADDR_SongText_WeightEntries 0x089070c4
#define ADDR_SongText_Weights 0x08aed440
#define ADDR_SongsController_vtable 0x089a6eec
#define ADDR_SongsScreenController_vtable 0x089a3000
#define ADDR_SportTimerChosenDispatcher_vtable 0x089a72dc
#define ADDR_SqliteFile_methods 0x0890d5b0
#define ADDR_Sqlite_apis 0x08902794
#define ADDR_Sqlite_auto_extension_count 0x08a11f94
#define ADDR_Sqlite_auto_extensions 0x08a11f98
#define ADDR_Sqlite_temp_directory 0x08a11f80
#define ADDR_StarView_vtable 0x08991190
#define ADDR_StorageArbiter 0x08a7e8f8
#define ADDR_StreamCache_wake_semaphore 0x08a123d0
#define ADDR_StreamController_vtable 0x0899bbcc
#define ADDR_SystemInput_Instance 0x089d8474
#define ADDR_TVEpisodesController_vtable 0x089a9f38
#define ADDR_TVEpisodesScreenController_vtable 0x089a5b4c
#define ADDR_TVOut_state 0x089d500c
#define ADDR_TVSeasonsController_vtable 0x089a9710
#define ADDR_TVSeasonsScreenController_vtable 0x089a538c
#define ADDR_TVShowsController_vtable 0x089a8400
#define ADDR_TVShowsScreenController_vtable 0x089a43bc
#define ADDR_TemplateView_vtable 0x08997824
#define ADDR_TextEncoding_Names 0x089d850c
#define ADDR_TextFade_Weights 0x083fa30c
#define ADDR_TextMenuRow_vtable 0x0899b904
#define ADDR_TextView_vtable 0x089af07c
#define ADDR_Thread_names 0x08a18ec8
#define ADDR_ThreeBandEQ_vtable 0x089ae0c4
#define ADDR_TimeManager_condition 0x08a18d64
#define ADDR_TimeManager_lock 0x089d2954
#define ADDR_TimeManager_queue 0x089d2940
#define ADDR_TimeManager_semaphore 0x089d294c
#define ADDR_TimeManager_timers 0x089d293c
#define ADDR_TimeManager_wake_us 0x089d2950
#define ADDR_TimeZoneOffsets 0x083eb8ec
#define ADDR_TimeZone_sorted 0x08a812c8
#define ADDR_TimeZone_sorted_records 0x089d3aa4
#define ADDR_TimeZones 0x083eb96c
#define ADDR_TitleClock_vtable 0x08993124
#define ADDR_TrackLoader_vtable 0x08998bb4
#define ADDR_UIKeyNames_Audio 0x083e48b0
#define ADDR_UIKeyNames_Button 0x083e46d0
#define ADDR_UIKeyNames_Image 0x083e4868
#define ADDR_UIKeyNames_Mikey 0x083e4958
#define ADDR_UIKeyNames_Remote 0x083e4710
#define ADDR_UIKeyNames_Video 0x083e47f8
#define ADDR_UIMessageHandlers 0x083e4980
#define ADDR_UI_FrameClients 0x08adb2c0
#define ADDR_UI_GL 0x089d8790
#define ADDR_UI_SlideEaseExponent 0x08a819c4
#define ADDR_UI_WaitingControllerEvents 0x089d4e48
#define ADDR_UI_finishing_animations 0x089d4c98
#define ADDR_UI_transition_counter 0x089d4c9c
#define ADDR_USBAudioControl_vtable 0x089886b0
#define ADDR_USBAudioState 0x089d8bac
#define ADDR_USBAudioStream_vtable 0x089886e8
#define ADDR_USBAudio_PcmCallback 0x08a123b0
#define ADDR_USBController_Registers 0x38400000
#define ADDR_USBDeviceState 0x089d8af4
#define ADDR_USBDeviceTask_vtable 0x0898e264
#define ADDR_USBEndpointSlots 0x089d8b1c
#define ADDR_USBHIDTransport_vtable 0x08996b64
#define ADDR_USBHID_vtable 0x08996b20
#define ADDR_USBMSC_vtable 0x089af338
#define ADDR_USBPhy_Registers 0x3c400000
#define ADDR_USBRoleClient_vtable 0x089adf60
#define ADDR_USBRoleManager_instance 0x089d2f08
#define ADDR_USB_ConfigurationInterfaces 0x089d8b14
#define ADDR_USB_DeviceDescriptor 0x089d8b8f
#define ADDR_USB_DeviceQualifierDescriptor 0x089d8b85
#define ADDR_Unicode_DecompositionUnits 0x083eff94
#define ADDR_Unicode_Decompositions 0x083ef06c
#define ADDR_UsbCharger_LineThresholds 0x083ea75c
#define ADDR_UsbPower_CurrentLevel 0x089d31a4
#define ADDR_VariableListView_vtable 0x089944d4
#define ADDR_VideoPlaylistsController_vtable 0x089aa640
#define ADDR_VideoPlaylistsScreenController_vtable 0x089a6094
#define ADDR_View_vtable 0x089ad8ec
#define ADDR_VoicePrompts_instance 0x089d8320
#define ADDR_VoiceTypeNames 0x089d8324
#define ADDR_VoiceTypes 0x08a11d64
#define ADDR_VolumeLimitLockScreenController_vtable 0x089a1d40
#define ADDR_VolumeLockRecord 0x08a7f76c
#define ADDR_WAVParser_vtable 0x089af230
#define ADDR_WatchdogRegister_Control 0x3c800000
#define ADDR_WheelController 0x3c200000
#define ADDR_WheelSpeed_intervals 0x08a7dc54
#define ADDR_WheelSpeed_state 0x089d3528
#define ADDR_WheelState 0x089d2b8c
#define ADDR_WindowManager 0x089d3944
#define ADDR_WindowManager_debug_text 0x08a80374
#define ADDR_XmlFileStream_vtable 0x08991688
#define ADDR_ft_grays_raster 0x089154b0
#define ADDR_ft_smooth_renderer_class 0x089154c8
#define ADDR_tt_driver_class 0x089250d0

#define SITE_ATA_DriverTable_ReadSectors_slot 0x089d3148
#define SITE_ATA_DriverTable_WriteSectors_slot 0x089d314c
#define SITE_ATA_Open_WaitNotBusy_call 0x08362e00
#define SITE_Abort_entry 0x0802606c
#define SITE_AccessoryEqualizer_SetPreset_slot 0x089af638
#define SITE_AlarmPropertiesScreen_Deactivate_slot 0x089a0f94
#define SITE_AlarmsService_HoldSelectedAlarm_slot 0x089888c8
#define SITE_AlarmsService_SetSelectedLabel_slot 0x089888d4
#define SITE_AlarmsService_SetSelectedPlaylist_slot 0x089888dc
#define SITE_AlarmsService_SetSelectedRepeat_slot 0x089888d0
#define SITE_AlarmsService_SetSelectedTime_slot 0x089888e0
#define SITE_AlarmsService_SetSelectedTone_slot 0x089888d8
#define SITE_AlarmsService_ToggleSelectedAlarm_slot 0x089888e4
#define SITE_AlarmsService_Trigger_slot 0x089888ec
#define SITE_AlbumArt_ClearColor_call 0x08164230
#define SITE_AlbumArt_EdgeLines_call 0x0815cd7c
#define SITE_AlbumArt_RendererDraw_call 0x0815cd54
#define SITE_AlbumArtworkProvider_Create_call 0x08138c34
#define SITE_AlbumGroup_Compilations_literal 0x080490b4
#define SITE_AlbumGroup_MergedAlbums_literal 0x0804927c
#define SITE_AlbumGroup_literal 0x08048fe4
#define SITE_AlbumSubtitle_slot 0x0898cbf4
#define SITE_Albums_Action_slot 0x089a3628
#define SITE_Albums_CancelAppend_call 0x0821c004
#define SITE_AnimationEaseOut_Update_Power_call 0x0815d344
#define SITE_AnimationEaseOut_Update_slot 0x0898fce8
#define SITE_AnimationEndAction_Run_ClearPane_call 0x081d4068
#define SITE_AnimationEndAction_Run_DeleteWindow_call 0x081d3f24
#define SITE_App_HandleDiskModeRequest_call 0x0810ad54
#define SITE_App_PollMusicLoading_GlyphsReady_call 0x0810a52c
#define SITE_App_PrepareDiskMode_call 0x0810687c
#define SITE_App_SetDiskModeState_entry 0x08109cc8
#define SITE_App_ShowDiskModeScreen_call 0x0810b788
#define SITE_Array_GetAt_Second_word 0x0829b724
#define SITE_Array_GetAt_entry 0x0829b720
#define SITE_ArtistGroup_literal 0x08049020
#define SITE_Artists_Action_slot 0x089a41f8
#define SITE_Artists_CancelAppend_call 0x0821fee8
#define SITE_ArtworkDatabase_FindByDbid_0804581c_call 0x0804581c
#define SITE_ArtworkDatabase_FindByDbid_08046494_call 0x08046494
#define SITE_ArtworkDatabase_FindById_PhotoAlbum_call 0x08074d44
#define SITE_ArtworkDatabase_Import_call 0x0804d458
#define SITE_ArtworkDatabase_ReadImageThumbs_call 0x08074f34
#define SITE_ArtworkReflection_Blend_call 0x0826a890
#define SITE_ArtworkReflection_PixelCountDown_word 0x0826a898
#define SITE_ArtworkReflection_PixelCountShiftLeft_word 0x0826a89c
#define SITE_ArtworkReflection_PixelCountShiftRight_word 0x0826a8a0
#define SITE_ArtworkReflection_WhiteRGB565_word 0x0826a9a4
#define SITE_ArtworkRenderer_Draw_Cover_call 0x0827224c
#define SITE_ArtworkRenderer_Draw_Reflection_call 0x082723b4
#define SITE_ArtworkThumb_ResolveFilePath_Find_call 0x080475a8
#define SITE_AudioDecoder_SelectForCodec_entry 0x22005d80
#define SITE_AudioMixer_SetOutputRate_literal 0x0802d214
#define SITE_AudioMixer_SetOutputRoute_literal 0x0802d244
#define SITE_AudioOutputQueue_Get_call 0x0818cd7c
#define SITE_AudioOutputQueue_SilenceFill_call 0x22006e80
#define SITE_AudioVoice_MixMono16Resampled_slot 0x083e41cc
#define SITE_AudioVoice_MixMono8Resampled_slot 0x083e41dc
#define SITE_AudioVoice_MixStereo16Resampled_slot 0x083e41c4
#define SITE_AudioVoice_MixStereo8Resampled_slot 0x083e41d4
#define SITE_Audiobooks_Action_slot 0x089a5ae8
#define SITE_Audiobooks_CancelAppend_call 0x0822ac80
#define SITE_BGRA8888_ToYuv420_entry 0x080dae84
#define SITE_BacklightDriver_Enable_slot 0x08997d74
#define SITE_BacklightDriver_SetLevel_slot 0x08997d6c
#define SITE_Backlight_SetState_entry 0x0814ed14
#define SITE_BitmapShowcaseView_BeforeFrame_slot 0x0899615c
#define SITE_BitmapShowcaseView_CreateStep_entry 0x081d0f34
#define SITE_BitmapView_Blit_call 0x081002e4
#define SITE_BitmapView_DrawColor_call 0x0810020c
#define SITE_BitmapView_TileBlit_call 0x08100278
#define SITE_BlockCache_FloorSet_word 0x0805dde0
#define SITE_BlockCache_FloorTest_word 0x0805dddc
#define SITE_BlockCache_ImportCost_word 0x0805ddd4
#define SITE_BlockCache_ReserveNative_word 0x0805ddd8
#define SITE_CEATA_DriverTable_ReadSectors_slot 0x089d317c
#define SITE_CEATA_DriverTable_WriteSectors_slot 0x089d3180
#define SITE_CalendarDayCell_BottomMarkerBlit_call 0x081c010c
#define SITE_CalendarDayCell_DrawColor_call 0x081c0170
#define SITE_CalendarDayCell_TopMarkerBlit_call 0x081c0064
#define SITE_CalendarView_DrawColor_call 0x081365e4
#define SITE_Clicker_PlayClick_entry 0x0806364c
#define SITE_CompositeView_HandleChildLayoutRequest_InvalidateBounds_call 0x0814d2a0
#define SITE_ContextMenuModel_IndexedProperty_slot 0x08997664
#define SITE_ContextMenuModel_Property_slot 0x08997648
#define SITE_ContextMenu_ScreenActionCompare_call 0x081de7b0
#define SITE_Controller_DispatchNamedEvent_TopController_word 0x0812a348
#define SITE_Controller_DispatchResourceEvent_NavigatorAction_call 0x08129f20
#define SITE_CoverFlowController_HandleWheel_ConsumeMotion_call 0x08162f78
#define SITE_CoverFlowCover_Draw_SmoothCenter_call 0x08148030
#define SITE_CoverFlowCover_Draw_SmoothSide_call 0x08148054
#define SITE_CoverFlowCover_InitializeBeside_entry 0x0814828c
#define SITE_CoverFlowEdges_SmoothCenter_entry 0x0826a44c
#define SITE_CoverFlowEdges_SmoothSide_entry 0x0826a4d0
#define SITE_CoverFlowList_Scroll_Retarget_call 0x080ec944
#define SITE_CoverFlowModel_SelectAlbum_BuildMergedAlbums_call 0x08274edc
#define SITE_CoverFlowView_DrawList_call 0x081380fc
#define SITE_CoverFlowView_RenderFrame_ClearColor_call 0x081380b8
#define SITE_CoverFlowView_RenderFrame_ClearDepth_call 0x081380c0
#define SITE_CoverFlow_ClearColor_call 0x08138304
#define SITE_DaisyView_BeforeFrame_slot 0x08992c60
#define SITE_DigitalAudio_ChooseRate_slot 0x089af758
#define SITE_DiskClient_Yield_slot 0x08996ba0
#define SITE_DiskModeController_Activate_MediaArtworkProvider_Stop_call 0x0814e5a4
#define SITE_DiskModeController_HandleTimer_slot 0x0898ee7c
#define SITE_DiskModeController_ShowDisconnected_call 0x08108c04
#define SITE_DiskModeController_ShowLoading_call 0x08107f00
#define SITE_DiskModeExit_PopToMainScreen_call 0x0810b65c
#define SITE_DiskModeModel_GetProperty_slot 0x0898ef2c
#define SITE_DiskModeModel_NotifyProgress_PollMusicLoading_branch 0x0810a564
#define SITE_DiskModeScreenController_HandleTimer_slot 0x0899e234
#define SITE_DiskMode_ClientsAllowEntry_call 0x08108a00
#define SITE_DiskMode_ClientsAllowRequest_call 0x0810b740
#define SITE_Disk_CheckBatteryVoltage_Minimum_word 0x082b2f20
#define SITE_DisplayLayer_SetPlanes_CleanRange_call 0x08115290
#define SITE_DisplayPipe_HandleSyncInterrupt_StartFrame_call 0x081444ac
#define SITE_DisplayPipe_Init_SetGammaTables_call 0x081441bc
#define SITE_DisplayPipe_SetBackgroundColor_slot 0x0898e590
#define SITE_EAppBlocks_Acquire_call 0x0819d6d0
#define SITE_EAppBlocks_Release_call 0x0819d6d8
#define SITE_EQ_ApplySettingsId_slot 0x08990e44
#define SITE_EQ_DspCount_word 0x082735c8
#define SITE_EQ_MenuIds_literal 0x0807bfb0
#define SITE_EQ_NameCount_word 0x081e0fc0
#define SITE_EQ_NameTable_literal 0x081e0ff0
#define SITE_EQ_PreviewCount_word 0x081e0f74
#define SITE_EQ_PreviewTable_literal 0x081e0fa8
#define SITE_EQ_Process_slot 0x089ae0e0
#define SITE_EQ_ProviderCount_word 0x081e1ae8
#define SITE_EQ_Reset_slot 0x089ae0d4
#define SITE_EQ_ResourceCount_word 0x08295420
#define SITE_EQ_ResourceTable_literal 0x082955dc
#define SITE_EQ_SetPreset_Load_call 0x082735dc
#define SITE_EQ_SetRate_Load_call 0x08273610
#define SITE_EQ_SettingsCount_word 0x080bb498
#define SITE_EQ_SettingsIdToDspPreset_entry 0x080b28a0
#define SITE_EQ_SettingsIds_literal 0x080bb4ac
#define SITE_EQ_TrackGuard_word 0x08173b74
#define SITE_EQ_TrackPreset_call 0x08173b80
#define SITE_EULimitConfirmation_ApplyChoice_call 0x08223380
#define SITE_EventManager_ForwardMessage_entry 0x081213a4
#define SITE_Extras_Action_slot 0x0899cc44
#define SITE_FatVolume_Mount_slot 0x08994828
#define SITE_FatVolume_Unmount_slot 0x0899482c
#define SITE_Fat_BuildExtentMap_GetClusterRun_call 0x082d9020
#define SITE_Fat_GrowFile_GetFatEntry_call 0x082dc9ec
#define SITE_Fat_LongNameContinue_call 0x082daf94
#define SITE_Fat_ResolveDirectory_LookupChild_call 0x082d80dc
#define SITE_Fat_ResolveDirectory_OpenRootDirectory_call 0x082d8064
#define SITE_Fat_ResolveDirectory_entry 0x082d800c
#define SITE_Fat_UnmountDrive_InvalidateDriveBuffers_call 0x082d71c0
#define SITE_Fat_WriteFsInfo_WriteSectors_call 0x082d7fd8
#define SITE_FileVolume_DrainAndFlush_Retry_branch 0x0828dce4
#define SITE_FileVolume_DrainAndFlush_entry 0x0828dc30
#define SITE_FixedPool_Allocate_entry 0x08052f6c
#define SITE_FixedPool_Destroy_entry 0x0803e06c
#define SITE_FixedPool_FreeChunk_entry 0x080cd91c
#define SITE_FixedPool_Free_entry 0x0803dfdc
#define SITE_FixedPool_SlotRoundAdd_word 0x080530b4
#define SITE_FixedPool_SlotRoundMask_word 0x080530b8
#define SITE_FontCache_Resolve_FindScaled_call 0x0826ba9c
#define SITE_FontFile_Construct_FT_New_Face_call 0x0819338c
#define SITE_GLAlbumArtView_Draw_slot 0x0899068c
#define SITE_GLAlbumArtView_UseOwnLayer_slot 0x089906c4
#define SITE_GLContext_BeginDraw_SelectFunctions_call 0x0824a580
#define SITE_GLShaderGenerator_Finish_FlushCode_call 0x08239c00
#define SITE_GLTile_DrawBilinear_literal 0x08252ac4
#define SITE_GLTile_DrawNearest_literal 0x08252abc
#define SITE_GLTile_FillPolygon_Tiles 0x08238230
#define SITE_GLTile_FillPolygon_TilesDone 0x08238240
#define SITE_GLTile_FillPolygon_Tiles_branch 0x08237f18
#define SITE_GLTile_FillTriangle_Tiles 0x08238f78
#define SITE_GLTile_FillTriangle_TilesDone 0x08238f88
#define SITE_GLTile_FillTriangle_Tiles_branch 0x08238c50
#define SITE_GLTile_TestDepthSpans_entry 0x0802d5b4
#define SITE_GLTile_TestDepth_entry 0x0802d410
#define SITE_GameArtworkProvider_GetImageLocation_entry 0x0812c8fc
#define SITE_GameArtworkProvider_GetImageLocation_slot 0x0898c834
#define SITE_GameFileService_PerformList_BuildList_call 0x081e5370
#define SITE_GameFileService_PerformOpen_Open_call 0x081e4ee4
#define SITE_GameFileService_PerformOpen_StoreSize_call 0x081e4f24
#define SITE_GameFileService_PerformSeek_Seek_call 0x081e4fb8
#define SITE_GameFiles_BuildPath_entry 0x08096f58
#define SITE_GameInput_ReadWheel_entry 0x082bda94
#define SITE_GameLoader_ReadVerifyAndDecryptExecutable_call 0x0828d44c
#define SITE_GameManifest_InitReader_call 0x080f9418
#define SITE_GameManifest_ReadWithOptionalSignature_entry 0x0825e428
#define SITE_GameMetadata_ImageGetThumbAt_slot 0x08a18ab8
#define SITE_GameSettings_TimeFormatTable_word 0x089d297c
#define SITE_GamesMenuScreenController_Deactivate_slot 0x0899c888
#define SITE_GamesMenu_HandleSelect_MediaArtworkProvider_Stop_call 0x08101100
#define SITE_GamesService_BuildList_entry 0x080f543c
#define SITE_GamesService_GetArtworkId_entry 0x080f5af0
#define SITE_GamesService_GetArtworkPath_entry 0x080f6264
#define SITE_GamesService_GetArtworkStorage_entry 0x080f55cc
#define SITE_GamesService_PlayedString_call 0x080f64a0
#define SITE_GamesService_PlayedTimesString_call 0x080f64ec
#define SITE_GamesService_ResetAfterGame_call 0x080f5974
#define SITE_GamesService_ResetAfterGame_entry 0x080f6918
#define SITE_GamesService_ScanBuiltInRoot_call 0x080f5474
#define SITE_GamesService_ScanDiskRoot_call 0x080f5488
#define SITE_GeniusSliderView_DrawColor_call 0x08196e24
#define SITE_GeniusSliderView_Draw_Fill_call 0x08196d90
#define SITE_GeniusSliderView_Draw_Icon_call 0x08196da0
#define SITE_GeniusSliderView_Draw_Knob_call 0x08196db0
#define SITE_GeniusSliderView_Draw_Well_call 0x08196d70
#define SITE_Genius_CancelAppend_call 0x0821d26c
#define SITE_Genius_DispatchAction_entry 0x0821c0e4
#define SITE_GlobalController_Action_slot 0x0899ffc4
#define SITE_GlyphCache_Build_entry 0x081041a4
#define SITE_GlyphCache_FreeStrike_entry 0x08104bfc
#define SITE_GraniteLayerManager_Update_Commit_call 0x081ceae4
#define SITE_GraniteLayerManager_Update_RequestFrame_call 0x081cebf4
#define SITE_GraphicsContext_ClearRect_call 0x0825adb4
#define SITE_GraphicsContext_DrawUtf8Truncated_entry 0x0825a29c
#define SITE_GraphicsContext_FillRect_call 0x0825ae9c
#define SITE_GraphicsContext_MeasureWrappedUtf8_entry 0x0825a9e0
#define SITE_HardwareEvent_Dispatch_entry 0x081dc214
#define SITE_HardwareEvent_HandleChanges_SignalAutobaud_call 0x08055a54
#define SITE_HeapBuffer_Grow_Resize_call 0x0805237c
#define SITE_HeapBuffer_Grow_entry 0x08052334
#define SITE_HeapBuffer_Resize_entry 0x080523c0
#define SITE_HeapRegionBase_literal 0x0804b478
#define SITE_Heap_AllocateBlock_NextUnlinked_label 0x08192b6c
#define SITE_Heap_AllocateBlock_UnlinkNextSecond_word 0x08192b50
#define SITE_Heap_AllocateBlock_UnlinkNext_word 0x08192b4c
#define SITE_Heap_FreeWithTag_entry 0x080dcb50
#define SITE_Heap_InsertFreeBlock_Abort_call 0x08192da8
#define SITE_Heap_InsertFreeBlock_entry 0x08192d00
#define SITE_Heap_TakeFreeBlock_Abort_call 0x08192950
#define SITE_Heap_TakeFreeBlock_entry 0x08192814
#define SITE_HfsBTreeFile_CatalogNodeCount_word 0x081b5b40
#define SITE_HfsBTreeFile_ExtentsNodeCount_word 0x081b5b3c
#define SITE_HfsVolume_Mount_slot 0x089948d4
#define SITE_HfsVolume_Unmount_slot 0x089948d8
#define SITE_Hfs_HintCacheCount_word 0x08157878
#define SITE_Hibernate_MemoryWindowRestore_call 0x080d25a4
#define SITE_Hibernate_MmuSetup_call 0x080d25a0
#define SITE_HoldSwitch_GetLogicalState_entry 0x0807c010
#define SITE_HoldSwitch_NotifyRawChange_call 0x08055b44
#define SITE_IAPArtwork_SendFormats_DisplayRemote_call 0x081f3c90
#define SITE_IAPArtwork_SendFormats_ExtendedInterface_call 0x0819ec48
#define SITE_IAPArtwork_SendTrackArtworkData_DisplayRemote_call 0x081f3d20
#define SITE_IAPArtwork_SendTrackArtworkData_ExtendedInterface_call 0x081a3230
#define SITE_IAPIncoming_HandleMessage_slot 0x08995cdc
#define SITE_IAP_VerifyDeviceSignatureAlternate_call 0x081893fc
#define SITE_IAP_VerifyDeviceSignatureRSA_call 0x081893a8
#define SITE_IRQ_Dispatch_entry 0x22008150
#define SITE_ITunesDB_AlbumArtist_word 0x0808adcc
#define SITE_ITunesDB_DiscardMhod_call 0x0808b194
#define SITE_ITunesDB_EpisodeNumber_EnsureExtension_call 0x0808b150
#define SITE_ITunesDB_ImportLibrary_call 0x0805d95c
#define SITE_ITunesDB_ImportLocation_call 0x0808ae0c
#define SITE_ITunesDB_ImportPlaylistDataset_RenumberShuffleRanks_call 0x0808a3ec
#define SITE_ITunesDB_ImportPlaylistDataset_call 0x08058f58
#define SITE_ITunesDB_ImportPlaylistOrderIndex_call 0x0808a36c
#define SITE_ITunesDB_ImportTrackDataset_ImportCachedString_call 0x0808b17c
#define SITE_ITunesDB_ImportTrackDataset_call 0x08058f1c
#define SITE_ITunesDB_JumpIndexBytesLimit_word 0x0808a30c
#define SITE_ITunesDB_OrderIndexBytesLimit_word 0x0808a354
#define SITE_ITunesDB_ReadImportBytesLimit_word 0x08068fdc
#define SITE_ITunesDB_SeriesName_EnsureExtension_call 0x0808b12c
#define SITE_ITunesDB_SkipMhod_call 0x0808b1ac
#define SITE_ITunesDB_SortAlbumArtist_word 0x0808ade8
#define SITE_ITunesDB_SortArtist_word 0x0808add0
#define SITE_ITunesDB_TrackHeader_call 0x0808a58c
#define SITE_ITunesUEpisodes_Action_slot 0x089a6900
#define SITE_ITunesUEpisodes_CancelAppend_call 0x08230d6c
#define SITE_IdleClock_Create_literal 0x08280998
#define SITE_IdleClock_Delete_slot 0x089a27f8
#define SITE_IdleClock_Destroy_slot 0x089a27f4
#define SITE_InputWheel_ConsumeMotionAndExtra_entry 0x080d1a78
#define SITE_Input_HandleButton_Filter_call 0x0805698c
#define SITE_InterruptController_SetHandler_literal 0x0802d1cc
#define SITE_KeyboardView_DrawColor_call 0x08203f2c
#define SITE_KeyboardView_Draw_Well_call 0x082041a8
#define SITE_LanguageResourceService_GetResource_slot 0x0898bab4
#define SITE_Layout_PreloadGlyphs_entry 0x081d6624
#define SITE_LcdDevice_UpdateRect_SendRect_call 0x081e99d4
#define SITE_LibraryBrowser_BuildAlbums_slot 0x0898cb94
#define SITE_LibraryBrowser_BuildArtists_slot 0x0898cb90
#define SITE_LibraryBrowser_BuildPodcasts_slot 0x0898cbac
#define SITE_LibraryBrowser_BuildSongs_CountSongs_branch 0x08130e40
#define SITE_LibraryBrowser_BuildSongs_slot 0x0898cb8c
#define SITE_LibraryBrowser_CopySongJumpLabel_ReadSongJumpLabel_call 0x08132dc0
#define SITE_LibraryBrowser_Destroy_entry 0x08133c30
#define SITE_LibraryBrowser_Reset_SelectListIndex_branch 0x08131384
#define SITE_Library_DestroyArtwork_call 0x08039e70
#define SITE_ListView_DrawRow_slot 0x089ae910
#define SITE_ListView_HandleWheel_slot 0x089ae8fc
#define SITE_ListView_InvalidateRow_slot 0x089ae914
#define SITE_ListView_ScrollByWheel_slot 0x089ae924
#define SITE_LoadProgress_Report_entry 0x081f047c
#define SITE_LockConfirmation_HandleMenu_PopToScreen_call 0x08134b28
#define SITE_MP4Parser_ReadEditEndTest_word 0x081bc114
#define SITE_MP4Parser_ReadEditStartTest_word 0x081bc0f4
#define SITE_MP4Parser_SeekAudioTrack_entry 0x081bb188
#define SITE_MP4Parser_SeekEditEndTest_word 0x081bb5e8
#define SITE_MP4Parser_SeekToTime_slot 0x08994a68
#define SITE_MPScrollBarView_DrawImages_Bottom_call 0x081ae53c
#define SITE_MPScrollBarView_DrawImages_Center_call 0x081ae5fc
#define SITE_MPScrollBarView_DrawImages_Top_call 0x081ae4e0
#define SITE_MPScrollBarView_DrawImages_slot 0x08994110
#define SITE_MainMenu_Index_call 0x081d2214
#define SITE_MainMenu_Toggle_call 0x081d225c
#define SITE_Main_Action_slot 0x089a4c9c
#define SITE_Main_SecondaryAction_slot 0x089a8fa4
#define SITE_MarqueeTextView_DrawColor_call 0x081a8f0c
#define SITE_MarqueeTextView_Draw_CopyVisibleRect_call 0x081a8f38
#define SITE_MarqueeTextView_Draw_CopyWrappedRect_call 0x081a8f98
#define SITE_MarqueeTextView_Draw_slot 0x0899361c
#define SITE_MarqueeTextView_SetText_GetUtf8_call 0x081a8ac8
#define SITE_MeCCADecoder_StreamControllerFirst_call 0x2200621c
#define SITE_MeCCADecoder_StreamControllerSecond_call 0x22006590
#define SITE_MeCCATrackLoader_OpenUpcoming_slot 0x089aa4f8
#define SITE_MeCCATrackLoader_PlayIndex_slot 0x089aa490
#define SITE_MeCCATrackLoader_StartStream_slot 0x089aa4f0
#define SITE_MeCCA_SubmitFrame_ALACImageFirst_call 0x0809ad70
#define SITE_MeCCA_SubmitFrame_ALACImageSecond_call 0x0809aed8
#define SITE_MediaArtworkProvider_GetSlotArtwork_entry 0x081ac834
#define SITE_MediaArtworkProvider_LoadShowcases_ExitDiskMode_call 0x0810b5ec
#define SITE_MediaArtworkProvider_LoadShowcases_entry 0x081ad33c
#define SITE_MediaBrowser_AccumulateArtistGroup_CompareAlbum_call 0x080c6dc8
#define SITE_MediaBrowser_AccumulateArtistGroup_CompareArtist_call 0x080c6cb8
#define SITE_MediaBrowser_AlbumFilterCompare_call 0x080d7c90
#define SITE_MediaBrowser_AlbumFilterEmptyBranch_word 0x080d7c60
#define SITE_MediaBrowser_AlbumFilter_field 0x080d7c54
#define SITE_MediaBrowser_AlbumFilter_state 0x080d7c40
#define SITE_MediaBrowser_ArtistFilterCompare_call 0x080d7bd8
#define SITE_MediaBrowser_ArtistFilterEmptyBranch_word 0x080d7ba8
#define SITE_MediaBrowser_ArtistFilter_field 0x080d7b9c
#define SITE_MediaBrowser_ArtistFilter_state 0x080d7b88
#define SITE_MediaBrowser_BuildAlbums_RefreshCounts_call 0x08106814
#define SITE_MediaBrowser_BuildAlbums_SecondaryInit_call 0x08133bb4
#define SITE_MediaBrowser_BuildArtists_RefreshCounts_call 0x08106808
#define SITE_MediaBrowser_BuildArtists_SecondaryInit_call 0x08133bac
#define SITE_MediaBrowser_BuildArtists_entry 0x08048fe8
#define SITE_MediaBrowser_BuildCompilationAlbums_Merged_call 0x08049188
#define SITE_MediaBrowser_BuildCompilationAlbums_RefreshCounts_call 0x08106840
#define SITE_MediaBrowser_BuildGroupedValues_Albums_call 0x08048fc8
#define SITE_MediaBrowser_BuildGroupedValues_CompareUtf16_call 0x080823dc
#define SITE_MediaBrowser_BuildGroupedValues_Compilations_call 0x08049098
#define SITE_MediaBrowser_BuildGroupedValues_Composers_call 0x080490cc
#define SITE_MediaBrowser_BuildGroupedValues_Genres_call 0x080492a0
#define SITE_MediaBrowser_BuildGroupedValues_MergedAlbums_call 0x08049138
#define SITE_MediaBrowser_BuildSongs_GetOrderMode_call 0x0807b8d4
#define SITE_MediaBrowser_BuildSongs_OrderFlag_word 0x0807b8e0
#define SITE_MediaBrowser_CachedStateBranch_word 0x080d7ab8
#define SITE_MediaBrowser_ClearArtists_entry 0x0804e850
#define SITE_MediaBrowser_CompilationAlbumsEmptyBranch_word 0x080d7cb8
#define SITE_MediaBrowser_CompilationAlbums_field 0x080d7cb0
#define SITE_MediaBrowser_CompilationAlbums_state 0x080d7c9c
#define SITE_MediaBrowser_ComposerFilterEmptyBranch_word 0x080d7c04
#define SITE_MediaBrowser_ComposerFilter_field 0x080d7bf8
#define SITE_MediaBrowser_ComposerFilter_state 0x080d7be4
#define SITE_MediaBrowser_CopyMatchingEntries_CopyEntryAtPosition_call 0x0803c0c4
#define SITE_MediaBrowser_CopyMatchingEntries_ReleaseStringCaches_branch 0x0803c104
#define SITE_MediaBrowser_CountPodcastRows_BuildPodcastRows_call 0x0804933c
#define SITE_MediaBrowser_CountSongs_BuildSongs_call 0x080493f0
#define SITE_MediaBrowser_ExcludeCompilations_field 0x080d7ce0
#define SITE_MediaBrowser_ExcludeCompilations_state 0x080d7ccc
#define SITE_MediaBrowser_ExcludeKindsEmptyBranch_word 0x080d7e14
#define SITE_MediaBrowser_ExcludeKinds_field 0x080d7e0c
#define SITE_MediaBrowser_ExcludeKinds_state 0x080d7df8
#define SITE_MediaBrowser_FindSongRowByDbid_BuildSongs_call 0x0804a060
#define SITE_MediaBrowser_GenreFilterEmptyBranch_word 0x080d7b3c
#define SITE_MediaBrowser_ITunesUGroupFilterEmptyBranch_word 0x080d7d78
#define SITE_MediaBrowser_ITunesUList_field 0x080d7d60
#define SITE_MediaBrowser_ITunesUList_state 0x080d7d4c
#define SITE_MediaBrowser_IncludeKindsEmptyBranch_word 0x080d7dd0
#define SITE_MediaBrowser_IncludeKinds_field 0x080d7dc8
#define SITE_MediaBrowser_IncludeKinds_state 0x080d7db4
#define SITE_MediaBrowser_PodcastGroupFilterEmptyBranch_word 0x080d7d24
#define SITE_MediaBrowser_PodcastListBranch_word 0x080d7d14
#define SITE_MediaBrowser_ReadAlbumJumpLabel_entry 0x08047aa0
#define SITE_MediaBrowser_ReadArtistJumpLabel_entry 0x08047bc8
#define SITE_MediaBrowser_ReadArtistName_entry 0x08047b54
#define SITE_MediaBrowser_ReadSongJumpLabel_entry 0x0804860c
#define SITE_MediaBrowser_SeasonFilter_field 0x080d7ea8
#define SITE_MediaBrowser_SeasonFilter_state 0x080d7e94
#define SITE_MediaBrowser_SelectListIndex_entry 0x0805b8a0
#define SITE_MediaBrowser_SeriesNameFilterEmptyBranch_word 0x080d7e58
#define SITE_MediaBrowser_SeriesNameFilter_field 0x080d7e4c
#define SITE_MediaBrowser_SeriesNameFilter_state 0x080d7e38
#define SITE_MediaFile_GetPosition_GetPosition_call 0x081eb144
#define SITE_MediaFile_GetSize_GetSize_call 0x081eb0a8
#define SITE_MediaFile_Open_Open_call 0x081eb1ac
#define SITE_MediaFile_Seek_Seek_call 0x081eb2d8
#define SITE_MediaListController_AddSelectionToOnTheGo_MapVisibleRow_call 0x0820f908
#define SITE_MediaListController_DispatchAction_entry 0x0820f5a4
#define SITE_MediaListController_HandleHilite_MapVisibleRow_call 0x0820f76c
#define SITE_MediaListController_HandlePlayPause_MapVisibleRow_call 0x0820fc38
#define SITE_MediaListController_HandleSelect_MapVisibleRow_call 0x0820f7c0
#define SITE_MediaListController_HandleShowContextualMenu_MapVisibleRow_call 0x082102e4
#define SITE_MediaListController_HandleShowContextualMenu_entry 0x082102b0
#define SITE_MediaListSelection_Destroy_call 0x0816d4fc
#define SITE_MediaListSelection_Destroy_slot 0x08990c5c
#define SITE_MediaListSelection_IndexedProperty_slot 0x08990cdc
#define SITE_MediaListSelection_Property_slot 0x08990cc0
#define SITE_MediaListSelection_SelectArtworkSource_call 0x08169e30
#define SITE_MediaList_AddRecordEntry_LinkEntryAfterCursor_call 0x080311dc
#define SITE_MediaList_AddRecordEntry_Notifier_Post_call 0x080311f8
#define SITE_MediaList_BuildOrderIndex_SortOrderIndex_call 0x080d4450
#define SITE_MediaList_CopyEntryTree_LinkEntryAfterCursor_call 0x080c6b58
#define SITE_MediaList_CopyEntryTree_Notifier_Post_call 0x080c6be0
#define SITE_MediaList_Destroy_entry 0x0803e300
#define SITE_MediaList_GetEntryOrderIndex_entry 0x080497ac
#define SITE_MediaList_OnTheGoAdd_call 0x0820f9cc
#define SITE_MediaList_PostAdded_call 0x0808a424
#define SITE_MediaParserFactory_Create_TypeFromPath_call 0x08200074
#define SITE_MediaParser_TypeFromPathLowercase_word 0x0808718c
#define SITE_MediaPlayer_AdvanceTrack_RecordStop_call 0x08172bfc
#define SITE_MediaPlayer_AdvanceTrack_SetCurrentIndex_call 0x08172ba4
#define SITE_MediaPlayer_FinishCurrentTrack_RecordStop_call 0x08173254
#define SITE_MediaPlayer_HandlePlaybackEvent_entry 0x08172894
#define SITE_MediaPlayer_PlayBrowserSelection_CreatePlaybackList_call 0x08170ce8
#define SITE_MediaPlayer_PlayBrowserSelection_GetOrderFlagSingle_call 0x08170d3c
#define SITE_MediaPlayer_PlayBrowserSelection_GetOrderFlag_call 0x08170d00
#define SITE_MediaPlayer_PlayBrowserSelection_GetOrderModeSingle_call 0x08170d48
#define SITE_MediaPlayer_PlayBrowserSelection_GetOrderMode_call 0x08170d0c
#define SITE_MediaPlayer_PostEvent_entry 0x08172420
#define SITE_MediaPlayer_PostVolumeExposureLimitEvent_word 0x080cfe74
#define SITE_MediaPlayer_ReadAheadMinSet_word 0x0822c948
#define SITE_MediaPlayer_ReadAheadMinTest_word 0x0822c944
#define SITE_MediaPlayer_RebuildPlaybackListFromBrowser_CreatePlaybackList_call 0x0816f3c0
#define SITE_MediaPlayer_RebuildPlaybackListFromBrowser_GetOrderFlag_call 0x0816f3c8
#define SITE_MediaPlayer_RebuildPlaybackListFromBrowser_GetOrderMode_call 0x0816f3d4
#define SITE_MediaPlayer_ToggleStopped_call 0x08170360
#define SITE_MediaStream_Fill_LoadParser_word 0x081db824
#define SITE_MediaStream_Open_CreateParser_call 0x081d9074
#define SITE_MediaStream_ReserveBlocks_CountFileBlocks_call 0x081da748
#define SITE_MediaStream_Seek_slot 0x08996c00
#define SITE_MediaTrack_RecordCompletedPlay_entry 0x08173924
#define SITE_MenuItem_SetVisible_branch 0x0827e3a8
#define SITE_MenuRowBitmapView_Blit_call 0x081913b8
#define SITE_MenuRowBitmapView_TileBlit_call 0x0819136c
#define SITE_Model_Notify_entry 0x08268cf8
#define SITE_Movies_Action_slot 0x089a3a94
#define SITE_Movies_SecondaryContextMenu_slot 0x089a7b14
#define SITE_Movies_ShowContextMenu_slot 0x089a3ac8
#define SITE_MusicLoadingTask_Run_LoadDatabases_call 0x081aec20
#define SITE_MusicLoadingTask_Run_StartGlyphPreload_call 0x081aec38
#define SITE_MusicLoadingTask_Run_slot 0x0899417c
#define SITE_MusicMenu_Apply_call 0x081e3f48
#define SITE_MusicMenu_Index_call 0x081dd6dc
#define SITE_MusicMenu_Toggle_call 0x081dd724
#define SITE_MusicNowPlaying_AfterScrub_call 0x08213dbc
#define SITE_MusicNowPlaying_SkipSlider_call 0x082141b0
#define SITE_MusicNowPlaying_SliderReady_call 0x082142cc
#define SITE_Music_Action_slot 0x089a940c
#define SITE_Music_SecondaryAction_slot 0x089a507c
#define SITE_NavigatorAction_PopToScreen_call 0x08129bc4
#define SITE_Navigator_PopControllers_Enter_call 0x08104fd0
#define SITE_Navigator_PopControllers_Leave_call 0x08104eac
#define SITE_Navigator_PopUntilScreen_slot 0x08989314
#define SITE_Navigator_Push_Cover_call 0x081051b0
#define SITE_Navigator_Push_Enter_call 0x08105214
#define SITE_Navigator_Push_slot 0x089892c4
#define SITE_NestedPlaylists_CancelAppend_call 0x0822ffb8
#define SITE_NestedPlaylists_DispatchAction_entry 0x0822ea1c
#define SITE_NestedVideoPlaylists_Action_slot 0x089a6d10
#define SITE_NotesService_HandleEvent_slot 0x089aed08
#define SITE_NowPlayingModel_Property_slot 0x08998708
#define SITE_NowPlaying_Action_slot 0x0899be50
#define SITE_NowPlaying_AssignEvents_call 0x083a2e7c
#define SITE_NowPlaying_CancelAppend_call 0x0821526c
#define SITE_NowPlaying_ClearEvents_call 0x083a2e84
#define SITE_NowPlaying_SecondaryAction_slot 0x089a2e00
#define SITE_OnTheGo_AddBrowserSelection_AddToOnTheGo_call 0x0810960c
#define SITE_OnTheGo_AddSelection_BuildSongs_call 0x0807c868
#define SITE_OnTheGo_AddSelection_GetOrderModeAllPlayer_call 0x0807c8e0
#define SITE_OnTheGo_AddSelection_GetOrderModeAll_call 0x0807c89c
#define SITE_OnTheGo_AddSelection_GetOrderMode_call 0x0807c7dc
#define SITE_OptionBarView_DrawClipped_slot 0x08997a34
#define SITE_OptionBarView_DrawColor_call 0x081e0930
#define SITE_OptionBarView_Draw_Thumb_call 0x081e08b4
#define SITE_OptionBarView_Draw_Well_call 0x081e08a4
#define SITE_PMU_BacklightLevel_literal 0x08363eb4
#define SITE_PMU_BacklightMaxLevel_literal 0x08363eb0
#define SITE_PMU_ReadRegisters_Address_word 0x08363dfc
#define SITE_PMU_SetBacklightLevel_MinLevel_word 0x08363e7c
#define SITE_PMU_WriteRegisters_Address_word 0x08363f88
#define SITE_Panic_entry 0x0803930c
#define SITE_PhotosMenu_BrowseAlbum_Index_call 0x08193650
#define SITE_PhotosMenu_HiliteAlbum_Index_call 0x081936cc
#define SITE_PhotosMenu_PlayPause_Index_call 0x08193560
#define SITE_Photos_Action_slot 0x0899f4d4
#define SITE_Photos_SecondaryAction_slot 0x08992874
#define SITE_PlayCounts_Read_call 0x0805dd88
#define SITE_PlayCounts_Write_PrepareDiskMode_call 0x0805dff0
#define SITE_PlayCounts_Write_SaveAll_call 0x080638f4
#define SITE_PodcastEpisodes_Action_slot 0x089a67a0
#define SITE_PodcastEpisodes_CancelAppend_call 0x08230a10
#define SITE_Podcasts_Action_slot 0x089a4dd0
#define SITE_Podcasts_MapVisibleRow_slot 0x089a4dec
#define SITE_Podcasts_SecondaryAction_slot 0x089a90d4
#define SITE_PowerController_HandleEnteringSleep_GetInstance_call 0x0819b898
#define SITE_PowerStatusView_DrawClipped_slot 0x08992994
#define SITE_PowerStatusView_FitChildren_slot 0x089929a8
#define SITE_PowerStatusView_Refresh_slot 0x089929f8
#define SITE_Power_EnterLightSleep_SignalUartInit_call 0x0805d234
#define SITE_PreferencesService_SetTimeZone_entry 0x08165048
#define SITE_PreferencesService_SyncFromFile_call 0x0810c10c
#define SITE_Preferences_FlushIfDirty_call 0x0806392c
#define SITE_Preferences_LoadFile_call 0x08058808
#define SITE_ProgressBarStyle8_DrawMarkers_slot 0x0899acbc
#define SITE_ProgressBarStyle8_Draw_Thumb_call 0x08209920
#define SITE_ProgressBarStyle8_Draw_slot 0x0899abf8
#define SITE_ProgressBar_DrawMarkers_slot 0x0899a514
#define SITE_ProgressBar_Draw_Thumb_call 0x08205cf0
#define SITE_ProgressBar_Draw_slot 0x0899a450
#define SITE_ProgressBar_MarkerBlit_call 0x08205180
#define SITE_QuickScrollList_PrepareWheel_slot 0x089ae92c
#define SITE_QuickScrollList_ScrollByWheel_slot 0x089ae930
#define SITE_QuickScrollList_StepGroup_ClassifyBackKey_call 0x0827ccb8
#define SITE_QuickScrollList_StepGroup_ClassifyBack_call 0x0827cca0
#define SITE_QuickScrollList_StepGroup_ClassifyProbe_call 0x0827ccfc
#define SITE_QuickScrollList_StepGroup_ClassifyStart_call 0x0827cc38
#define SITE_QuickScrollList_StepGroup_ClassifyWalk_call 0x0827cd68
#define SITE_QuickScrollList_Update_ClassifyLabel_call 0x0827e474
#define SITE_QuickScrollList_Update_SetText_call 0x0827e4f0
#define SITE_QuickScrollList_Update_ShowDigitsImage_call 0x0827e4a0
#define SITE_QuickScrollModel_AddGlyphs_Derived_slot 0x0898f2bc
#define SITE_QuickScrollModel_AddGlyphs_slot 0x0898f210
#define SITE_RGB565_ToYuv420_entry 0x080d95f0
#define SITE_RTC_SetDateTime_entry 0x0808d7bc
#define SITE_RTC_SetZoneOffsets_entry 0x080d15bc
#define SITE_RTC_WriteClock_entry 0x0805c5f0
#define SITE_RegionalVolumeResult_word 0x0804b188
#define SITE_RemoteUI_Activate_MediaArtworkProvider_Stop_call 0x080f4250
#define SITE_RemoteUI_SetActive_slot 0x0898be00
#define SITE_ResistorAccessoryTask_Run_Init_call 0x080bee90
#define SITE_ResistorAccessoryTask_Run_PostEvent_call 0x080bee04
#define SITE_ResistorAccessoryTask_Run_Rearm_call 0x080bee6c
#define SITE_ResistorAccessoryTask_Run_StartAutobaud_call 0x080beea0
#define SITE_ResourceBank_InitOverrides_call 0x081c7ea8
#define SITE_ResourceBank_NextTemplate_call 0x081af75c
#define SITE_ResourceBlockList_AppendBorrowedBlock_call 0x0817a88c
#define SITE_ResourceScreen_Deactivate_slot 0x0899d4ec
#define SITE_RootView_Composite_slot 0x0898aa14
#define SITE_RuntimeHeapBase_literal 0x0807c048
#define SITE_Runtime_ReportUncaughtException_entry 0x0825de34
#define SITE_Runtime_ReportUncaughtException_slot 0x08a18260
#define SITE_SCSI_RequestMedium_call 0x08156610
#define SITE_SbitFont_BuildGlyphs_slot 0x089af034
#define SITE_SbitFont_GetGlyphSet_slot 0x089af040
#define SITE_ScalableFont_BuildGlyphs_slot 0x0898bb08
#define SITE_ScalableFont_Close_entry 0x08123670
#define SITE_ScalableFont_GetGlyphIndex_slot 0x0898baf4
#define SITE_ScalableFont_GetGlyphMetrics_slot 0x0898baf8
#define SITE_ScalableFont_GetGlyphSet_slot 0x0898bb14
#define SITE_ScalableFont_Init_entry 0x0812380c
#define SITE_ScalableFont_Open_entry 0x081235d4
#define SITE_ScalableFont_RenderGlyph_slot 0x0898bb28
#define SITE_ScreenController_Enter_Activate_call 0x0810321c
#define SITE_ScreenController_Leave_Deactivate_call 0x0810314c
#define SITE_ScsiDiskMedia_HandlePowerEvent_InitAndOpen_branch 0x08130c0c
#define SITE_SearchController_Activate_ResetBrowser_call 0x08125c24
#define SITE_SearchController_AddRowToOnTheGo_ResetBrowser_call 0x08126690
#define SITE_SearchController_Deactivate_entry 0x08125d20
#define SITE_SearchController_PlayRow_ResetBrowser_call 0x0812679c
#define SITE_SearchService_Prepare_Create_call 0x08129288
#define SITE_SearchService_Prepare_ModulePrepare_branch 0x080f8ec8
#define SITE_SearchService_Prepare_ModuleReload_call 0x080f8e0c
#define SITE_SearchService_Prepare_entry 0x08128124
#define SITE_SearchService_ResetBrowser_Create_call 0x08129280
#define SITE_SearchService_ResetBrowser_Prepare_call 0x08128178
#define SITE_SelectionBar_Gradient_literal 0x08263e14
#define SITE_SelectionBar_StyleBranch_word 0x08263704
#define SITE_SelectionBar_TopLine_literal 0x08263e10
#define SITE_SerialAccessory_ParseRing_call 0x080c096c
#define SITE_SerialAccessory_Run_Init_call 0x080c085c
#define SITE_SerialAccessory_Run_StartAutobaud_call 0x080c086c
#define SITE_SerialRing_Pop_call 0x080c14a8
#define SITE_SerialRing_Push_call 0x0808e268
#define SITE_SerialTransport_DeliverFrame_call 0x080c09b4
#define SITE_SerialTransport_ReceiveFrame_slot 0x0898e560
#define SITE_SerialTransport_Send_slot 0x0898e548
#define SITE_Serial_HandleInterrupt_branch 0x082a9670
#define SITE_Serial_InterruptEntry_literal 0x0804d654
#define SITE_Serial_WritePort1_call 0x08143ad0
#define SITE_SettingsBacklight_ShowPreview_SetBacklightPreviewIndex_call 0x08208a28
#define SITE_SettingsEQ_ShowPreview_SetPreviewIndex_call 0x081346b0
#define SITE_SettingsMainMenu_Action_slot 0x089a00f4
#define SITE_SettingsMainMenu_SecondaryAction_slot 0x08996280
#define SITE_SettingsMenuListScreenController_Deactivate_slot 0x089a3bd0
#define SITE_SettingsModel_ApplyLanguage_Stored_call 0x081e3928
#define SITE_SettingsModel_GetLanguageName_call 0x081e32c8
#define SITE_SettingsModel_GetPackedLanguageCode_entry 0x081e3b4c
#define SITE_SettingsModel_LanguageCount_word 0x081e1d9c
#define SITE_SettingsModel_ResetAllSettings_call 0x08212844
#define SITE_SettingsModel_ResetMainMenu_entry 0x081e1024
#define SITE_SettingsModel_ResetMusicMenu_entry 0x081e1134
#define SITE_SettingsModel_SetLanguage_Stored_call 0x081e22c0
#define SITE_SettingsModel_SetLanguage_entry 0x081e226c
#define SITE_SettingsMusicMenu_Action_slot 0x089a05bc
#define SITE_SettingsMusicMenu_SecondaryAction_slot 0x08997094
#define SITE_Settings_Action_slot 0x089a3bf4
#define SITE_Settings_HandleLanguage_SetLanguage_call 0x0821e380
#define SITE_Settings_IndexedProperty_slot 0x08997b7c
#define SITE_Settings_Property_slot 0x08997b60
#define SITE_Settings_SecondaryAction_slot 0x089a7c3c
#define SITE_Settings_ShowBacklightTimer_SetBacklightPreviewIndex_call 0x0821e51c
#define SITE_SilverGlobalController_MikeyCenterDoubleClick_HandleNext_call 0x081c6334
#define SITE_SilverGlobalController_MikeyCenterTripleClick_HandlePrevious_call 0x081c6364
#define SITE_SleepService_HandleTimer_call 0x082806c0
#define SITE_Sleep_Idle_call 0x0819b32c
#define SITE_Sleep_Request_call 0x0819bba8
#define SITE_SongArtworkProvider_GetArtworkId_slot 0x089996f8
#define SITE_SongArtworkProvider_GetCount_slot 0x089996f4
#define SITE_SongList_CancelAppend_call 0x082195ec
#define SITE_SongList_DispatchAction_entry 0x08218b24
#define SITE_SongRecord_GetFullPath_CreateFileRecord_call 0x080cc3e0
#define SITE_SongRecord_GetFullPath_ItemFile_call 0x080d804c
#define SITE_SongRecord_GetFullPath_ItemMfil_call 0x080d8088
#define SITE_SongRecord_GetFullPath_Lookup_call 0x080da228
#define SITE_SongRecord_GetFullPath_VoiceMemo_call 0x080482a8
#define SITE_SongRecord_StorePath_call 0x080da144
#define SITE_SongText_CompareByWeight_CompareWeights_call 0x08060b34
#define SITE_StarView_Draw_Empty_call 0x0817ba80
#define SITE_StarView_Draw_Filled_call 0x0817ba2c
#define SITE_StarView_Draw_slot 0x08991204
#define SITE_StreamController_GetIramThunk_literal 0x2200379c
#define SITE_Surface_CopyRect_BlendAlpha_call 0x080e6be8
#define SITE_Surface_CopyRect_ConvertFormat_call 0x080e6fb8
#define SITE_Surface_CopyRect_CopyRows_call 0x080e6c18
#define SITE_Surface_FillRect_FillRows_call 0x08069bf4
#define SITE_SvcVector_Dispatch_call 0x0802dd1c
#define SITE_SysInfo_AIFFMaximumBitDepth_call 0x08145a48
#define SITE_SysInfo_AIFFMaximumSampleRate_call 0x08145a34
#define SITE_SysInfo_AudioCodecs_CloseDict_call 0x08145cfc
#define SITE_SysInfo_WAVMaximumBitDepth_call 0x08145b34
#define SITE_SysInfo_WAVMaximumSampleRate_call 0x08145b20
#define SITE_SysInfo_XmlCapacity_word 0x08147a04
#define SITE_SystemUI_HandleEvent_TimerStart_call 0x0810c25c
#define SITE_SystemUI_HandleHoldChange_call 0x0810af14
#define SITE_System_Create_MountFileSystem_call 0x0804da28
#define SITE_System_PrepareDiskMode_FontCacheCloseAll_call 0x0805e180
#define SITE_System_PrepareDiskMode_ReleaseVolumes_call 0x0805e188
#define SITE_System_PrepareDiskMode_TrackDataCreate_call 0x0805e0f8
#define SITE_System_PrepareDiskMode_TrackDataDestroy_call 0x0805e0e0
#define SITE_System_SaveAll_ExitDiskMode_call 0x0810b684
#define SITE_System_SaveAll_PlaybackEvent_call 0x08172988
#define SITE_System_SaveAll_PrepareDiskMode_call 0x0805e000
#define SITE_TVEpisodes_Action_slot 0x089a5c60
#define SITE_TVEpisodes_SecondaryContextMenu_slot 0x089aa080
#define SITE_TVEpisodes_ShowContextMenu_slot 0x089a5c94
#define SITE_TemplateView_SetShown_slot 0x089978c4
#define SITE_TextView_DrawColor_call 0x082872a8
#define SITE_TextView_DrawString_entry 0x082883f8
#define SITE_TextView_DrawTextLayout_MeasureWrapped_call 0x08287384
#define SITE_TextView_DrawTextLayout_call 0x082884a8
#define SITE_TextView_DrawTextWithColor_call 0x08288514
#define SITE_TextView_Draw_slot 0x089af0f0
#define SITE_TextView_EngravedColor_call 0x0828844c
#define SITE_Text_DrawLine_entry 0x08259b88
#define SITE_Text_FitWidth_entry 0x0809cc74
#define SITE_Text_MeasureCharacters_entry 0x080703b8
#define SITE_TimeZone_IsDSTActive_GetOffsetMinutes_call 0x080f50b4
#define SITE_TitleClock_GetResource_slot 0x08993188
#define SITE_TrackCount_0803b2d8_word 0x0803b2d8
#define SITE_TrackCount_0803bf9c_word 0x0803bf9c
#define SITE_TrackCount_0803c9bc_word 0x0803c9bc
#define SITE_TrackCount_0804789c_word 0x0804789c
#define SITE_TrackCount_0804793c_word 0x0804793c
#define SITE_TrackCount_08047970_word 0x08047970
#define SITE_TrackCount_08047c7c_word 0x08047c7c
#define SITE_TrackCount_08048e08_word 0x08048e08
#define SITE_TrackCount_08048e48_word 0x08048e48
#define SITE_TrackCount_08049070_word 0x08049070
#define SITE_TrackCount_08049368_word 0x08049368
#define SITE_TrackCount_08049938_word 0x08049938
#define SITE_TrackCount_080499c4_word 0x080499c4
#define SITE_TrackCount_0804a180_word 0x0804a180
#define SITE_TrackCount_08051eb8_word 0x08051eb8
#define SITE_TrackCount_080562f0_word 0x080562f0
#define SITE_TrackCount_080586c0_word 0x080586c0
#define SITE_TrackCount_080587b0_word 0x080587b0
#define SITE_TrackCount_08059788_word 0x08059788
#define SITE_TrackCount_0805cb04_word 0x0805cb04
#define SITE_TrackCount_0805cf70_word 0x0805cf70
#define SITE_TrackCount_0806294c_word 0x0806294c
#define SITE_TrackCount_080637d4_word 0x080637d4
#define SITE_TrackCount_08063834_word 0x08063834
#define SITE_TrackCount_0807b8b8_word 0x0807b8b8
#define SITE_TrackCount_0807b8f0_word 0x0807b8f0
#define SITE_TrackCount_0807c87c_word 0x0807c87c
#define SITE_TrackCount_08082248_word 0x08082248
#define SITE_TrackCount_08082280_word 0x08082280
#define SITE_TrackCount_080822a8_word 0x080822a8
#define SITE_TrackCount_0808232c_word 0x0808232c
#define SITE_TrackCount_08089058_word 0x08089058
#define SITE_TrackCount_0808905c_word 0x0808905c
#define SITE_TrackCount_0808909c_word 0x0808909c
#define SITE_TrackCount_080890a4_word 0x080890a4
#define SITE_TrackCount_080890a8_word 0x080890a8
#define SITE_TrackCount_080890b0_word 0x080890b0
#define SITE_TrackCount_08092e24_word 0x08092e24
#define SITE_TrackCount_08092e28_word 0x08092e28
#define SITE_TrackCount_080931b0_word 0x080931b0
#define SITE_TrackCount_080931b4_word 0x080931b4
#define SITE_TrackCount_0809cdc0_word 0x0809cdc0
#define SITE_TrackCount_0809cdc4_word 0x0809cdc4
#define SITE_TrackCount_0809cdd4_word 0x0809cdd4
#define SITE_TrackCount_0809cddc_word 0x0809cddc
#define SITE_TrackCount_0809cde0_word 0x0809cde0
#define SITE_TrackCount_0809cde8_word 0x0809cde8
#define SITE_TrackCount_0809f69c_word 0x0809f69c
#define SITE_TrackCount_080b3460_word 0x080b3460
#define SITE_TrackCount_080b3dcc_word 0x080b3dcc
#define SITE_TrackCount_080b3dec_word 0x080b3dec
#define SITE_TrackCount_080bf914_word 0x080bf914
#define SITE_TrackCount_080bf9b8_word 0x080bf9b8
#define SITE_TrackCount_080d16b4_word 0x080d16b4
#define SITE_TrackCount_080d16b8_word 0x080d16b8
#define SITE_TrackCount_080d43cc_word 0x080d43cc
#define SITE_TrackCount_081087e8_word 0x081087e8
#define SITE_TrackCount_0810897c_word 0x0810897c
#define SITE_TrackCount_0816ebc4_word 0x0816ebc4
#define SITE_TrackCount_0829c884_word 0x0829c884
#define SITE_TrackData_ArtworkId_word 0x0808a868
#define SITE_TrackData_CreateFileRecord_GetStat_call 0x0805f7b8
#define SITE_TrackData_DestroyStorage_call 0x0803e650
#define SITE_TrackLoader_OpenUpcoming_OpenStream_call 0x081f7a28
#define SITE_UART_ServiceInterrupts_BadCount_call 0x08364a08
#define SITE_UART_ServiceInterrupts_FrameError_call 0x083648f0
#define SITE_UART_WriteBytes_call 0x080cf7c8
#define SITE_UIEventMap_Assign_entry 0x083b8e00
#define SITE_UIEventMap_Merge_entry 0x080d929c
#define SITE_UIEventMap_ReadStream_entry 0x082a191c
#define SITE_UITask_StackShift_word 0x081391dc
#define SITE_UI_AnimateSharedInstance_AnimateListClips_call 0x08176ffc
#define SITE_UI_AnimateSharedInstance_HoldLinkedWindow_call 0x08176ee4
#define SITE_UI_AnimateSharedInstance_HoldWindow_call 0x08176f48
#define SITE_UI_AnimateViewEdge_CreateAnimation_call 0x081773b4
#define SITE_UI_CompositeRoots_call 0x08288c18
#define SITE_UI_ControllerEventsGet_call 0x081d634c
#define SITE_UI_CreateTemplateFromResource_entry 0x081df580
#define SITE_UI_DisplayPreparedLayout_NotifyLayoutChanged_call 0x081747c0
#define SITE_UI_DisplayPreparedLayout_call 0x08175208
#define SITE_UI_FinishTransition_NotifyLayoutChanged_call 0x08179a38
#define SITE_UI_LayoutEventsGet_call 0x081d62b4
#define SITE_UI_LoadLayoutEvents_call 0x081d63f8
#define SITE_UI_PreloadScreenGlyphs_BuildNormal_call 0x081af48c
#define SITE_UI_PreloadScreenGlyphs_BuildPermanent_call 0x081af3d0
#define SITE_UI_ProcessMessage_call 0x08288b98
#define SITE_UI_RunMessageLoop_AfterComposite_call 0x08288c20
#define SITE_UI_RunMessageLoop_BeforeComposite_call 0x08288c14
#define SITE_UI_RunMessageLoop_CommitLcd_call 0x08288c3c
#define SITE_UI_RunMessageLoop_CommitTv_call 0x08288c48
#define SITE_UI_RunMessageLoop_IsGameActive_call 0x08288c28
#define SITE_UI_RunMessageLoop_SetPeriod_call 0x08288acc
#define SITE_UI_RunMessageLoop_StartTimer_call 0x08288bd4
#define SITE_UI_RunMessageLoop_WaitTick_call 0x08288bcc
#define SITE_UI_SlideEaseExponent_word 0x082a5e98
#define SITE_UI_TemplateEventsGet_call 0x081d6218
#define SITE_UI_TransitionToLayout_Boost_call 0x0817524c
#define SITE_UI_TransitionToLayout_FinishRunningAnimations_call 0x08175254
#define SITE_UI_TransitionToLayout_entry 0x0817518c
#define SITE_USBHIDTransport_SendFramedBytes_slot 0x08996b64
#define SITE_USBHID_Activate_slot 0x08996b38
#define SITE_USBHID_Deactivate_slot 0x08996b3c
#define SITE_USBHID_HandleControlWrite_slot 0x08996b4c
#define SITE_USBHID_SendFramedBytes_slot 0x08996b54
#define SITE_USBMSC_ProcessCommandBlockWrapper_call 0x08156640
#define SITE_USB_ContinueControlWrite_call 0x0828b1e0
#define SITE_USB_DispatchControlRead_call 0x0828a48c
#define SITE_USB_DispatchNoDataRequest_call 0x0828a458
#define SITE_USB_GetControlWriteBuffer_call 0x0828a434
#define SITE_USB_HandleStandardDeviceRead_call 0x0828a828
#define SITE_USB_HandleVendorDeviceRead_call 0x0828a820
#define SITE_USB_RunDeviceLoop_call 0x0813e634
#define SITE_USB_SelectConfigurationOrder_call 0x0813e624
#define SITE_Videos_Action_slot 0x089a9da8
#define SITE_Videos_SecondaryAction_slot 0x089a59b4
#define SITE_View_BackgroundFill_call 0x082636b4
#define SITE_View_DeleteWindow_InvalidateRect_branch 0x082647a4
#define SITE_View_DeleteWindow_entry 0x08264774
#define SITE_View_DrawBackgroundAndBorder_CopySelection_call 0x082639b4
#define SITE_View_RequestLayout_InvalidateRect_call 0x082644e0
#define SITE_VoiceMemosController_HandleEvent_slot 0x0899d030
#define SITE_VoiceMemos_DiscardRecording_DeleteFile_call 0x08198ac8
#define SITE_VolumeExposure_TrackFinishTest_word 0x081732dc
#define SITE_VolumePolicy_RegionTest_word 0x0804745c
#define SITE_VolumePolicy_WarningPolicyTest_word 0x08155a90
#define SITE_Volume_Apply_entry 0x08155d00
#define SITE_Volume_EUDefaultLimit_word 0x08155af0
#define SITE_Volume_EUOffCeiling_word 0x081558f4
#define SITE_Volume_StartupClampTest_word 0x08058a30
#define SITE_WAVParser_Close_slot 0x089af254
#define SITE_WAVParser_Open_ParseHeader_call 0x0828c280
#define SITE_WAVParser_Open_slot 0x089af238
#define SITE_Window_CreateBackBitmap_entry 0x08283644
#define SITE_Window_InvalidateRect_entry 0x082843ac
#define SITE_Window_Present_CopyChild_call 0x082845f4
#define SITE_Window_Redraw_entry 0x08284240
#define SITE_Window_SwapBuffers_CopyFrame_branch 0x082830f4

#define AIFFParser_bytes 0x444
#define ATAController_enable 0x0
#define ATAController_dma_command 0x8
#define ATAController_reset 0xc
#define ATAController_interrupt_pending 0x10
#define ATAController_interrupt_mask 0x14
#define ATAController_transfer_mode 0x18
#define ATAController_multiword_timing 0x28
#define ATAController_pio_timing 0x2c
#define ATAController_ultra_timing 0x30
#define ATAController_transfer_last_byte 0x34
#define ATAController_read_address 0x3c
#define ATAController_read_bytes 0x40
#define ATAController_write_address 0x44
#define ATAController_write_bytes 0x48
#define ATAController_task_file 0x54
#define ATAController_pio_ready 0x78
#define ATAController_pio_value 0x7c
#define ATAController_single_address 0x88
#define ATADrive_magic 0x0
#define ATADrive_unit 0x4
#define ATADrive_select 0xc
#define ATADrive_sectors 0x14
#define ATADrive_sector_bytes 0x18
#define ATADrive_cylinders 0x1a
#define ATADrive_heads 0x1c
#define ATADrive_sectors_per_track 0x1e
#define ATADrive_ultra_modes 0x24
#define ATADrive_multiword_modes 0x26
#define ATADrive_lba48 0x28
#define ATADrive_dma 0x29
#define ATADrive_word155 0x2a
#define ATADrive_firmware 0x2c
#define ATADrive_controller 0x38
#define ATADrive_registers 0x3c
#define ATADrive_open 0x44
#define ATADrive_interrupts 0x48
#define ATADrive_selected 0x4c
#define ATADrive_bytes 0x50
#define ATADriverState_unit 0x0
#define ATADriverState_drive_count 0x4
#define ATADriverState_clock_khz 0x8
#define ATADriverState_opened_clock_khz 0xc
#define ATADriverState_event 0x10
#define ATAIdentify_firmware 0x2e
#define ATAIdentify_model 0x36
#define ATAIdentify_field_validity 0x6a
#define ATAIdentify_sectors28 0x78
#define ATAIdentify_multiword_modes 0x7e
#define ATAIdentify_command_sets_supported 0xa4
#define ATAIdentify_command_sets_enabled 0xaa
#define ATAIdentify_command_sets_enabled_2 0xac
#define ATAIdentify_ultra_modes 0xb0
#define ATAIdentify_sectors48 0xc8
#define ATARegisters_data 0x0
#define ATARegisters_features 0x4
#define ATARegisters_count 0x8
#define ATARegisters_lba_low 0xc
#define ATARegisters_lba_mid 0x10
#define ATARegisters_lba_high 0x14
#define ATARegisters_device 0x18
#define ATARegisters_status 0x1c
#define ATARegisters_alternate_status 0x20
#define ATATaskFile_previous_features 0x0
#define ATATaskFile_previous_count 0x1
#define ATATaskFile_previous_lba_low 0x2
#define ATATaskFile_previous_lba_mid 0x3
#define ATATaskFile_previous_lba_high 0x4
#define ATATaskFile_features 0x5
#define ATATaskFile_count 0x6
#define ATATaskFile_lba_low 0x7
#define ATATaskFile_lba_mid 0x8
#define ATATaskFile_lba_high 0x9
#define ATATaskFile_device 0xa
#define ATATaskFile_command 0xb
#define ATATaskFile_bytes 0xc
#define AVSManager_paused 0x2
#define AVSManager_queue_mask 0x10
#define AVSManager_read_index 0x14
#define AVSManager_write_index 0x18
#define AVSManager_queued_count 0x20
#define AVSManager_clock 0x2c
#define AVSManager_start_frames 0x30
#define AVSManager_frames 0x38
#define AVSManager_current_frame 0x3c
#define AVSManager_layer 0x40
#define AVSManager_lock 0x44
#define AVSManager_output 0x9c
#define AccessoryStatus_video_accepted 0x66
#define AccessoryStatus_tv_standard 0x5c
#define AccessoryStatus_video_fit 0x5d
#define AccessoryStatus_wide_screen 0x5e
#define AccessoryStatus_tv_connection 0x61
#define Alarm_label 0x4
#define Alarm_fire_time 0x8
#define Alarm_event_time 0xc
#define Alarm_day 0x10
#define Alarm_state 0x14
#define Alarm_repeat 0x18
#define Alarm_playlist 0x1c
#define Alarm_tone 0x20
#define Alarm_override_time 0x28
#define Alarm_user 0x2c
#define Alarm_event 0x30
#define Alarm_init_argument 0x34
#define Alarm_bytes 0x38
#define AlarmTones_entries 0x18
#define AlarmTones_count 0x1c
#define AlarmsService_is_blocked_method 0xe4
#define AlarmsService_sleep_timer_choice 0x48
#define AlarmsService_sleep_timer_choices 0x90
#define AlarmsService_sleep_timer_choice_count 0x94
#define AlarmsService_alarms 0x4c
#define AlarmsService_alarm_count 0x50
#define AlarmsService_triggered_alarms 0x5c
#define AlarmsService_triggered_count 0x60
#define AlarmsService_selected_index 0x70
#define AlarmsService_frequencies 0x98
#define AlarmsService_frequency_count 0x9c
#define AlarmsService_labels 0xa0
#define AlarmsService_label_count 0xa4
#define AlarmsService_library_browser 0xa8
#define AlarmsService_held_time 0xb4
#define AlarmsService_held_alarm 0xc0
#define AlarmsService_next_alarm 0xc4
#define AlarmsService_tones 0xc8
#define AlarmsService_dirty 0xcc
#define AlbumArtworkProvider_selector 0x4
#define AlbumArtworkProvider_source_kind 0x8
#define AlbumArtworkProvider_model 0xc
#define AlbumArtworkProvider_artwork_model 0x10
#define AlbumArtworkProvider_bytes 0x1c
#define AlbumGroup_token 0x0
#define AlbumGroup_artist 0x4
#define AlbumGroup_display_artist 0x8
#define AlbumGroup_artwork 0xc
#define AlbumGroup_tracks 0x10
#define AlbumGroup_flags 0x14
#define AlbumGroup_bytes 0x18
#define AlbumsScreenController_screen_definition 0xd8
#define AlbumsScreenController_layout 0x108
#define AnalogClockDescriptor_source 0x5c
#define AnalogClockDescriptor_style 0x60
#define Animation_id 0x4
#define Animation_end_function 0x8
#define Animation_view 0x10
#define Animation_window 0x14
#define Animation_properties 0x18
#define Animation_input 0x30
#define Animation_nodes 0x34
#define Animation_bytes 0x54
#define AnimationBlend_start 0x18
#define AnimationBlend_end 0x1c
#define AnimationBlend_progress 0x20
#define AnimationBlend_bytes 0x24
#define AnimationEase_exponent 0x18
#define AnimationEase_input 0x1c
#define AnimationEase_bytes 0x20
#define AnimationEndAction_animation_id 0x0
#define AnimationEndAction_kind 0x4
#define AnimationEndAction_view 0x8
#define AnimationEndAction_window 0xc
#define AnimationEndAction_template_id 0x20
#define AnimationEndAction_bytes 0x24
#define AnimationManager_lists 0x0
#define AnimationManager_now_ms 0x30
#define AnimationManager_bytes 0x34
#define AnimationNode_update_method 0x8
#define AnimationNode_value 0x4
#define AnimationNode_depth 0x8
#define AnimationNode_previous 0xc
#define AnimationNode_next 0x10
#define AnimationNode_flags 0x14
#define AnimationNode_bytes 0x18
#define AnimationScale_factor 0x18
#define AnimationScale_input 0x1c
#define AnimationScale_bytes 0x20
#define AnimationSequence_count 0x1c
#define AnimationSequence_times 0x20
#define AnimationSequence_nodes 0x24
#define AnimationSequence_bytes 0x28
#define AnimationTimer_repeat_mode 0x18
#define AnimationTimer_start_ms 0x1c
#define AnimationTimer_duration_ms 0x20
#define AnimationTimer_callback 0x24
#define AnimationTimer_callback_context 0x28
#define AnimationTimer_finished 0x2c
#define AnimationTimer_bytes 0x34
#define App_music_loading_timer 0x82c
#define App_browser 0x30
#define App_current_item 0x38
#define App_current_index 0x50
#define App_sleep_timer_remaining 0x49c
#define App_disk_mode_requested 0x4cc
#define App_library_load_started 0x4d2
#define App_in_disk_mode 0x4d3
#define App_battery_gauge 0x430
#define App_disk_mode_flag 0x8c8
#define App_disk_mode_state 0x8c9
#define App_volume 0x88c
#define App_volume_limit_edit 0x73c
#define App_volume_limit_saved_volume 0x734
#define App_volume_limit_saved 0x738
#define App_volume_limit_ceiling 0x744
#define App_volume_limit_screen 0x748
#define App_volume_limit_arrow_view 0x74c
#define App_volume_limit_prompt_view 0x750
#define App_volume_limit_control 0x754
#define App_volume_limit_timer 0x77c
#define App_volume_limit_cancelled 0x884
#define AppDataService_load_method 0xa0
#define Array_element_bytes_method 0x18
#define Array_copy_element_method 0xa4
#define Array_count 0x4
#define Array_storage 0x8
#define Array_element_bytes 0x10
#define Array_append_method 0x1c
#define Array_get_method 0x3c
#define Array_element_method 0x40
#define Array_insert_at_method 0x20
#define Array_set_at_method 0x24
#define Array_remove_at_method 0x2c
#define Array_remove_method 0x28
#define Array_clear_method 0x30
#define Array_find_method 0x4c
#define ArtistGroup_token 0x0
#define ArtistGroup_display_token 0x4
#define ArtistGroup_artwork 0x8
#define ArtistGroup_artwork_count 0xc
#define ArtistGroup_albums 0x10
#define ArtistGroup_bytes 0x14
#define ArtistPrefixRule_prefix 0x0
#define ArtistPrefixRule_replacement 0x80
#define ArtistPrefixRule_bytes 0x100
#define ArtistsScreenController_screen_definition 0xd4
#define ArtistsScreenController_layout 0x104
#define ArtworkDatabase_image_count 0x8
#define ArtworkDatabase_first_image 0xc
#define ArtworkDatabase_last_image 0x10
#define ArtworkDatabase_album_count 0x14
#define ArtworkDatabase_first_album 0x18
#define ArtworkDatabase_thumb_count 0x24
#define ArtworkDatabase_next_album_id 0x28
#define ArtworkDatabase_image_pool 0x2c
#define ArtworkDatabase_thumb_pool 0x30
#define ArtworkDatabase_base_path 0x7c4
#define ArtworkDatabase_ids_lock 0x9d0
#define ArtworkDatabase_ids_sorted 0x9d4
#define ArtworkImage_next 0x0
#define ArtworkImage_database 0x8
#define ArtworkImage_id 0xc
#define ArtworkImage_dbid 0x10
#define ArtworkImage_thumb_count 0x22
#define ArtworkImage_thumbs 0x24
#define ArtworkReader_database 0x10
#define ArtworkRenderer_x 0x34
#define ArtworkRenderer_y 0x38
#define ArtworkRenderer_z 0x3c
#define ArtworkRenderer_angle_x 0x40
#define ArtworkRenderer_angle_y 0x44
#define ArtworkRenderer_angle_z 0x48
#define ArtworkRenderer_front_texture 0x54
#define ArtworkRenderer_cover_mesh 0x58
#define ArtworkRenderer_cover_points 0x80
#define ArtworkRenderer_reflection_texture 0x94
#define ArtworkRenderer_reflection_mesh 0x98
#define ArtworkRenderer_reflection_points 0xc0
#define ArtworkRenderer_back_texture 0xd4
#define ArtworkRenderer_back_reflection_texture 0xd8
#define ArtworkRenderer_bytes 0xdc
#define ArtworkSession_worker 0x14
#define ArtworkSession_window 0x38
#define ArtworkSession_listener 0x20
#define ArtworkSession_format 0x89c
#define ArtworkSession_second_format 0x8a0
#define ArtworkSession_track_mode 0x8a4
#define ArtworkSession_provider 0x8a8
#define ArtworkSession_bytes 0x8ac
#define ArtworkSessionImage_pixels 0x0
#define ArtworkSessionImage_height 0x8
#define ArtworkSessionImage_width 0xc
#define ArtworkSessionImage_row_bytes 0x10
#define ArtworkSessionImage_left 0x18
#define ArtworkSessionImage_top 0x1c
#define ArtworkSessionImage_format 0x24
#define ArtworkSessionImage_bytes 0x28
#define ArtworkSessionListener_cover_loaded_method 0x8
#define ArtworkTexture_name 0x0
#define ArtworkTexture_format 0x4
#define ArtworkTexture_width 0x6
#define ArtworkTexture_height 0x8
#define ArtworkTexture_bytes 0xc
#define ArtworkThumb_next 0x0
#define ArtworkThumb_image 0x4
#define ArtworkThumb_format 0x8
#define ArtworkThumb_time 0xc
#define ArtworkThumb_top 0x10
#define ArtworkThumb_left 0x12
#define ArtworkThumb_bottom 0x14
#define ArtworkThumb_right 0x16
#define ArtworkThumb_offset 0x18
#define ArtworkThumb_size 0x1c
#define ArtworkThumb_file 0x20
#define ArtworkThumb_bytes 0x24
#define AudibleParser_sample_rate 0x4
#define AudibleParser_bits 0x8
#define AudibleParser_bitrate 0xc
#define AudibleParser_tag_param 0x10
#define AudibleParser_frame_ms 0x14
#define AudibleParser_samples_per_frame 0x18
#define AudibleParser_codec_class 0x1c
#define AudibleParser_header 0x24
#define AudibleParser_duration_ms 0x28
#define AudibleParser_read_buffer 0x2c
#define AudioCodecOps_id 0x0
#define AudioCodecOps_init 0x4
#define AudioCodecOps_set_rate 0x8
#define AudioCodecOps_set_route 0xc
#define AudioCodecOps_set_path 0x10
#define AudioCodecOps_set_headphone_level 0x14
#define AudioCodecOps_set_line_level 0x18
#define AudioCodecOps_set_record_level 0x1c
#define AudioCodecOps_set_sound_check 0x20
#define AudioCodecOps_set_analog_playback 0x24
#define AudioCodecOps_get_rate 0x28
#define AudioCodecOps_reapply_levels 0x2c
#define AudioDecodeFormat_codec 0x0
#define AudioDecodeFormat_video_codec 0x1
#define AudioDecodeFormat_rate 0x4
#define AudioDecodeFormat_bits 0x8
#define AudioDecodeFormat_channels 0xc
#define AudioDecodeFormat_signed_8bit 0x10
#define AudioDecodeFormat_swap_16bit 0x11
#define AudioDecodeFormat_bitrate 0x14
#define AudioDecodeFormat_duration_ms 0x18
#define AudioDecodeFormat_start_ms 0x20
#define AudioDecodeFormat_end_ms 0x24
#define AudioDecodeFormat_frames_per_read 0x28
#define AudioDecodeFormat_alac_config 0x2c
#define AudioDecodeFormat_alac_bit_depth 0x2c
#define AudioDecodeFormat_alac_pb 0x2d
#define AudioDecodeFormat_alac_mb 0x2e
#define AudioDecodeFormat_alac_kb 0x2f
#define AudioDecodeFormat_aac_config 0x30
#define AudioDecodeFormat_video_config 0x34
#define AudioDecodeFormat_video_config_bytes 0x38
#define AudioDecodeFormat_gapless 0x40
#define AudioDecodeFormat_pregap 0x44
#define AudioDecodeFormat_postgap 0x48
#define AudioDecodeFormat_sample_count 0x50
#define AudioDecodeFormat_gapless_valid 0x58
#define AudioDecodeFormat_path 0x60
#define AudioDecodeFormat_bytes 0x168
#define AudioDecoder_destroy_method 0x0
#define AudioDecoder_pause_method 0x8
#define AudioDecoder_resume_method 0xc
#define AudioDecoder_configure_method 0x10
#define AudioDecoder_close_method 0x14
#define AudioDecoder_defer_wake_method 0x18
#define AudioDecoder_wait_method 0x1c
#define AudioDecoder_decode_method 0x20
#define AudioDecoder_slot_2c_method 0x2c
#define AudioDecoder_halt_method 0x30
#define AudioDecoder_slot_34_method 0x34
#define AudioDecoder_schedule_method 0x38
#define AudioDecoder_unhalt_method 0x3c
#define AudioDecoderSlot_decoder 0x0
#define AudioDecoderSlot_selected 0x4
#define AudioDecoderSlot_skip_slot_2c 0x5
#define AudioDecoderSlot_paused 0x6
#define AudioDecoderSlot_unused_8 0x8
#define AudioEffectsContext_eq 0x18034
#define AudioEffectsContext_speed 0x180ec
#define AudioEffectsContext_post_gain_q15 0x2a170
#define AudioEffectsContext_input_frames 0x2a174
#define AudioEffectsContext_source_rate 0x2a178
#define AudioEffectsContext_source_bits 0x2a17c
#define AudioEffectsContext_source_channels 0x2a180
#define AudioEffectsContext_effects 0x2a190
#define AudioEffectsContext_output_rate 0x2a184
#define AudioEffectsContext_output_bits 0x2a188
#define AudioEffectsContext_output_channels 0x2a18c
#define AudioMixer_effects 0x20
#define AudioMixer_music_level 0x28
#define AudioMixer_output_rate 0x58
#define AudioMixer_ramp_ms 0x6c
#define AudioMixer_ramp_target 0x70
#define AudioMixer_duck_count 0x74
#define AudioMixer_duck_restore_level 0x78
#define AudioMixer_ramping 0x7c
#define AudioMixer_ramp_requested 0x7d
#define AudioOutputDevice_set_capture_callback_method 0x4
#define AudioOutputDevice_set_fill_callback_method 0x8
#define AudioOutputDevice_start_method 0xc
#define AudioOutputDevice_stop_method 0x10
#define AudioOutputDevice_set_level_method 0x14
#define AudioOutputDevice_set_sound_check_method 0x24
#define AudioOutputDevice_capture 0x28
#define AudioOutputDevice_receive_device 0x2c
#define AudioOutputDevice_transmit_device 0x30
#define AudioOutputDevice_capture_callback 0x34
#define AudioOutputDevice_fill_callback 0x38
#define AudioOutputDevice_lock 0x3c
#define AudioOutputQueue_ring_start 0x0
#define AudioOutputQueue_ring_end 0x4
#define AudioOutputQueue_read 0x8
#define AudioOutputQueue_write 0xc
#define AudioOutputQueue_committed_write 0x10
#define AudioOutputQueue_queued_bytes 0x18
#define AudioOutputQueue_ring_bytes 0x24
#define AudioOutputQueue_underruns_since_reset 0x28
#define AudioOutputQueue_underruns 0x2c
#define AudioOutputQueue_page_tags 0x34
#define AudioOutputQueue_page_flags 0xb8
#define AudioOutputQueue_played_ms 0x13c
#define AudioOutputQueue_start_callback 0x148
#define AudioOutputQueue_start_callback_argument 0x14c
#define AudioResampler_source_rate 0xc
#define AudioResampler_output_rate 0x10
#define AudioResampler_position 0x24
#define AudioResampler_step 0x28
#define AudioResampler_last_left 0x2c
#define AudioResampler_last_right 0x2e
#define AudioResampler_output 0x30
#define AudioService_effects 0x8
#define AudioVoice_sample_rate 0x0
#define AudioVoice_bits_per_sample 0x4
#define AudioVoice_channels 0x8
#define AudioVoice_output_rate 0xc
#define AudioVoice_format_pending 0x18
#define AudioVoice_samples 0x1c
#define AudioVoice_step 0x44
#define AudioVoice_format_step 0x48
#define AudioVoice_fraction 0x4c
#define AudioVoice_speed 0x54
#define AudioVoice_plays_left 0x64
#define AudioVoice_left_gain 0x70
#define AudioVoice_right_gain 0x74
#define AudioVoice_source_frame_count 0x84
#define AudioVoice_source_frame 0x88
#define AudioVoice_source_ended 0x8c
#define AudioVoice_sound 0x90
#define AudioVoice_mix_method 0x94
#define AudioVoice_format_mix_method 0x9c
#define AudioVoice_rank 0x68
#define AudioVoice_volume 0x6c
#define AudioVoice_pan 0x78
#define AudioVoice_end_sound 0xa4
#define AudioVoice_end_context 0xa8
#define AudioVoice_end_callback 0xac
#define AudioWorker_wake_semaphore 0x20
#define AudioWorker_idle 0x26
#define AudiobookChaptersController_resume_row 0xd4
#define AudiobookChaptersScreenController_screen_definition 0xd8
#define AudiobookChaptersScreenController_layout 0x108
#define AudiobooksScreenController_screen_definition 0xd8
#define AudiobooksScreenController_layout 0x108
#define BMap_format 0x0
#define BMap_stride 0x4
#define BMap_depth 0x6
#define BMap_bounds 0x8
#define BMap_payload_bytes 0x18
#define BMap_payload 0x1c
#define BMap_colors 0x1c
#define BMap_palette 0x20
#define BankResourceService_banks 0x18
#define BankResourceService_selected_code 0x40
#define BankResourceService_selected_bank 0x44
#define BankResourceService_get_resource_method 0x64
#define BankResourceService_set_resource_method 0x68
#define BankResourceService_select_method 0x74
#define BankResourceService_register_method 0x7c
#define BatteryGauge_level 0x8
#define BatteryGauge_external_power_method 0xb4
#define BatteryGauge_charge_state_method 0xcc
#define BatteryGauge_level_method 0xd0
#define BitSet_capacity 0x0
#define BitSet_count 0x4
#define BitSet_bits 0x8
#define BitSet_tag 0xc
#define BitSet_bytes 0x10
#define Bitmap_pixels 0x4
#define Bitmap_stride 0x8
#define Bitmap_bits_per_pixel 0xc
#define Bitmap_bytes_per_pixel 0x10
#define Bitmap_format 0x14
#define Bitmap_bounds 0x98
#define Bitmap_owns_pixels 0xb4
#define Bitmap_bytes 0xb8
#define BitmapCache_service 0x0
#define BitmapCache_resource_id 0x4
#define BitmapCache_loaded 0x8
#define BitmapCache_bitmap 0xc
#define BitmapCache_context 0xc4
#define BitmapCache_bytes 0xc8
#define BitmapShowcaseView_frame_client 0xa4
#define BitmapShowcaseView_step_bitmaps 0x198
#define BitmapShowcaseView_windows 0x1a0
#define BitmapShowcaseView_direction 0x1a8
#define BitmapShowcaseView_shown_window 0x1b0
#define BitmapShowcaseView_next_bitmap 0x1b4
#define BitmapShowcaseView_next_window 0x1b8
#define BitmapShowcaseView_next_direction 0x1bc
#define BitmapShowcaseView_angle 0x1c4
#define BitmapShowcaseView_step 0x1e0
#define BitmapShowcaseView_ticks 0x1e4
#define BitmapShowcaseView_stopped 0x1ed
#define BitmapView_size_to_bitmap_method 0x118
#define BitmapView_load_bitmap_method 0x120
#define BitmapView_context 0x15c
#define BitmapView_color 0x160
#define BlitState_alpha 0x2
#define BlitState_source_top 0xc
#define BlitState_source_left 0x10
#define BlitState_source_bottom 0x14
#define BlitState_source_right 0x18
#define BlitState_source_surface 0x1c
#define BlitState_source_stride 0x24
#define BlitState_mode 0x44
#define BlitState_destination_top 0x48
#define BlitState_destination_left 0x4c
#define BlitState_destination_bottom 0x50
#define BlitState_destination_right 0x54
#define BlitState_destination_surface 0x58
#define BlitState_destination_stride 0x60
#define BlitState_bytes 0x78
#define BlockCache_free_blocks 0x4
#define BlockCache_free_count 0x14
#define BlockCache_clients 0x28
#define BlockCache_block_bytes 0x30
#define BlockCache_total_blocks 0x34
#define BlockCache_trimmed 0x38
#define BlockCache_task_queue 0x3c
#define BlockCache_lock 0x148
#define BlockCache_core_mutex 0x180
#define BlockCache_pending_cond 0x19c
#define BlockCache_assigned_cache 0x1bc
#define BlockCache_pending_count 0x1c0
#define BlockCacheClient_cache 0x4
#define BlockCacheClient_blocks 0x8
#define BlockCacheClient_block_count 0x18
#define BlockCacheClient_assigned_blocks 0x1c
#define BlockCacheClient_mutex 0x24
#define BlockCacheClient_weight 0x40
#define BlockCacheClient_flags 0x44
#define BlockCacheClient_desired_bytes 0x48
#define BlockListNode_owner 0x0
#define BlockListNode_next 0x4
#define BlockListNode_previous 0x8
#define BlockListNode_block 0xc
#define BlockListNode_bytes 0x10
#define BootDescriptor_flags 0x10
#define BootDescriptor_sysinfo_magic 0x18
#define BootDescriptor_sysinfo 0x1c
#define BrowserValue_vtable 0x0
#define BrowserValue_text 0x4
#define BrowserValue_index 0xc
#define BrowserValue_bytes 0x10
#define BuiltinFontDescriptor_kind 0x1
#define BuiltinFontDescriptor_source 0x4
#define BuiltinFontDescriptor_font 0xc
#define BuiltinFontDescriptor_bytes 0x10
#define ByteStream_at_end_method 0x18
#define ByteStream_read_byte_method 0x20
#define ByteStream_peek_byte_method 0x24
#define ByteStream_read_method 0x2c
#define CEATAController_control 0x0
#define CEATAController_data_control 0x4
#define CEATAController_command 0x8
#define CEATAController_argument 0xc
#define CEATAController_state 0x10
#define CEATAController_status_clear 0x14
#define CEATAController_data_status 0x18
#define CEATAController_response 0x20
#define CEATAController_clock_divider 0x30
#define CEATAController_interrupt_pending 0x38
#define CEATAController_interrupt_mask 0x3c
#define CEATAController_fifo 0x40
#define CEATAController_dma_address 0x44
#define CEATAController_block_bytes 0x48
#define CEATAController_block_count 0x4c
#define CEATAController_reset 0x6c
#define CEATADriverState_recover 0x0
#define CEATADriverState_unit 0x1
#define CEATADriverState_registers 0x4
#define CEATADriverState_register_buffer 0x8
#define CEATADriverState_card_address 0xc
#define CEATADriverState_start_timeout 0x10
#define CEATADriverState_command_timeout 0x14
#define CEATADriverState_busy_timeout 0x18
#define CEATADriverState_drive_count 0x1c
#define CEATADriverState_event 0x28
#define CEATATaskFile_count_high 0x2
#define CEATATaskFile_lba_24 0x3
#define CEATATaskFile_count 0xa
#define CEATATaskFile_lba_0 0xb
#define CEATATaskFile_lba_8 0xc
#define CEATATaskFile_lba_16 0xd
#define CEATATaskFile_device 0xe
#define CEATATaskFile_command 0xf
#define CEATATaskFile_bytes 0x10
#define Calendar_name 0x4
#define Calendar_events 0x8
#define Calendar_event_count 0xc
#define Calendar_todos 0x34
#define Calendar_todo_count 0x38
#define Calendar_bytes 0x90
#define CalendarAttendee_name 0xc
#define CalendarDay_bytes 0x40
#define CalendarDayCell_day_color 0xf4
#define CalendarDayCell_art 0x1b4
#define CalendarDayCell_top_marker 0x274
#define CalendarDayCell_bottom_marker 0x334
#define CalendarEvent_summary 0x8
#define CalendarEvent_notes 0x10
#define CalendarEvent_location 0x18
#define CalendarEvent_start_day 0x1c
#define CalendarEvent_start_second 0x20
#define CalendarEvent_end_day 0x24
#define CalendarEvent_end_second 0x28
#define CalendarEvent_time_zone 0x2c
#define CalendarEvent_alarm 0x30
#define CalendarEvent_repeat_rule 0x34
#define CalendarEvent_exception_rule 0x38
#define CalendarEvent_extra_dates 0x3c
#define CalendarEvent_excluded_dates 0x40
#define CalendarEvent_attendees 0x54
#define CalendarEvent_attendee_count 0x58
#define CalendarEvent_status 0x6c
#define CalendarEvent_priority 0x70
#define CalendarEvent_bytes 0x78
#define CalendarService_store 0xbc
#define CalendarService_events 0xc0
#define CalendarService_event_count 0xc4
#define CalendarService_selected_event 0xf0
#define CalendarService_calendar_filter 0xf4
#define CalendarService_day 0x288
#define CalendarService_loading 0x296
#define CalendarService_loaded_count 0x298
#define CalendarStore_calendars 0x4
#define CalendarStore_calendar_count 0x8
#define CalendarView_header_color 0x104
#define CatalogRecord_kind 0x0
#define CatalogRecord_flags 0x2
#define CatalogRecord_valence 0x4
#define CatalogRecord_id 0x8
#define CatalogRecord_create_date 0xc
#define CatalogRecord_modify_date 0x10
#define CatalogRecord_finder_flags 0x38
#define CatalogRecord_data_length 0x58
#define CatalogRecord_data_length_high 0x5c
#define CatalogRecord_name_flags 0x208
#define CatalogRecord_parent 0x20c
#define CatalogRecord_name 0x210
#define CatalogRecord_bytes 0x238
#define ChapterData_magic 0x0
#define ChapterData_references 0x4
#define ChapterData_version 0x8
#define ChapterData_flags 0xc
#define ChapterData_changed 0x10
#define ChapterData_chapter_count 0x14
#define ChapterData_container 0x18
#define ChapterData_name_index 0x20
#define ChapterData_bytes 0x44
#define ChapterIndex_capacity 0x0
#define ChapterIndex_count 0x4
#define ChapterIndex_entries 0x8
#define ChapterIndexEntry_atom_index 0x0
#define ChapterIndexEntry_start_ms 0x4
#define ChapterIndexEntry_bytes 0x8
#define ClockRecord_year 0x0
#define ClockRecord_month 0x2
#define ClockRecord_day 0x3
#define ClockRecord_day_of_year 0x4
#define ClockRecord_zone_quarters 0x6
#define ClockRecord_dst 0x7
#define ClockRecord_hour 0x8
#define ClockRecord_minute 0x9
#define ClockRecord_second 0xa
#define ClockRecord_flags 0xb
#define ClockRecord_bytes 0xc
#define ComposersScreenController_screen_definition 0xd4
#define ComposersScreenController_layout 0x104
#define CompositeView_visible_bounds 0xd0
#define CompositeView_child_layout_method 0x128
#define CompositeView_layout_children_method 0x154
#define Contact_title 0x4
#define Contact_family_name 0xc
#define Contact_given_name 0x14
#define Contact_middle_name 0x1c
#define Contact_full_name 0x24
#define Contact_display_name 0x2c
#define Contact_sort_name 0x34
#define Contact_company 0x3c
#define Contact_nickname 0x44
#define Contact_note 0x4c
#define Contact_addresses 0x54
#define Contact_address_count 0x58
#define Contact_emails 0x6c
#define Contact_email_count 0x70
#define Contact_web_pages 0x84
#define Contact_web_page_count 0x88
#define Contact_phones 0x9c
#define Contact_phone_count 0xa0
#define Contact_name_source 0xb4
#define Contact_vcard_file 0xb8
#define Contact_picture_offset 0xbc
#define Contact_picture_length 0xc0
#define Contact_bytes 0xc4
#define ContactFieldRow_kind 0x0
#define ContactFieldRow_label 0x4
#define ContactFieldRow_value 0x8
#define ContactFieldRow_index 0xc
#define ContactFieldRow_bytes 0x18
#define ContactsModel_contacts 0x58
#define ContactsModel_contact_count 0x5c
#define ContactsModel_current_index 0x8c
#define ContactsModel_current 0x90
#define ContactsModel_picture 0xa4
#define ContactsModel_picture_bytes 0xa8
#define ContactsModel_field_rows 0xc4
#define ContextMenuItem_item 0x0
#define ContextMenuItem_action 0x4
#define ContextMenuItem_flags 0x8
#define ContextMenuItem_bytes 0xc
#define ContextMenuItems_bytes 0x18
#define ContextMenuModel_items 0x18
#define ContextMenuModel_remembered_item 0x30
#define ControlRange_value 0x0
#define ControlRange_minimum 0x4
#define ControlRange_maximum 0x8
#define ControlRange_bytes 0xc
#define CoverFlowController_view 0xb0
#define CoverFlowCover_state 0x4
#define CoverFlowCover_start_nodes 0x8
#define CoverFlowCover_end_nodes 0x98
#define CoverFlowCover_renderer 0x128
#define CoverFlowCover_row 0x12c
#define CoverFlowCover_place 0x130
#define CoverFlowCover_next 0x134
#define CoverFlowCover_previous 0x138
#define CoverFlowCover_blends 0x13c
#define CoverFlowCover_ease_out 0x214
#define CoverFlowCover_ease_in 0x234
#define CoverFlowCover_angle_progress 0x254
#define CoverFlowCover_bytes 0x274
#define CoverFlowList_first 0x0
#define CoverFlowList_last 0x4
#define CoverFlowList_free 0x8
#define CoverFlowList_album_count 0x10
#define CoverFlowList_selected_row 0x14
#define CoverFlowView_redraw 0xa8
#define CoverFlowView_list 0xac
#define CoverFlowView_scrolled_far 0xd8
#define CoverFlowView_artwork_session 0xe0
#define CppString_bytes 0x4
#define CpuSpeedState_requests 0x0
#define CpuSpeedState_busy_ticks 0x4
#define CpuSpeedState_idle_ticks 0x8
#define CpuSpeedState_boost 0xc
#define CpuSpeedState_queue_level 0x10
#define CpuSpeedState_governor_level 0x14
#define DaisyView_frame_client 0xa4
#define DaisyView_petal_caches 0xa8
#define DaisyView_position 0xc0
#define DaisyView_ticks_left 0xc4
#define DaisyView_bytes 0xc8
#define DateTime_second 0x0
#define DateTime_minute 0x1
#define DateTime_hour 0x2
#define DateTime_day 0x3
#define DateTime_month 0x4
#define DateTime_year 0x6
#define DateTime_weekday 0x8
#define DateTime_bytes 0xa
#define DateTimeSettings_date_edited 0x18
#define DateTimeSettings_date 0x1a
#define DateTimeSettings_zone_row 0x24
#define DateTimeSettings_preferences 0x44
#define DebugOptions_locked 0x0
#define DebugOptions_enable_options 0x1
#define DebugOptions_show_voltage 0x7
#define DebugOptions_usb_swap_configs 0x1c
#define DebugOptions_power_prints 0x35
#define DebugOptions_show_numeric_volume 0x2
#define DebugOptions_enable_profiling 0x3
#define DebugOptions_disable_cache 0x4
#define DebugOptions_go_fast 0x6
#define DebugOptions_show_speed 0x8
#define DebugOptions_show_memory 0x9
#define DebugOptions_enable_logging 0xa
#define DebugOptions_disable_sleep 0xd
#define DebugOptions_hibe_sleep 0xe
#define DebugOptions_disable_hibe 0xf
#define DebugOptions_hibe_beep 0x10
#define DebugOptions_accept_all_video 0x12
#define DebugOptions_show_brightness 0x15
#define DebugOptions_first_time 0x17
#define DebugOptions_demo_mode 0x18
#define DebugOptions_demo_mode_silent 0x19
#define DebugOptions_rotated_device 0x1a
#define DebugOptions_car_adapter 0x1b
#define DebugOptions_usb_audio_sinewave 0x1d
#define DebugOptions_battery_always_low 0x27
#define DebugOptions_heap_beep 0x2a
#define DebugOptions_ignore_volume_preference 0x2c
#define DebugOptions_fixed_volume 0x2d
#define DebugOptions_record_max_16mb 0x2e
#define DebugOptions_short_voice_memo 0x2f
#define DebugOptions_mockup_mode 0x30
#define DebugOptions_pcm_capture 0x34
#define DebugOptions_quick_sleep 0x38
#define DebugOptions_show_fps 0x39
#define DebugOptions_tv_widescreen 0x3a
#define DebugOptions_honor_repeat 0x3b
#define DebugOptions_rental_notify_always 0x3c
#define DebugOptions_volume_warning 0x3d
#define DebugOptions_deep_sleep_timeout 0x44
#define DebugOptions_volume_exposure_limit 0x6c
#define DebugOptions_show_volume_exposure 0x70
#define DebugOptions_volume_exposure_preemptive 0x74
#define DebugOptions_combination 0x78
#define DirectoryIterator_bytes 0x44
#define DiskClient_request_posted 0x8
#define DiskDevice_media 0x4
#define DiskDevice_lock 0x10
#define DiskDeviceMedia_base_block 0x18
#define DiskDeviceMedia_base_pending 0x1c
#define DiskDriver_init 0x0
#define DiskDriver_open 0x4
#define DiskDriver_close 0x8
#define DiskDriver_read_sectors 0xc
#define DiskDriver_write_sectors 0x10
#define DiskDriver_flush_cache 0x1c
#define DiskDriver_standby 0x20
#define DiskDriver_set_power 0x24
#define DiskDriver_get_power_state 0x28
#define DiskDriver_reset 0x30
#define DiskDriver_bytes 0x34
#define DiskModeController_active 0xb0
#define DiskModeController_syncing 0xb1
#define DiskModeController_sync_ticks 0xb4
#define DiskModeController_activity_start 0xb8
#define DiskModeModel_frame 0x18
#define DiskModeModel_busy 0x1c
#define DiskModeModel_busy_time 0x20
#define DiskModeModel_progress 0x24
#define DiskModeModel_progress_value 0x24
#define DiskModeModel_progress_minimum 0x28
#define DiskModeModel_progress_maximum 0x2c
#define DiskModeModel_bytes 0x30
#define DiskModeScreenController_screen_definition 0xbc
#define DiskModeScreenController_bytes 0xf8
#define DisplayLayer_tv_out 0x9
#define DisplayLayer_format 0xa
#define DisplayLayer_x 0xc
#define DisplayLayer_y 0x10
#define DisplayLayer_source_x 0x14
#define DisplayLayer_source_y 0x18
#define DisplayLayer_width 0x1c
#define DisplayLayer_height 0x20
#define DisplayLayer_source_width 0x24
#define DisplayLayer_source_height 0x28
#define DisplayLayer_stride 0x30
#define DisplayLayer_enabled 0x41
#define DisplayLayer_blend_mode 0x49
#define DisplayLayer_draw_surface 0x4c
#define DisplayLayer_pending_surface 0x50
#define DisplayLayer_held_surface 0x60
#define DisplayLayer_committed_surface 0x64
#define DisplayLayer_lock 0x78
#define DisplayLayer_dirty 0x1bc
#define DisplayLayer_planes 0x1c8
#define DisplayLayerConfig_format 0x0
#define DisplayLayerConfig_buffers 0x1
#define DisplayLayerConfig_x 0x4
#define DisplayLayerConfig_y 0x8
#define DisplayLayerConfig_width 0xc
#define DisplayLayerConfig_height 0x10
#define DisplayLayerConfig_stride 0x14
#define DisplayLayerConfig_rows 0x18
#define DisplayLayerConfig_source_width 0x1c
#define DisplayLayerConfig_source_height 0x20
#define DisplayLayerConfig_source_y 0x24
#define DisplayLayerConfig_source_x 0x28
#define DisplayLayerConfig_full_screen 0x2c
#define DisplayLayerConfig_fill_color 0x30
#define DisplayLayerConfig_has_aspect 0x34
#define DisplayLayerConfig_aspect_width 0x38
#define DisplayLayerConfig_aspect_height 0x3c
#define DisplayPipe_background_color 0x24
#define DisplayPipe_control 0x8
#define DisplayPipe_video_mode 0x28
#define DisplayPipe_video_strides 0x2c
#define DisplayPipe_video_source_start 0x30
#define DisplayPipe_video_source_end 0x34
#define DisplayPipe_video_plane0 0x38
#define DisplayPipe_video_plane1 0x3c
#define DisplayPipe_video_plane2 0x40
#define DisplayPipe_video_plane3 0x44
#define DisplayPipe_video_scale 0x4c
#define DisplayPipe_video_position 0x50
#define DisplayPipe_video_size 0x54
#define DisplayPipe_slot0 0x58
#define DisplayPipe_slot_step 0x18
#define DisplayPipe_order 0xd4
#define DisplayPipe_gamma_red 0x400
#define DisplayPipe_gamma_green 0x800
#define DisplayPipe_gamma_blue 0xc00
#define DisplayPipe_video_transform 0x3ac
#define DisplayPipeDriver_frame_pending 0x1e8
#define DisplayPipeDriver_video_full_screen 0x1e5
#define DisplayPipeDriver_video_fit 0x1e6
#define DisplaySlot_stride 0x0
#define DisplaySlot_format 0x4
#define DisplaySlot_source 0x8
#define DisplaySlot_size 0xc
#define DisplaySlot_line_words 0x10
#define DisplaySlot_position 0x14
#define DisplaySurface_released 0x3d
#define DisplaySurface_lock 0x40
#define DisplaySurface_condition 0x48
#define DisplaySurface_references 0x4
#define DisplaySurface_format 0x8
#define DisplaySurface_height 0xc
#define DisplaySurface_width 0x10
#define DisplaySurface_stride 0x14
#define DisplaySurface_plane0 0x24
#define DisplaySurface_plane1 0x28
#define DisplaySurface_plane2 0x2c
#define DisplayWindowConfig_enabled 0x5
#define DisplayWindowConfig_stride 0x8
#define DisplayWindowConfig_rows 0xc
#define DisplayWindowConfig_width 0x10
#define DisplayWindowConfig_height 0x14
#define DisplayWindowConfig_x 0x18
#define DisplayWindowConfig_y 0x1c
#define DisplayWindowConfig_source_x 0x20
#define DisplayWindowConfig_source_y 0x24
#define DisplayWindowConfig_source_width 0x28
#define DisplayWindowConfig_source_height 0x2c
#define DisplayWindowConfig_format 0x3c
#define DisplayWindowConfig_planes 0x40
#define DmaChannel_source 0x0
#define DmaChannel_destination 0x4
#define DmaChannel_burst_index 0xd
#define DmaChannel_width_index 0xe
#define DmaChannel_controller 0xf
#define DmaChannel_channel 0x10
#define DmaChannelRegs_source 0x0
#define DmaChannelRegs_destination 0x4
#define DmaChannelRegs_next 0x8
#define DmaChannelRegs_control 0xc
#define DmaChannelRegs_config 0x10
#define DmaChannelRegs_bytes 0x20
#define DmaControllerRegs_interrupt_status 0x4
#define DmaControllerRegs_interrupt_clear 0x8
#define EAppBlockManager_client 0x14
#define EAppBlockManager_block_list 0x28
#define EAppBlockManager_block_count 0x2c
#define EAppBlockManager_request_blocks 0x34
#define EGLNativeWindow_mode 0x0
#define EGLNativeWindow_width 0x4
#define EGLNativeWindow_height 0x6
#define EGLNativeWindow_bytes 0x8
#define EQPreset_name 0x0
#define EQPreset_preview 0x4
#define EQPreset_bytes 0x8
#define EQStage_a1 0x0
#define EQStage_a2 0x4
#define EQStage_b0 0x8
#define EQStage_b1 0xc
#define EQStage_b2 0x10
#define EQStage_history 0x14
#define EQStage_bypass 0x34
#define EQStage_bytes 0x38
#define EdgeInterruptRegs_enable 0x4
#define EdgeInterruptRegs_acknowledge 0xc
#define Event_kind 0x4
#define Event_notification 0x8
#define Event_payload_method 0x14
#define Event_build_name_method 0x18
#define EventLog_record_count 0x4
#define EventLog_accepting 0x18
#define EventLog_enabled 0x19
#define EventLog_first_time 0x1c
#define EventLog_last_time 0x20
#define EventLog_disk_seconds 0x40
#define EventLog_disk_spinups 0x44
#define EventLog_disk_started 0x48
#define EventLog_disk_mode_seconds 0x4c
#define EventLog_disk_mode_count 0x50
#define EventLog_disk_mode_started 0x54
#define EventLog_bytes 0xac
#define EventLogRecord_event 0x0
#define EventLogRecord_argument 0x4
#define EventLogRecord_time 0x8
#define EventLogRecord_bytes 0xc
#define EventManager_port 0x0
#define EventManager_timer_port 0x4
#define EventManager_events 0x8
#define EventManager_handler_capacity 0xc
#define EventManager_handler_count 0x10
#define EventManager_handlers 0x14
#define EventManager_queue 0x18
#define EventManager_free_events 0x1c
#define EventManager_free_events_tail 0x20
#define EventManager_free_lock 0x24
#define EventManager_timer_lock 0x2c
#define EventManagerEvent_next 0x0
#define EventManagerEvent_message 0x4
#define EventManagerEvent_bytes 0x20
#define EventMessage_kind 0x0
#define EventMessage_time_us 0x4
#define EventMessage_payload 0xc
#define EventMessage_event 0x10
#define EventMessage_bytes 0x1c
#define EventRecipient_owner 0x10
#define EventRecipient_event_method 0x30
#define EventTimer_next 0x0
#define EventTimer_period_ms 0x4
#define EventTimer_port 0xc
#define EventTimer_argument 0x10
#define EventTimer_callback 0x14
#define EventTimer_manager_state 0x18
#define EventTimer_armed 0x1c
#define EventTimer_deadline_us 0x8
#define EventTimer_state 0x20
#define EventTimer_recipient 0x24
#define EventTimer_event_queue 0x28
#define EventTimer_bytes 0x2c
#define ExceptionFrame_r0 0x0
#define ExceptionFrame_r1 0x4
#define ExceptionFrame_lr 0x34
#define ExceptionFrame_bytes 0x38
#define ExtrasMenuScreenController_screen_definition 0xb8
#define ExtrasMenuScreenController_bytes 0xf4
#define FT_Bitmap_rows 0x0
#define FT_Bitmap_width 0x4
#define FT_Bitmap_pitch 0x8
#define FT_Bitmap_buffer 0xc
#define FT_Bitmap_num_grays 0x10
#define FT_Bitmap_pixel_mode 0x12
#define FT_Bitmap_bytes 0x18
#define FT_Face_face_flags 0x8
#define FT_Face_style_flags 0xc
#define FT_Face_num_glyphs 0x10
#define FT_Face_family_name 0x14
#define FT_Face_units_per_EM 0x44
#define FT_Face_ascender 0x46
#define FT_Face_descender 0x48
#define FT_Face_height 0x4a
#define FT_Face_max_advance_height 0x4e
#define FT_Face_glyph 0x54
#define FT_Face_size 0x58
#define FT_Face_charmap 0x5c
#define FT_Face_driver 0x60
#define FT_Face_memory 0x64
#define FT_Face_stream 0x68
#define FT_GlyphSlot_advance_x 0x40
#define FT_GlyphSlot_format 0x48
#define FT_GlyphSlot_bitmap_rows 0x4c
#define FT_GlyphSlot_bitmap_width 0x50
#define FT_GlyphSlot_bitmap_pitch 0x54
#define FT_GlyphSlot_bitmap_buffer 0x58
#define FT_GlyphSlot_bitmap_left 0x64
#define FT_GlyphSlot_bitmap_top 0x68
#define FT_GlyphSlot_outline 0x6c
#define FT_Library_memory 0x0
#define FT_Library_num_modules 0x18
#define FT_Library_modules 0x1c
#define FT_Library_renderers 0x9c
#define FT_Library_cur_renderer 0xa4
#define FT_Library_auto_hinter 0xa8
#define FT_Library_raster_pool 0xac
#define FT_Library_raster_pool_size 0xb0
#define FT_Library_bytes 0xc4
#define FT_Module_clazz 0x0
#define FT_Module_library 0x4
#define FT_Module_memory 0x8
#define FT_Module_Class_flags 0x0
#define FT_Module_Class_size 0x4
#define FT_Module_Class_name 0x8
#define FT_Module_Class_init 0x18
#define FT_Open_Args_flags 0x0
#define FT_Open_Args_memory_base 0x4
#define FT_Open_Args_memory_size 0x8
#define FT_Open_Args_pathname 0xc
#define FT_Open_Args_stream 0x10
#define FT_Open_Args_driver 0x14
#define FT_Open_Args_num_params 0x18
#define FT_Open_Args_params 0x1c
#define FT_Open_Args_bytes 0x20
#define FT_Outline_n_contours 0x0
#define FT_Outline_n_points 0x2
#define FT_Outline_points 0x4
#define FT_Outline_tags 0x8
#define FT_Outline_contours 0xc
#define FT_Outline_flags 0x10
#define FT_Outline_bytes 0x14
#define FT_Raster_Params_target 0x0
#define FT_Raster_Params_source 0x4
#define FT_Raster_Params_flags 0x8
#define FT_Raster_Params_gray_spans 0xc
#define FT_Raster_Params_user 0x1c
#define FT_Raster_Params_clip_box 0x20
#define FT_Raster_Params_bytes 0x30
#define FT_Renderer_clazz 0x14
#define FT_Renderer_glyph_format 0x18
#define FT_Renderer_raster 0x3c
#define FT_Renderer_raster_render 0x40
#define FT_Renderer_render 0x44
#define FT_Renderer_bytes 0x48
#define FT_Size_x_ppem 0xc
#define FT_Size_y_ppem 0xe
#define FT_Size_ascender 0x18
#define FT_Size_descender 0x1c
#define FT_Size_max_advance 0x24
#define FT_Stream_base 0x0
#define FT_Stream_size 0x4
#define FT_Stream_pos 0x8
#define FT_Stream_descriptor 0xc
#define FT_Stream_pathname 0x10
#define FT_Stream_read 0x14
#define FT_Stream_close 0x18
#define FT_Stream_memory 0x1c
#define FT_Stream_cursor 0x20
#define FT_Stream_limit 0x24
#define FT_Stream_bytes 0x28
#define FatDescriptor_iterator 0x0
#define FatDescriptor_access 0x4
#define FatDescriptor_position 0x8
#define FatDescriptor_cluster 0xc
#define FatDescriptor_cluster_sector 0x10
#define FatDescriptor_free 0x18
#define FatDescriptor_extents 0x20
#define FatDescriptor_bytes 0x24
#define FatDrive_bytes_per_cluster 0x64
#define FatDrive_fat_type 0x6c
#define FatDrive_cluster_count 0x7c
#define FatDrive_sectors_per_cluster 0x1cc
#define FatDrive_next_free_cluster 0x1f0
#define FatDrive_free_clusters 0x1f4
#define FatDrive_bytes 0x1fc
#define FatIterator_volume 0x0
#define FatIterator_node 0x4
#define FatIterator_first_sector 0x8
#define FatIterator_sector 0xc
#define FatIterator_index 0x10
#define FatIterator_root 0x14
#define FatIterator_bytes 0x1c
#define FatNode_references 0x24
#define FatNode_volume 0x2c
#define FatNode_sector 0x30
#define FatNode_index 0x34
#define FatNode_next 0x38
#define FatNode_previous 0x3c
#define FatNode_bytes 0x54
#define FatSearch_short_name 0x0
#define FatSearch_extension 0x9
#define FatSearch_name 0xd
#define FatSearch_attributes 0x11c
#define FatSearch_time 0x11e
#define FatSearch_date 0x120
#define FatSearch_size 0x124
#define FatSearch_drive 0x128
#define FatSearch_entry 0x240
#define FatSearch_directory 0x244
#define FatSearch_bytes 0x248
#define FatSectorBuffer_next 0x0
#define FatSectorBuffer_last_use 0x4
#define FatSectorBuffer_volume 0x8
#define FatSectorBuffer_sector 0xc
#define FatSectorBuffer_references 0x10
#define FatSectorBuffer_data 0x18
#define FatSectorBuffer_bytes 0x218
#define FatTaskContext_task 0x0
#define FatTaskContext_error 0x4
#define FatTaskContext_drive 0x8
#define FatTaskContext_slot 0xc
#define FatTaskContext_directories 0x10
#define FatTaskContext_bytes 0x38
#define FatVolume_flush_method 0x30
#define FatVolume_mounted 0x8
#define FatVolume_drive_letter 0x10
#define FatVolume_open_method 0x14
#define FatVolume_mount_method 0x48
#define FatVolume_unmount_method 0x4c
#define FatVolume_delete_method 0x5c
#define FatVolume_read_directory_method 0x40
#define FatVolume_close_directory_method 0x44
#define FatVolume_listing 0x60
#define FileHandle_filesystem 0x4
#define FileHandle_writable 0x9
#define FileHandle_path 0xc
#define FileHandle_read_only 0x14
#define FileHandle_descriptor 0x18
#define FileHandle_status 0x1c
#define FileHandle_size 0x20
#define FileHandle_buffer 0x28
#define FileHandle_buffer_bytes 0x2c
#define FileHandle_buffer_count 0x30
#define FileHandle_position 0x34
#define FileHandle_buffered 0x38
#define FileHandle_bytes 0x54
#define FileStat_is_folder 0x0
#define FileStat_is_root 0x1
#define FileStat_modified 0x8
#define FileStat_size 0x18
#define FileStat_bytes 0x48
#define FileVolume_device 0x4
#define FileVolume_file_system 0x8
#define FileVolume_draining 0x19
#define FileVolume_references 0x24
#define FileVolume_lock 0x44
#define FileVolume_scratch_sector 0x50
#define FillState_color 0x4
#define FillState_mode 0x8
#define FillState_rect 0xc
#define FillState_surface 0x1c
#define FillState_first_word 0x20
#define FillState_stride 0x24
#define FillState_last_word_index 0x28
#define FillState_left_bit 0x2c
#define FillState_right_bit 0x30
#define FillState_first_mask 0x34
#define FillState_last_mask 0x38
#define FixedPool_magic 0x0
#define FixedPool_slot_size 0x4
#define FixedPool_slots 0x8
#define FixedPool_chunks 0xc
#define FixedPoolChunk_magic 0x0
#define FixedPoolChunk_pool 0x4
#define FixedPoolChunk_next 0x8
#define FixedPoolChunk_slots 0xc
#define FixedPoolChunk_free 0x10
#define FixedPoolChunk_first 0x14
#define FixedPoolChunk_last 0x18
#define FixedPoolChunk_free_list 0x1c
#define FixedPoolChunk_bytes 0x20
#define Font_glyph_set_method 0x28
#define Font_uses_glyph_set_method 0x14
#define Font_build_glyphs_method 0x1c
#define Font_build_strike_method 0x18
#define Font_open_method 0x2c
#define Font_close_method 0x30
#define Font_glyph_index_method 0x8
#define Font_glyph_metrics_method 0xc
#define Font_built_glyph_method 0x20
#define Font_render_glyph_method 0x3c
#define Font_size 0x48
#define Font_style 0x4c
#define Font_max_advance 0x50
#define Font_ascent 0x52
#define Font_descent 0x54
#define Font_line_gap 0x56
#define FontCache_scanned 0x0
#define FontCache_files 0x4
#define FontCache_scaled_fonts 0x8
#define FontFile_path 0x0
#define FontFile_face 0x8
#define FontFile_references 0xc
#define FontFile_bytes 0x10
#define FontFileRecord_path 0x0
#define FontFileRecord_family 0x8
#define FontFileRecord_style 0x10
#define FontFileRecord_bytes 0x14
#define FontHandle_font 0x0
#define FontHandle_bytes 0x8
#define FontResource_family 0x0
#define FontResource_size 0x4
#define FontResource_style 0x8
#define FontResource_bytes 0xc
#define FrameClient_before_method 0x0
#define FrameClient_after_method 0x4
#define GLAlbumArtAnimation_renderer 0x128
#define GLAlbumArtView_frame_client 0xa4
#define GLAlbumArtView_animation 0xac
#define GLAlbumArtView_composite_copy 0xb4
#define GLAlbumArtView_composite_buffer 0xb5
#define GLAlbumArtView_own_layer_mode 0xb8
#define GLAlbumArtView_own_layer_only 0xb9
#define GLAlbumArtView_cover_loaded 0xba
#define GLContext_clear_color 0x8a4
#define GLContext_shader_cache 0x918
#define GLContext_tile 0xa8c
#define GLContext_textures 0xab8
#define GLQuadMesh_points 0x0
#define GLQuadMesh_colors 0x4
#define GLQuadMesh_texture 0x8
#define GLQuadMesh_texture_coordinates 0xc
#define GLQuadMesh_before_draw 0x10
#define GLQuadMesh_red 0x14
#define GLQuadMesh_green 0x18
#define GLQuadMesh_blue 0x1c
#define GLQuadMesh_alpha 0x20
#define GLQuadMesh_blend 0x24
#define GLQuadMesh_bytes 0x28
#define GLShaderCache_code 0x0
#define GLShaderCache_code_used 0x4
#define GLShaderCache_code_bytes 0x8
#define GLShaderCache_records 0xc
#define GLShaderCache_newest 0x10
#define GLShaderCache_oldest 0x14
#define GLShaderCache_record_count 0x18
#define GLShaderCache_record_limit 0x1c
#define GLShaderCache_registered_count 0x20
#define GLShaderCache_registered_limit 0x24
#define GLShaderCache_keep_share 0x28
#define GLShaderCache_bytes 0x2c
#define GLShaderRecord_newer 0x0
#define GLShaderRecord_older 0x4
#define GLShaderRecord_state 0x8
#define GLShaderRecord_code 0xbc
#define GLShaderRecord_code_bytes 0xc0
#define GLShaderRecord_flags 0xc4
#define GLShaderRecord_kind 0xc8
#define GLShaderRecord_bytes 0xcc
#define GLTexture_texels 0x0
#define GLTexture_width_log2 0x4
#define GLTexture_height_log2 0x8
#define GLTile_color 0x0
#define GLTile_depth 0x4
#define GLTile_color_stride 0xc
#define GLTile_color_shift 0x10
#define GLTile_depth_shift 0x12
#define GLTile_surface 0x34
#define GLTile_texture 0x1c
#define GLTile_cover_tile_function 0x50
#define GLTile_cover_spans_function 0x54
#define GLTile_draw_function 0x58
#define GLTile_varying_count 0x6c
#define GLTile_texture_varying 0x78
#define GLTile_mipmaps 0x80
#define GLTileCoverageInput_inverse_w 0x0
#define GLTileCoverageInput_inverse_w_tile_step_x 0x4
#define GLTileCoverageInput_inverse_w_tile_step_y 0x8
#define GLTileCoverageInput_varyings 0x20
#define GLTileCoverageInput_depth 0x10
#define GLTileCoverageInput_depth_step_x 0x14
#define GLTileCoverageInput_depth_step_y 0x18
#define GLTileCoverageInput_x 0xb0
#define GLTileCoverageInput_y 0xb4
#define GLTileInputVarying_value 0x0
#define GLTileInputVarying_tile_step_x 0x4
#define GLTileInputVarying_tile_step_y 0x8
#define GLTileInputVarying_row_step 0xc
#define GLTileInputVarying_bytes 0x10
#define GLTileVarying_left 0x0
#define GLTileVarying_left_step 0x4
#define GLTileVarying_right 0x8
#define GLTileVarying_right_step 0xc
#define GLTileVarying_bytes 0x10
#define GLTileVaryings_s 0x40
#define GLTileVaryings_t 0x50
#define GLVertexArray_buffer 0x0
#define GLVertexArray_data 0x4
#define GLVertexArray_count 0x8
#define GLVertexArray_components 0xc
#define GLVertexArray_animated_values 0x10
#define GLVertexArray_bytes 0x14
#define GameAPIInterface_id 0x0
#define GameAPIInterface_function_count 0x10
#define GameAPIInterface_bytes 0x14
#define GameAPIModule_name 0x0
#define GameAPIModule_interface_count 0x20
#define GameAPIModule_function_count 0x24
#define GameAPIModule_next 0x28
#define GameAPIModule_functions 0x2c
#define GameArtworkProvider_games_service 0x4
#define GameArtworkProvider_bytes 0x8
#define GameArtworkProvider_get_image_location_method 0x20
#define GameAudioBridge_player 0x0
#define GameAudioBridge_playback_changed 0xd
#define GameBacklight_level 0x0
#define GameBacklight_dimmed 0x4
#define GameBacklight_set 0x5
#define GameDateTime_second 0x0
#define GameDateTime_minute 0x4
#define GameDateTime_hour 0x8
#define GameDateTime_day 0xc
#define GameDateTime_month 0x10
#define GameDateTime_year 0x14
#define GameDateTime_bytes 0x18
#define GameDirectoryEntry_name 0x0
#define GameDirectoryEntry_is_directory 0x8
#define GameDirectoryEntry_next 0xc
#define GameDirectoryEntry_bytes 0x10
#define GameDirectoryList_first 0x0
#define GameDirectoryList_cursor 0x4
#define GameDirectoryList_status 0x8
#define GameDirectoryList_bytes 0xc
#define GameFileCompletion_size 0x8
#define GameFileQueueEntry_request 0x0
#define GameFileQueueEntry_path 0x4
#define GameFileQueueEntry_volume 0xc
#define GameFileQueueEntry_read_only 0xd
#define GameFileQueueEntry_create 0xe
#define GameFileQueueEntry_name 0x10
#define GameFileQueueEntry_next 0x18
#define GameFileQueueEntry_bytes 0x20
#define GameFileRequest_next 0x0
#define GameFileRequest_type 0x10
#define GameFileRequest_completion 0x14
#define GameFileRequest_offset 0x18
#define GameFileRequest_whence 0x1c
#define GameFileRequest_buffer 0x20
#define GameFileRequest_length 0x24
#define GameFileRequest_result 0x28
#define GameFileRequest_transferred 0x2c
#define GameFileRequest_size 0x30
#define GameFileRequest_handle 0x34
#define GameFileService_storage 0x8
#define GameFileService_handles 0xc
#define GameFileService_lists 0x10
#define GameFileService_lock 0x14
#define GameFileService_queue_head 0x28
#define GameFileService_queue_tail 0x2c
#define GameFrameInput_state 0x0
#define GameFrameInput_events 0x30
#define GameFrameInput_completed_requests 0x2c
#define GameFrameInput_pixels 0x38
#define GameFrameInput_bytes 0x100
#define GameFrameOutput_state 0x0
#define GameFrameOutput_end_value 0x24
#define GameFrameOutput_end_flag_28 0x28
#define GameFrameOutput_end_flag_29 0x29
#define GameFrameOutput_end_flag_2a 0x2a
#define GameFrameOutput_bytes 0xf8
#define GameImageFormat_height 0x0
#define GameImageFormat_width 0x4
#define GameImageFormat_row_bytes 0x8
#define GameImageFormat_bits_per_pixel 0x18
#define GameImageFormat_pixel_format 0x1c
#define GameImageFormat_bytes 0x20
#define GameImageHeader_magic 0x0
#define GameImageHeader_version 0x4
#define GameImageHeader_entry_count 0x8
#define GameImageHeader_imports 0x10
#define GameImageHeader_entries 0x14
#define GameImageHeader_bytes 0x28
#define GameImport_name 0x0
#define GameImport_interface_id 0x20
#define GameImport_function_count 0x30
#define GameImport_next 0x34
#define GameImport_stubs 0x38
#define GameInputEvent_button 0x0
#define GameInputEvent_type 0x1
#define GameInputEvent_timestamp 0x4
#define GameInputEvent_next 0x8
#define GameInputEvent_bytes 0xc
#define GameLanguage_preference 0x0
#define GameLanguage_locale 0x4
#define GameLanguage_bytes 0x8
#define GameList_count 0x4
#define GameList_storage 0x8
#define GameList_iterators 0xc
#define GameList_element_bytes 0x10
#define GameList_capacity 0x14
#define GameList_growth 0x18
#define GameList_scratch 0x1c
#define GameList_sorted 0x20
#define GameList_keep_sorted 0x21
#define GameList_comparator 0x24
#define GameList_owns_entries 0x28
#define GameList_bytes 0x2c
#define GameListEntry_name_is_string 0x0
#define GameListEntry_name 0x4
#define GameListEntry_identifier 0x14
#define GameListEntry_artwork_path 0x20
#define GameListEntry_storage 0x28
#define GameListEntry_version 0x2c
#define GameListEntry_user_data_path 0x34
#define GameListEntry_localized_names 0x3c
#define GameListEntry_name_string_id 0x48
#define GameListEntry_bytes 0x50
#define GameLocalizedNames_begin 0x0
#define GameLocalizedNames_end 0x4
#define GameLocalizedNames_capacity_end 0x8
#define GameLocalizedNames_bytes 0xc
#define GameManifest_heap_kb 0x10
#define GameManifest_bytes 0x50
#define GameManifestFile_path 0x0
#define GameManifestFile_volume 0x4
#define GameManifestFile_max_bytes 0x8
#define GameManifestFile_data 0xc
#define GameManifestFile_size 0x10
#define GameManifestFile_loaded 0x14
#define GameManifestFile_bytes 0x18
#define GameManifestParser_text 0x0
#define GameManifestParser_size 0x4
#define GameManifestParser_bytes 0x8
#define GameManifestReader_manifest_path 0x0
#define GameManifestReader_signature_path 0x4
#define GameManifestReader_volume 0x8
#define GameManifestReader_bytes 0xc
#define GameRuntime_frame_input 0x0
#define GameRuntime_frame_output 0x100
#define GameRuntime_frame_time 0x220
#define GameRuntime_frame_interval 0x228
#define GameRuntime_stop_reason 0x244
#define GameRuntime_status 0x245
#define GameRuntime_identifier 0x24c
#define GameRuntime_storage 0x254
#define GameRuntime_entry_count 0x268
#define GameRuntime_init_entry 0x26c
#define GameRuntime_shutdown_entry 0x270
#define GameRuntime_frame_entry 0x27c
#define GameRuntime_game_heap 0x294
#define GameRuntime_file_service 0x298
#define GameRuntime_completed_requests 0x29c
#define GameRuntime_completed_tail 0x2a0
#define GameSaveSlot_path 0x0
#define GameSaveSlot_data 0x8
#define GameSaveSlot_bytes 0xc
#define GameSaveSlot_position 0x10
#define GameSaveSlot_references 0x14
#define GameSaveSlot_dirty 0x18
#define GameSaveSlot_lock 0x1c
#define GameSaveSlot_record_bytes 0x24
#define GameSaveTable_slots 0x0
#define GameSaveTable_total_bytes 0x90
#define GameSetting_id 0x0
#define GameSetting_name 0x4
#define GameSetting_name_bytes 0x8
#define GameSetting_read 0xc
#define GameSetting_argument 0x10
#define GameSetting_bytes 0x14
#define GameSound_data 0x4
#define GameSound_byte_count 0x8
#define GameSound_flag_c 0xc
#define GameSound_sample_rate 0x10
#define GameSound_channels 0x14
#define GameSound_bits_per_sample 0x18
#define GameSound_volume 0x1c
#define GameSound_speed 0x20
#define GameSound_pan 0x24
#define GameSound_lead_in_ms 0x28
#define GameSound_tail_ms 0x2c
#define GameSound_gain 0x30
#define GameSound_voice 0x34
#define GameSound_play_count 0x38
#define GameSound_state 0x3d
#define GameSound_flags 0x3e
#define GameSound_next 0x40
#define GameSound_duck_level 0x44
#define GameSound_duck_ms 0x48
#define GameSound_attached 0x4c
#define GameSound_bytes 0x50
#define GameSurface_color_mode 0x64
#define GameSurface_depth_mode 0x65
#define GameSurface_pixels 0x68
#define GameSurface_depth 0x70
#define GameSurface_shown_surface 0x7c
#define GameSurface_draw_surface 0x80
#define GameSurface_layer 0x84
#define GameSurface_width 0x94
#define GameSurface_height 0x98
#define GameUser_name 0x0
#define GameUser_date_added 0x8
#define GameUser_date_modified 0x12
#define GameUser_id 0x1c
#define GameUser_bytes 0x20
#define GameUserList_count 0x4
#define GameUserList_next_id 0x18
#define GameUserList_dirty 0x1a
#define GamesService_list 0x28
#define GamesService_users 0x54
#define GamesService_play_counts 0x70
#define GamesService_selected_index 0x8c
#define GamesService_list_built 0x90
#define GamesService_game_active 0x100
#define GamesService_artwork_started 0x210
#define GamesService_artwork_center 0x214
#define GamesService_artwork_pending_rows 0x218
#define Genius_builder 0x2c
#define Genius_enabled 0x34
#define Genius_playlist_size 0x36
#define Genius_playlist_min 0x38
#define GeniusController_context_row 0xd4
#define GeniusMix_builder 0x2c
#define GeniusMix_playlist_min 0x38
#define GeniusMix_mix_count 0x3c
#define GeniusMix_selected_index 0x40
#define GeniusMix_selected_view 0x44
#define GeniusMix_playing_view 0x58
#define GeniusMix_building_view 0x6c
#define GeniusMix_library_reference 0x1fc
#define GeniusMixesScreenController_screen_definition 0xd4
#define GeniusMixesScreenController_layout 0x104
#define GeniusScreenController_screen_definition 0xd8
#define GeniusScreenController_layout 0x108
#define GeniusSliderView_well_left_cache 0xa8
#define GeniusSliderView_well_center_cache 0xac
#define GeniusSliderView_well_right_cache 0xb0
#define GeniusSliderView_knob_cache 0xb4
#define GeniusSliderView_fill_cache 0xb8
#define GeniusSliderView_fill_endcap_cache 0xbc
#define GeniusSliderView_icon_cache 0xc0
#define GeniusSliderView_knob_offset 0x14c
#define GeniusSliderView_knob_at_end 0x150
#define GenreRow_token 0x0
#define GenreRow_albums 0x4
#define GenreRow_artists 0x8
#define GenreRow_bytes 0xc
#define GenresScreenController_screen_definition 0xd4
#define GenresScreenController_layout 0x104
#define GlyphCache_font 0x0
#define GlyphCache_strikes 0x4
#define GlyphCache_transient 0x14
#define GlyphCache_lock 0x18
#define GlyphCache_bytes 0x24
#define GlyphMetrics_width 0x4
#define GlyphMetrics_height 0x8
#define GlyphMetrics_advance 0xc
#define GlyphMetrics_left 0xe
#define GlyphMetrics_top 0x12
#define GlyphMetrics_bytes 0x14
#define GlyphStrike_first 0x0
#define GlyphStrike_last 0x2
#define GlyphStrike_map 0x4
#define GlyphStrike_records 0x8
#define GlyphStrike_kind 0xc
#define GlyphStrike_bitmap 0x10
#define GlyphStrike_bytes 0x14
#define GpioPort_config 0x0
#define GpioPort_data 0x4
#define GpioPort_pull_up 0xc
#define GpioPort_unknown_10 0x10
#define GpioPort_bytes 0x20
#define GpioPortConfig_config 0x0
#define GpioPortConfig_pull_up 0x4
#define GpioPortConfig_unknown_10 0x5
#define GpioPortConfig_bytes 0x8
#define GraniteLayerManager_layers_in_use 0x18
#define GraniteLayerManager_running 0x98
#define GraniteLayerManager_sync_semaphore 0x4c
#define GraniteLayerManager_order_changed 0x24
#define GraniteLayerManager_committed 0x25
#define GraniteLayerManager_lock 0x28
#define GraniteLayerManager_driver_callback 0x50
#define GraniteLayerManager_output 0x90
#define GraniteLayerManager_display 0x94
#define GraniteLayerManager_suspended 0xa5
#define GraniteLayerManager_background_color 0x20
#define GraniteLayerManager_tv_standard 0x99
#define GraniteLayerManager_tv_connection 0x9b
#define GraphicsContext_bytes 0x44
#define GraphicsContext_pen_x 0x0
#define GraphicsContext_pen_y 0x4
#define GraphicsContext_mode 0x10
#define GraphicsContext_color 0x11
#define GraphicsContext_background_color 0x15
#define GraphicsContext_bitmap 0x1c
#define GraphicsContext_font 0x20
#define GraphicsContext_font_flags 0x28
#define GraphicsContext_origin_x 0x2c
#define GraphicsContext_origin_y 0x30
#define GraphicsContext_clip_top 0x34
#define GraphicsContext_clip_left 0x38
#define GraphicsContext_clip_bottom 0x3c
#define GraphicsContext_clip_right 0x40
#define H264Regs_references 0x0
#define H264Regs_output_y 0xcc
#define H264Regs_output_cb 0xd0
#define H264Regs_output_cr 0xd4
#define H264Regs_scratch 0xd8
#define H264Regs_slices 0xdc
#define H264Regs_size 0xe0
#define H264Regs_strides 0xe4
#define H264Regs_control 0xe8
#define H264Regs_reset 0xec
#define H264Regs_status 0xf4
#define H264Regs_second_y 0x120
#define H264Regs_second_cb 0x124
#define H264Regs_second_cr 0x128
#define H264Regs_second_enable 0x12c
#define HeadphoneJack_reported 0x0
#define HeadphoneJack_detector 0x4
#define HeapBlock_header 0x0
#define HeapBlock_tag 0x4
#define HeapBlock_task 0x6
#define HeapBlock_data 0x8
#define HeapBlock_next 0x4
#define HeapBlock_previous 0x8
#define HeapBuffer_data 0x0
#define HeapBuffer_magic 0x4
#define HeapBuffer_capacity 0x8
#define HeapBuffer_length 0xc
#define HfsCatalog_signature 0x2
#define HfsCatalogInfo_name 0x12
#define HfsCatalogInfo_attributes 0x1e
#define HfsCatalogInfo_id 0x30
#define HfsCatalogInfo_valence 0x34
#define HfsCatalogInfo_data_length 0x36
#define HfsCatalogInfo_parent 0x64
#define HfsCatalogInfo_bytes 0x6c
#define HfsFork_volume 0x4
#define HfsFork_runs 0x9c
#define HfsFork_run_count 0xe0
#define HfsFork_run_capacity 0xe4
#define HfsFork_bytes 0x108
#define HfsVolume_mounted 0x8
#define HfsVolume_open_method 0x14
#define HfsVolume_mount_method 0x48
#define HfsVolume_close_method 0x18
#define HfsVolume_read_method 0x1c
#define HfsVolume_write_method 0x20
#define HfsVolume_unmount_method 0x4c
#define HfsVolume_delete_method 0x5c
#define HfsVolume_handles 0x3ec
#define HfsVolume_catalog 0x218
#define I2C0Controller_control 0x0
#define I2C0Controller_status 0x4
#define I2C0Controller_data 0xc
#define I2C0Controller_busy 0x10
#define I2C0Controller_transfer_status 0x20
#define I2SDevice_peripheral 0x1c
#define I2SDevice_block 0x1d
#define I2SDevice_direction 0x1e
#define I2SDevice_transmit_high 0x1f
#define I2SDevice_transmit_low 0x20
#define IAPAuthRecord_auth_state 0x4
#define IAPAuthRecord_verifier_kind 0x1c
#define IAPAuthRecord_bytes 0x24
#define IAPDigitalAudioState_active 0x0
#define IAPDigitalAudioState_supported_rates 0x10
#define IAPDigitalAudioState_sample_rate 0x14
#define IAPIncomingThread_queue_lock 0x130
#define IAPIncomingThread_manager 0x150
#define IAPIncomingThread_free_slots 0x23c
#define IAPIncomingThread_bytes 0x240
#define IAPManagerState_mode 0x0
#define IAPManagerState_previous_mode 0x1
#define IAPManagerState_manager 0x4
#define IAPPacket_transport 0x0
#define IAPPacket_payload 0x8
#define IAPPacket_payload_length 0xc
#define IAPPacket_lingo 0xe
#define IAPPacket_command 0x10
#define IAPPacket_frame 0x14
#define IAPPacket_frame_length 0x18
#define IAPPacket_bytes 0x24
#define IAPPort_transport 0x8
#define IAPPort_bytes 0x20
#define IAPStorageFile_file 0x0
#define IAPStorageFile_feature 0x8
#define IAPStorageFile_bytes 0x210
#define IRQFrame_spsr 0x0
#define IRQFrame_r0 0x4
#define IRQFrame_lr 0x38
#define IRQFrame_pc 0x3c
#define IRQFrame_bytes 0x40
#define ITunesDBHash_stream 0x0
#define ITunesDBHash_outer_key 0x4
#define ITunesDBHash_device_id 0x44
#define ITunesDBHash_bytes 0x5c
#define ITunesDBHeader_database_id 0x18
#define ITunesDBHeader_hash_scheme 0x30
#define ITunesDBHeader_unknown_32 0x32
#define ITunesDBHeader_hash 0x58
#define ITunesDBHeader_signature 0x72
#define ITunesDBTrackList_magic 0x0
#define ITunesDBTrackList_header_bytes 0x4
#define ITunesDBTrackList_count 0x8
#define ITunesDBTrackList_bytes 0x5c
#define ITunesReader_file 0x40000
#define ITunesReader_owner 0x40004
#define ITunesReader_header 0x40018
#define ITunesReader_device_id 0x400f0
#define ITunesReader_swapped 0x400e3
#define ITunesUEpisodesScreenController_screen_definition 0xd0
#define ITunesUEpisodesScreenController_layout 0x100
#define ITunesUScreenController_screen_definition 0xd8
#define ITunesUScreenController_layout 0x108
#define ImageViewDescriptor_source 0x74
#define ImportedSysInfo_firewire_guid 0x38
#define InputEvent_kind 0x4
#define InputEvent_wheel_delta 0xc
#define InputEvent_wheel_speed 0x14
#define InputEvent_key 0x10
#define InputEvent_wheel_flags 0x10
#define Interrupt_number 0x0
#define Interrupt_handler 0x4
#define Interrupt_bytes 0x8
#define InterruptController_vic_enable 0x0
#define InterruptController_handlers 0x8
#define ItemTableBinding_item_table 0x4
#define JpegOutput_y 0x20
#define JpegOutput_cb 0x24
#define JpegOutput_cr 0x28
#define JpegOutput_width 0x2c
#define JpegOutput_height 0x30
#define JpegRequest_format_index 0x0
#define JpegRequest_height 0x4
#define JpegRequest_width 0x8
#define JpegRequest_row_bytes 0xc
#define JpegRequest_pixel_format 0x20
#define JpegRequest_flag 0x24
#define JpegRequest_pixel_bytes 0x28
#define JpegRequest_block 0x2c
#define JpegRequest_pixels 0x30
#define JpegRequest_bytes 0x34
#define KernelMailbox_messages 0x0
#define KernelMailbox_waiters 0x4
#define KernelMailbox_semaphore 0xc
#define KernelMailbox_received 0x10
#define KernelMailbox_bytes 0x14
#define KernelMessage_next 0x0
#define KernelMessage_sender 0x4
#define KernelMessage_priority 0x8
#define KernelMessage_semaphore 0xc
#define KernelMessage_payload 0x10
#define KernelQueue_body 0x0
#define KernelQueue_width 0x4
#define KernelQueue_depth 0x8
#define KernelQueue_index 0xc
#define KernelQueue_count 0x10
#define KernelQueue_waiters 0x14
#define KernelQueue_full_semaphore 0x1c
#define KernelQueue_not_empty_semaphore 0x20
#define KernelQueue_empty_semaphore 0x24
#define KernelQueue_not_full_semaphore 0x28
#define KernelQueue_puts 0x2c
#define KernelQueue_peak 0x30
#define KernelQueue_bytes 0x34
#define KernelResource_owner 0x0
#define KernelResource_nesting 0x4
#define KernelResource_waiters 0x8
#define KernelResource_saved_priority 0x10
#define KernelResource_inherit 0x14
#define KernelResource_locks 0x18
#define KernelResource_conflicts 0x1c
#define KernelResource_bytes 0x20
#define KernelTask_next 0x0
#define KernelTask_previous 0x4
#define KernelTask_entry 0xc
#define KernelTask_context 0x10
#define KernelTask_stack 0x14
#define KernelTask_stack_bytes 0x18
#define KernelTask_status 0x1c
#define KernelTask_number 0x20
#define KernelTask_priority 0x24
#define KernelTask_thread 0x2c
#define KernelTask_run_ticks 0x30
#define KernelTask_bytes 0x34
#define KernelTask_timer 0x8
#define KernelTask_time_slice_left 0x28
#define KernelTask_time_slice 0x29
#define KernelTimer_next 0x0
#define KernelTimer_previous 0x4
#define KernelTimer_expiry_tick 0x8
#define KernelTimer_period 0xc
#define KernelTimer_task 0x10
#define KernelTimer_active 0x14
#define KernelTimer_kind 0x18
#define KernelTimer_semaphore 0x1c
#define KernelTimer_bytes 0x20
#define KeyRepeat_held_key 0x2
#define KeyRepeat_repeat_delay 0xc
#define KeyRepeat_repeat_period 0x10
#define KeyRepeat_hold_time 0x1c
#define KeyboardView_context 0xc4
#define KeyboardView_well_left_cache 0x1f4
#define KeyboardView_well_center_cache 0x1f8
#define KeyboardView_well_right_cache 0x1fc
#define KeyboardView_letter_color 0x1cd
#define KeyboardView_selected_letter_color 0x1d1
#define LanguageBanks_banks 0x10
#define LanguageBanks_bytes 0x30
#define LanguageResourceService_date_strings 0x48
#define LanguageResourceService_time_format_24 0x4c8
#define LanguageResourceService_format_date_method 0x84
#define LanguageResourceService_format_date_string_method 0x88
#define LanguageResourceService_format_pattern_method 0x8c
#define LanguageResourceService_format_pattern_raw_method 0x90
#define Layout_screen_list_record 0x4
#define Layout_id 0x8
#define Layout_instances 0x10
#define Layout_instances_end 0x14
#define Layout_events 0x38
#define Layout_events_loaded 0x54
#define Layout_screen 0x58
#define Layout_kind 0xc
#define Layout_bytes 0x5c
#define LayoutInstance_id 0x8
#define LayoutManager_screen 0x20
#define LayoutManager_state_key 0x24
#define LayoutManager_selection_model 0x34
#define LayoutManager_template_owner 0x38
#define LayoutManager_layout 0x28
#define LayoutManager_kind 0x2c
#define LayoutManager_screen_states 0x3c
#define LayoutManager_pending_animations 0x58
#define LayoutManager_pending_timers 0x74
#define LayoutManager_saved_transition 0x80
#define LayoutManager_layer0_moved 0x98
#define LayoutManager_layer1_moved 0x99
#define LayoutManager_layer2_moved 0x9a
#define LayoutManager_layer4_moved 0x9b
#define LayoutManager_layer_order_changed 0xa3
#define LayoutManager_list_slide 0xa5
#define LayoutManager_transition_serial 0x70
#define LayoutManager_start_time 0x84
#define LayoutManager_screen_state 0x88
#define LayoutManager_instance_group 0xcd
#define LayoutManager_list_sliding 0xcc
#define LayoutManager_transition_window 0xc8
#define LayoutManager_memory_window_token 0x14
#define LayoutManager_memory_window_heap 0x1c
#define LayoutScreen_id 0x4
#define LcdPanelDescriptor_width 0x0
#define LcdPanelDescriptor_height 0x2
#define LcdPanelDescriptor_mode 0x4
#define LcdPanelDescriptor_orientation 0x5
#define LcdPanelDescriptor_power 0x8
#define LcdPanelDescriptor_set_window 0xc
#define LcdPanelDescriptor_set_mode 0x10
#define LcdPanelDescriptor_bytes 0x28
#define LcdPanelState_powered 0x0
#define LcdPanelState_descriptor 0x4
#define LcdPanelState_lock 0x8
#define LcdPanelState_semaphore 0xc
#define LcdRegs_control 0x0
#define LcdRegs_command 0x4
#define LcdRegs_status 0x1c
#define LcdRegs_data 0x40
#define LcdRegs_pipe_open 0x70
#define LcdRegs_pipe_size 0x74
#define LcdRegs_frame_control 0x80
#define LcdRegs_frame_status 0x8c
#define LegacyPath_volume 0x0
#define LegacyPath_text 0x2
#define LegacyPath_bytes 0x102
#define LibraryBrowser_delete_method 0x1c
#define LibraryBrowser_reset_method 0x38
#define LibraryBrowser_select_value_method 0x44
#define LibraryBrowser_kind_masks_method 0x5c
#define LibraryBrowser_get_kind_masks_method 0xac
#define LibraryBrowser_artist_sort_method 0xd8
#define LibraryBrowser_order_selector_3_method 0xdc
#define LibraryBrowser_order_selector_0_method 0xe0
#define LibraryBrowser_order_selector_2_method 0xe4
#define LibraryBrowser_order_selector_9_method 0xe8
#define LibraryBrowser_order_selector_4_method 0xec
#define LibraryBrowser_order_selector_5_method 0xf0
#define LibraryBrowser_order_selector_8_method 0xf4
#define LibraryBrowser_order_selector_7_method 0xf8
#define LibraryBrowser_order_selector_6_method 0xfc
#define LibraryBrowser_select_artist_method 0x40
#define LibraryBrowser_select_genre_method 0x48
#define LibraryBrowser_select_composer_method 0x4c
#define LibraryBrowser_build_songs_method 0x108
#define LibraryBrowser_build_genres_method 0x114
#define LibraryBrowser_build_composers_method 0x118
#define LibraryBrowser_build_podcasts_method 0x128
#define LibraryBrowser_select_podcast_method 0x54
#define LibraryBrowser_podcast_value_method 0x154
#define LibraryBrowser_podcast_name_method 0x19c
#define LibraryBrowser_podcast_episode_count_method 0x258
#define LibraryBrowser_podcast_video_method 0x25c
#define LibraryBrowser_podcast_new_episodes_method 0x260
#define LibraryBrowser_build_itunes_u_method 0x12c
#define LibraryBrowser_select_itunes_u_method 0x1f0
#define LibraryBrowser_itunes_u_value_method 0x238
#define LibraryBrowser_itunes_u_name_method 0x268
#define LibraryBrowser_itunes_u_episode_count_method 0x26c
#define LibraryBrowser_itunes_u_video_method 0x270
#define LibraryBrowser_itunes_u_new_episodes_method 0x274
#define LibraryBrowser_build_series_method 0x11c
#define LibraryBrowser_build_seasons_method 0x120
#define LibraryBrowser_select_series_method 0x50
#define LibraryBrowser_select_season_method 0x58
#define LibraryBrowser_series_value_method 0x150
#define LibraryBrowser_season_number_method 0x158
#define LibraryBrowser_series_season_count_method 0x18c
#define LibraryBrowser_series_episode_count_method 0x190
#define LibraryBrowser_season_episode_count_method 0x194
#define LibraryBrowser_series_artwork_id_method 0x254
#define LibraryBrowser_release_date_method 0x1a4
#define LibraryBrowser_video_playlist_count_method 0x1cc
#define LibraryBrowser_video_playlist_value_method 0x1d0
#define LibraryBrowser_order_flag_method 0x100
#define LibraryBrowser_get_order_flag_method 0x104
#define LibraryBrowser_build_artists_method 0x10c
#define LibraryBrowser_artist_name_method 0x168
#define LibraryBrowser_genre_name_method 0x178
#define LibraryBrowser_composer_name_method 0x184
#define LibraryBrowser_song_title_method 0x164
#define LibraryBrowser_album_tracks_method 0x174
#define LibraryBrowser_artist_albums_method 0x248
#define LibraryBrowser_genre_albums_method 0x17c
#define LibraryBrowser_genre_artists_method 0x180
#define LibraryBrowser_artist_value_method 0x138
#define LibraryBrowser_genre_value_method 0x148
#define LibraryBrowser_composer_value_method 0x14c
#define LibraryBrowser_album_artwork_id_method 0x144
#define LibraryBrowser_song_item_method 0x22c
#define LibraryBrowser_playlist_count_method 0x1bc
#define LibraryBrowser_playlist_value_method 0x1c0
#define LibraryBrowser_select_list_method 0x1ec
#define LibraryBrowser_current_list_method 0x1f4
#define LibraryBrowser_on_the_go_list_method 0x23c
#define LibraryBrowser_list_count_method 0x1b4
#define LibraryBrowser_list_method 0x288
#define LibraryBrowser_genius_mix_count_method 0x280
#define LibraryBrowser_genius_mix_method 0x284
#define LibraryBrowser_build_albums_method 0x110
#define LibraryBrowser_album_value_method 0x13c
#define LibraryBrowser_album_name_method 0x16c
#define LibraryBrowser_album_subtitle_method 0x170
#define LibraryBrowser_album_artwork_method 0x234
#define LibraryBrowser_jump_label_method 0x24c
#define LibraryBrowser_song_jump_label_method 0x240
#define LibraryBrowser_browser 0x40
#define LibraryBrowser_item_flags 0x44
#define LibraryBrowser_ownership 0x45
#define LibraryBrowser_bytes 0x48
#define LibraryModelRefBlock_model 0x0
#define LibraryModelRefBlock_count 0x4
#define LibraryModelRefBlock_lock 0x8
#define LibraryModelRefBlock_bytes 0xc
#define ListChildView_selected_row 0xe8
#define ListChildView_has_selection 0xec
#define ListChildView_is_selected_method 0x178
#define ListInterface_select_method 0x174
#define ListView_row_model 0xe8
#define ListView_row_view 0xec
#define ListView_selected_row_view 0xf0
#define ListView_first_row 0x100
#define ListView_row_end 0x104
#define ListView_options 0x124
#define ListView_flash_row 0x154
#define ListView_flash_count 0x158
#define ListView_flash_timer 0x128
#define ListView_flash_row_method 0x194
#define ListView_use_selected_row_view 0x159
#define ListView_wheel_accumulator 0x1d8
#define ListView_wheel_threshold 0x1dc
#define ListView_bytes 0x1e0
#define ListenerList_add_method 0x0
#define ListenerList_remove_method 0x4
#define ListenerList_notify_slot0_method 0x10
#define ListenerList_notify_slot4_method 0x14
#define ListenerList_lock 0x20
#define LoadProgress_stage 0x0
#define LoadProgress_stage_value 0x4
#define LoadProgress_stage_base 0x8
#define LoadProgress_total 0xc
#define LoadProgress_weights 0x10
#define LoadProgress_bytes 0x2c
#define LocaleDateTime_month_names 0x0
#define LocaleDateTime_short_month_names 0x180
#define LocaleDateTime_weekday_names 0x1f8
#define LocaleDateTime_short_weekday_names 0x2d8
#define LocaleDateTime_am 0x31e
#define LocaleDateTime_pm 0x326
#define LocaleDateTime_ampm_width 0x32e
#define LocaleDateTime_full 0x32f
#define LocaleDateTime_long_date 0x36f
#define LocaleDateTime_time_24_seconds 0x38f
#define LocaleDateTime_day_month_time 0x39f
#define LocaleDateTime_month_day 0x3bf
#define LocaleDateTime_day_short_month 0x3cf
#define LocaleDateTime_numeric_month_year 0x3df
#define LocaleDateTime_short_month_year 0x3ef
#define LocaleDateTime_numeric_date 0x3ff
#define LocaleDateTime_medium_date 0x40f
#define LocaleDateTime_medium_date_short_year 0x41f
#define LocaleDateTime_short_time 0x42f
#define LocaleDateTime_short_time_no_ampm 0x43f
#define LocaleDateTime_date_order_first 0x457
#define LocaleDateTime_date_separator_first 0x458
#define LocaleDateTime_date_order_second 0x45c
#define LocaleDateTime_date_separator_second 0x45d
#define LocaleDateTime_date_order_third 0x461
#define LocaleDateTime_bytes 0x480
#define LocaleDateTimeResource_month_names 0x0
#define LocaleDateTimeResource_short_month_names 0x30
#define LocaleDateTimeResource_weekday_names 0x60
#define LocaleDateTimeResource_short_weekday_names 0x7c
#define LocaleDateTimeResource_am 0x98
#define LocaleDateTimeResource_pm 0x9c
#define LocaleDateTimeResource_full 0xa4
#define LocaleDateTimeResource_long_date 0xa8
#define LocaleDateTimeResource_time_24_seconds 0xac
#define LocaleDateTimeResource_day_month_time 0xb0
#define LocaleDateTimeResource_month_day 0xb4
#define LocaleDateTimeResource_day_short_month 0xb8
#define LocaleDateTimeResource_numeric_month_year 0xbc
#define LocaleDateTimeResource_short_month_year 0xc0
#define LocaleDateTimeResource_numeric_date 0xc4
#define LocaleDateTimeResource_medium_date 0xc8
#define LocaleDateTimeResource_medium_date_short_year 0xcc
#define LocaleDateTimeResource_short_time 0xd0
#define LocaleDateTimeResource_short_time_no_ampm 0xd4
#define LocaleDateTimeResource_date_order_first 0xdc
#define LocaleDateTimeResource_date_separator_first 0xe0
#define LocaleDateTimeResource_date_order_second 0xe4
#define LocaleDateTimeResource_date_separator_second 0xe8
#define LocaleDateTimeResource_date_order_third 0xec
#define LocaleDateTimeResource_bytes 0x108
#define MP3Parser_file 0x4
#define MP3Parser_duration_ms 0x8
#define MP3Parser_audio_offset 0xc
#define MP3Parser_channels 0x10
#define MP3Parser_bitrate 0x14
#define MP3Parser_sample_rate 0x18
#define MP3Parser_bits 0x1c
#define MP3Parser_position 0x20
#define MP3Parser_samples_per_frame 0x24
#define MP3Parser_descriptor 0x28
#define MP3Parser_block_start_ms 0x2c
#define MP3Parser_version 0x30
#define MP3Parser_layer 0x34
#define MP3Parser_header 0x38
#define MP3Parser_name 0x3c
#define MP3Parser_ms_scale 0x48
#define MP3Parser_sample_position 0x50
#define MP3Parser_frame_count 0x58
#define MP3Parser_skip_info_frame 0x5c
#define MP3Parser_seek_table_kind 0x5d
#define MP3Parser_seek_table 0x5e
#define MP3Parser_audio_bytes 0x600
#define MP3Parser_vbri_entries 0x604
#define MP3Parser_vbri_entry_bytes 0x608
#define MP3Parser_vbri_scale 0x60c
#define MP3Parser_vbri_frames_per_entry 0x610
#define MP3Parser_has_info_frame 0x614
#define MP3Parser_info_frame_offset 0x618
#define MP3Parser_gapless_enabled 0x61c
#define MP3Parser_gapless_bytes 0x620
#define MP3Parser_gapless_end_offset 0x624
#define MP3Parser_gapless_end_ms 0x628
#define MP3Parser_file_size 0x62c
#define MP3Parser_opened 0x630
#define MP3Parser_bytes 0x638
#define MP4ALACDescription_bit_depth 0x5
#define MP4ALACDescription_channels 0x9
#define MP4ALACDescription_avg_bitrate 0x10
#define MP4ALACDescription_sample_rate 0x14
#define MP4ALACDescription_config_bytes 0x18
#define MP4ALACDescription_config 0x1c
#define MP4ALACDescription_bytes 0x20
#define MP4AudioDescription_channels 0x0
#define MP4AudioDescription_sample_rate 0x4
#define MP4AudioDescription_object_type 0x9
#define MP4AudioDescription_avg_bitrate 0x14
#define MP4AudioDescription_config_bytes 0x18
#define MP4AudioDescription_config 0x1c
#define MP4AudioDescription_bytes 0x24
#define MP4EditList_count 0x0
#define MP4EditList_entries 0x4
#define MP4Parser_file 0x8
#define MP4Parser_audio_desc 0x48
#define MP4Parser_alac_desc 0x4c
#define MP4Parser_mp4v_desc 0x50
#define MP4Parser_avc1_desc 0x54
#define MP4Parser_duration_ms 0x58
#define MP4Parser_movie_timescale 0x64
#define MP4Parser_audio_track 0x1b8
#define MP4Parser_audio_fourcc 0x1c0
#define MP4Parser_video_crypto_slot 0x1c8
#define MP4SampleSizeTable_constant_size 0x0
#define MP4SampleSizeTable_count 0x4
#define MP4SampleSizeTable_window_first 0x8
#define MP4SampleSizeTable_window 0xc
#define MP4SampleTable_count 0x0
#define MP4SampleTable_window_first 0x4
#define MP4SampleTable_window 0x8
#define MP4SampleToChunkEntry_first_chunk 0x0
#define MP4SampleToChunkEntry_samples_per_chunk 0x4
#define MP4SampleToChunkEntry_description 0x8
#define MP4SampleToChunkEntry_bytes 0xc
#define MP4TimeToSampleEntry_count 0x0
#define MP4TimeToSampleEntry_delta 0x4
#define MP4TimeToSampleEntry_bytes 0x8
#define MP4Track_atom_schema 0x8
#define MP4Track_sample_sizes 0xc
#define MP4Track_chunk_offsets 0x10
#define MP4Track_sample_to_chunk 0x14
#define MP4Track_time_to_sample 0x18
#define MP4Track_edits 0x1c
#define MP4Track_crypto_slot 0x20
#define MP4Track_chunk_offset_atom 0x48
#define MP4Track_sample_size_atom 0x58
#define MP4Track_sample_to_chunk_atom 0x60
#define MP4Track_sample 0x68
#define MP4Track_sample_to_chunk_index 0x6c
#define MP4Track_chunk 0x70
#define MP4Track_sample_in_chunk 0x74
#define MP4Track_chunk_byte_offset 0x78
#define MP4Track_timescale 0x7c
#define MP4Track_time_to_sample_run 0x84
#define MP4Track_presentation_time 0x88
#define MP4Track_decode_time 0x90
#define MP4Track_duration 0x98
#define MP4Track_time_to_sample_index 0xa0
#define MP4Track_edit_index 0xa4
#define MP4Track_edit_media_start 0xa8
#define MP4Track_edit_media_end 0xb0
#define MP4Track_edit_duration 0xb8
#define MP4Track_duration_ms 0xc8
#define MP4Track_bytes 0xd8
#define MPScrollBarView_minimum_thumb_height 0x2e0
#define MPScrollBarView_shown_width 0x2e4
#define MPScrollBarView_thumb_rect 0x2e8
#define MPScrollBarView_alpha 0x52c
#define MPScrollBarView_fade_ended 0x578
#define MPScrollBarView_bytes 0x580
#define MainHeap_free_bytes 0x0
#define MainHeap_total_bytes 0x4
#define MainHeap_used_bytes 0x8
#define MainHeap_regions 0x10
#define MainHeap_region_count 0xb0
#define MainHeap_lock_ready 0xb4
#define MainHeap_lock 0xb8
#define MainHeap_free_list 0xd0
#define MainMediaMenu_preview_kind 0xb0
#define MainMediaMenu_library_cache_valid 0xb1
#define MainMediaMenu_library_cache_result 0xc0
#define MainMediaMenuScreenController_screen_definition 0xc8
#define MainMediaMenuScreenController_bytes 0x104
#define MainMenuController_opens_other_screen 0xc7
#define MarqueeLine_text 0x0
#define MarqueeLine_cache 0xc
#define MarqueeLine_cache_bounds 0x50
#define MarqueeLine_width 0x60
#define MarqueeLine_cycle_width 0x64
#define MarqueeLine_scroll 0x68
#define MarqueeLine_bytes 0x6c
#define MarqueeTextView_text 0x220
#define MarqueeTextView_measured_for 0x228
#define MarqueeTextView_update_text_method 0x130
#define MarqueeTextView_gap 0x238
#define MarqueeTextView_padding 0x23c
#define MarqueeTextView_text_width 0x240
#define MarqueeTextView_line_count 0x244
#define MarqueeTextView_lines 0x248
#define MeCCACodecImage_entry_count 0x0
#define MeCCACodecImage_entries 0x4
#define MeCCACodecImageEntry_memory 0x0
#define MeCCACodecImageEntry_load_pass 0x1
#define MeCCACodecImageEntry_words 0x4
#define MeCCACodecImageEntry_segments 0x8
#define MeCCACodecImageEntry_bytes 0xc
#define MeCCACodecSegment_address 0x0
#define MeCCACodecSegment_next 0x4
#define MeCCACodecSegment_words 0x8
#define MeCCACodecSegment_data 0xc
#define MeCCADecoder_position 0x8
#define MeCCADecoder_chunk_ms 0xc
#define MeCCADecoder_channels 0x14
#define MeCCADecoder_stream_id 0x18
#define MeCCADecoder_end_ms 0x1c
#define MeCCADecoder_gapless 0x28
#define MeCCADecoder_pregap 0x30
#define MeCCADecoder_postgap 0x34
#define MeCCADecoder_sample_count 0x38
#define MeCCADecoder_paused 0x44
#define MeCCADecoder_wake_deferred 0x46
#define MeCCADecoder_reload_image 0x47
#define MeCCADecoder_state 0x4c
#define MeCCADecoder_rate 0x50
#define MeCCADecoder_bitrate 0x54
#define MeCCADecoder_codec 0x58
#define MeCCADecoder_alac_config 0x59
#define MeCCADecoder_aac_config 0x5d
#define MeCCADecoder_duration_ms 0x64
#define MeCCADecoder_frames 0x68
#define MeCCADecoder_decrypt_buffer 0x6c
#define MeCCADecoder_samples_per_frame 0x74
#define MeCCADecoder_codec_delay 0x78
#define MeCCADecoder_skip_until 0x7c
#define MeCCADecoder_tail 0x80
#define MeCCADecoder_output_samples 0x84
#define MeCCADecoder_end_frame 0x88
#define MeCCADecoder_end_clamp_off 0x8c
#define MeCCADecoder_resync 0x8d
#define MeCCADecoder_interrupt 0x90
#define MeCCADecoder_engine_loaded 0x94
#define MeCCAEngineConfig_flags 0x0
#define MeCCAEngineConfig_word_2 0x2
#define MeCCAEngineConfig_params 0x4
#define MeCCAEngineConfig_alac_params 0x4
#define MeCCAEngineConfig_audible_rate 0x4
#define MeCCAEngineConfig_heaac_rate_high 0x4
#define MeCCAEngineConfig_aac_rate_index 0x6
#define MeCCAEngineConfig_heaac_rate_low 0x6
#define MeCCAEngineState_engine 0x0
#define MeCCAEngineState_result 0x2
#define MeCCAEngineState_status 0x4
#define MeCCAEngineState_config 0x8
#define MeCCAEngineState_slots 0xc
#define MeCCAEngineState_pcm 0x10
#define MeCCAEngineState_slot 0x14
#define MeCCAEngineState_descriptor 0x18
#define MeCCAEngineState_input 0x20
#define MeCCAEngineState_chain 0x24
#define MeCCAEngineStatus_flags 0x0
#define MeCCAEngineStatus_error 0x2
#define MeCCAEngineStatus_word_4 0x4
#define MeCCAEngineStatus_word_6 0x6
#define MeCCAMemoryMapEntry_valid 0x0
#define MeCCAMemoryMapEntry_halfword 0x1
#define MeCCAMemoryMapEntry_window 0x2
#define MeCCAMemoryMapEntry_dest 0x4
#define MeCCAMemoryMapEntry_start 0x8
#define MeCCAMemoryMapEntry_end 0xc
#define MeCCAOutputSlots_slot_count 0x2
#define MeCCAOutputSlots_samples_per_slot 0x4
#define MeCCAOutputSlots_word_8 0x8
#define MeCCAOutputSlots_ready 0xa
#define MeCCAOutputSlots_samples 0xc
#define MeCCAPlayerState_loaded 0x0
#define MeCCAPlayerState_stopped 0x1
#define MeCCAPlayerState_started 0x3
#define MeCCAPlayerState_track_loader 0x4
#define MeCCAState_video_present 0x0
#define MeCCAState_audio_present 0x1
#define MeCCAState_kind2_present 0x2
#define MeCCAState_kind3_present 0x3
#define MeCCAState_video_ended 0x4
#define MeCCAState_audio_ended 0x5
#define MeCCAState_decoder_slot 0x10
#define MeCCAState_av_sync 0x1c
#define MeCCAState_played_out_callback 0x1b0
#define MeCCAState_played_out_callback_argument 0x1b4
#define MeCCAState_end_callback 0x1b8
#define MeCCAState_end_callback_argument 0x1bc
#define MeCCAState_end_result 0x1c0
#define MediaArtworkAlbumSource_slots 0x0
#define MediaArtworkAlbumSource_slot_bytes 0xc
#define MediaArtworkAlbumSource_bytes 0x30
#define MediaArtworkProvider_lock 0x18
#define MediaArtworkProvider_state 0x20
#define MediaArtworkProvider_windows 0x24
#define MediaArtworkProvider_showcase_blocks 0x84
#define MediaArtworkProvider_showcases 0x88
#define MediaArtworkProvider_current_loaded 0xe8
#define MediaArtworkProvider_sessions_created 0xe9
#define MediaArtworkProvider_sessions_started 0xea
#define MediaArtworkProvider_advance_armed 0xeb
#define MediaArtworkProvider_current_slot 0xec
#define MediaArtworkProvider_albums_total 0xf0
#define MediaArtworkProvider_album_source 0xf4
#define MediaArtworkProvider_cover 0xf8
#define MediaArtworkProvider_page_timer 0x1c0
#define MediaArtworkProvider_pending 0x1c4
#define MediaArtworkShowcase_session 0x0
#define MediaArtworkShowcase_albums 0x4
#define MediaArtworkShowcase_block_budget 0x10
#define MediaArtworkShowcase_name 0x14
#define MediaArtworkShowcase_bytes 0x18
#define MediaArtworkShowcaseWindow_size 0x0
#define MediaArtworkShowcaseWindow_count 0x4
#define MediaArtworkShowcaseWindow_start 0x8
#define MediaArtworkShowcaseWindow_end 0xc
#define MediaArtworkShowcaseWindow_current 0x10
#define MediaArtworkShowcaseWindow_hidden 0x14
#define MediaBrowser_preferences 0xf00
#define MediaBrowser_list_receiver 0xf04
#define MediaBrowser_on_the_go 0xf40
#define MediaBrowser_voice_memos 0xf50
#define MediaBrowser_game_audio_files 0xf5c
#define MediaBrowser_library 0xf64
#define MediaBrowser_library_count 0xf68
#define MediaBrowser_genius_mixes 0xf74
#define MediaBrowser_genius_mix_count 0xf78
#define MediaBrowser_library_charset 0xfa0
#define MediaBrowser_audiobooks 0xf58
#define MediaBrowser_filtered_playlists 0xf6c
#define MediaBrowser_filtered_playlist_count 0xf70
#define MediaBrowser_podcast_group_filter 0x82c
#define MediaBrowser_itunes_u_group_filter 0xa2c
#define MediaBrowser_series_name_filter 0xc2c
#define MediaBrowser_season_filter 0xe2c
#define MediaBrowser_podcast_rows 0xebc
#define MediaBrowser_podcast_rows_end 0xec0
#define MediaBrowser_podcast_rows_capacity 0xec4
#define MediaBrowser_itunes_u_rows 0xec8
#define MediaBrowser_itunes_u_rows_end 0xecc
#define MediaBrowser_itunes_u_rows_capacity 0xed0
#define MediaBrowser_series_rows 0xed4
#define MediaBrowser_series_rows_end 0xed8
#define MediaBrowser_series_rows_capacity 0xedc
#define MediaBrowser_season_rows 0xee0
#define MediaBrowser_season_rows_end 0xee4
#define MediaBrowser_season_rows_capacity 0xee8
#define MediaBrowser_podcasts_active 0xf4c
#define MediaBrowser_itunes_u_active 0xf4d
#define MediaBrowser_track_data 0xf60
#define MediaBrowser_photo_databases 0xf7c
#define MediaBrowser_selected_albums 0xf8c
#define MediaBrowser_artwork_database 0xf9c
#define MediaBrowser_artists 0xe64
#define MediaBrowser_artists_end 0xe68
#define MediaBrowser_artists_capacity 0xe6c
#define MediaBrowser_albums 0xeb0
#define MediaBrowser_albums_end 0xeb4
#define MediaBrowser_albums_capacity 0xeb8
#define MediaBrowser_artist_tokens 0xe4c
#define MediaBrowser_artist_jump 0xe50
#define MediaBrowser_artist_count 0xe54
#define MediaBrowser_album_tokens 0xe7c
#define MediaBrowser_album_jump 0xe80
#define MediaBrowser_album_count 0xe88
#define MediaBrowser_genre_rows 0xe58
#define MediaBrowser_genre_tokens 0xe40
#define MediaBrowser_genre_jump 0xe44
#define MediaBrowser_genre_count 0xe48
#define MediaBrowser_composer_tokens 0xe70
#define MediaBrowser_composer_jump 0xe74
#define MediaBrowser_composer_count 0xe78
#define MediaBrowser_compilation_albums 0xef9
#define MediaBrowser_exclude_compilations 0xefa
#define MediaBrowser_registry_slot 0x1
#define MediaBrowser_list 0x4
#define MediaBrowser_list_index 0x8
#define MediaBrowser_selected_album 0x18
#define MediaBrowser_selected_artist 0x10
#define MediaBrowser_selected_genre 0xc
#define MediaBrowser_selected_composer 0x14
#define MediaBrowser_selected_podcast 0x1c
#define MediaBrowser_selected_itunes_u 0x20
#define MediaBrowser_selected_series 0x24
#define MediaBrowser_selected_season 0x28
#define MediaBrowser_genre_filter 0x2c
#define MediaBrowser_artist_filter 0x22c
#define MediaBrowser_composer_filter 0x42c
#define MediaBrowser_album_filter 0x62c
#define MediaBrowser_order_flag 0xe3c
#define MediaBrowser_order_selector 0xe38
#define MediaBrowser_include_kinds 0xe30
#define MediaBrowser_exclude_kinds 0xe34
#define MediaBrowser_songs 0xeec
#define MediaBrowser_song_jump 0xef0
#define MediaBrowser_song_count 0xef4
#define MediaChunkDescriptor_data 0x0
#define MediaChunkDescriptor_data_bytes 0x4
#define MediaChunkDescriptor_start_ms 0x8
#define MediaChunkDescriptor_bytes 0xc
#define MediaEngineRegisters_channel4 0x100
#define MediaEngineRegisters_channel_command 0x10
#define MediaEngineRegisters_channel_state 0x14
#define MediaEngineRegisters_fifo 0x15c
#define MediaEngineRegisters_fifo_count 0x160
#define MediaEngineRegisters_hold 0x400
#define MediaEngineRegisters_register_file 0x420
#define MediaEngineRegisters_memory_map 0x938
#define MediaEngineRegisters_interrupt_enable 0xa8c
#define MediaEngineRegisters_status 0xa98
#define MediaEngineRegisters_status_clear 0xc48
#define MediaEngineRegisters_id 0xc80
#define MediaEngineRegisters_power_control 0x1004
#define MediaEngineRegisters_owner 0x100c
#define MediaEntry_group_id 0x14
#define MediaEntry_source_id 0x18
#define MediaEntry_list 0x0
#define MediaEntry_parent 0x4
#define MediaEntry_next 0x8
#define MediaEntry_previous 0xc
#define MediaEntry_id 0x10
#define MediaEntry_flags 0x1c
#define MediaEntry_song_record 0x20
#define MediaEntry_song_shuffle_rank 0x24
#define MediaEntry_song_next_record_entry 0x28
#define MediaEntry_group_first 0x20
#define MediaEntry_group_last 0x24
#define MediaEntry_groups 0x2c
#define MediaEntry_tracks 0x2e
#define MediaEntry_size 0x30
#define MediaFile_destroy_method 0x0
#define MediaFile_delete_method 0x4
#define MediaFile_open_method 0x8
#define MediaFile_close_method 0xc
#define MediaFile_read_method 0x10
#define MediaFile_seek_method 0x14
#define MediaFile_size_method 0x18
#define MediaFile_position_method 0x1c
#define MediaFile_flush_method 0x20
#define MediaFile_handle 0x8
#define MediaFile_path 0xc
#define MediaFile_buffer_bytes 0x10c
#define MediaFile_flag 0x110
#define MediaFile_bytes 0x114
#define MediaGroupAccumulator_compilation 0x0
#define MediaGroupAccumulator_various_artists 0xc
#define MediaGroupAccumulator_row 0x14
#define MediaGroupAccumulator_album 0x18
#define MediaGroupAccumulator_artist 0x1c
#define MediaItem_dbid_method 0xc
#define MediaItem_set_bookmark_method 0x19c
#define MediaItem_set_rating_method 0x1a0
#define MediaItem_record_play_method 0x1a4
#define MediaItem_record_skip_method 0x1a8
#define MediaItem_record_play_if_near_end_method 0x1ac
#define MediaItem_record_skip_if_early_method 0x1b0
#define MediaItem_path_method 0x10
#define MediaItem_bookmark_method 0x90
#define MediaItem_start_time_method 0x94
#define MediaItem_stop_time_method 0x98
#define MediaItem_remembers_position_method 0xe8
#define MediaItem_entry 0x4
#define MediaItem_record 0x8
#define MediaItem_browser 0xc
#define MediaItem_generation 0x10
#define MediaItem_flags 0x14
#define MediaItem_bytes 0x18
#define MediaItem_title_method 0x50
#define MediaItem_album_method 0x54
#define MediaItem_artist_method 0x58
#define MediaItem_display_artist_method 0x5c
#define MediaItem_genre_method 0x60
#define MediaItem_composer_method 0x64
#define MediaItem_grouping_method 0x68
#define MediaItem_duration_method 0xa0
#define MediaItem_file_size_method 0xac
#define MediaItem_bitrate_method 0xb0
#define MediaItem_year_method 0xb4
#define MediaItem_rating_method 0xb8
#define MediaItem_track_number_method 0xbc
#define MediaItem_disc_number_method 0xc0
#define MediaItem_play_count_method 0xc4
#define MediaItem_skip_count_method 0xcc
#define MediaItem_chapter_count_method 0x138
#define MediaItem_chapter_start_method 0x13c
#define MediaItem_chapter_title_method 0x140
#define MediaItem_chapter_index_method 0x144
#define MediaItem_has_chapter_artwork_method 0xe4
#define MediaItem_is_video_method 0x118
#define MediaItem_eq_settings_id_method 0xd4
#define MediaItem_file_type_method 0x6c
#define MediaItem_comment_method 0x74
#define MediaItem_category_method 0x78
#define MediaItem_description_method 0x7c
#define MediaItem_show_name_method 0x80
#define MediaItem_date_added_method 0xa4
#define MediaItem_date_modified_method 0xa8
#define MediaItem_last_played_method 0xc8
#define MediaItem_last_skipped_method 0xd0
#define MediaItem_release_date_method 0xdc
#define MediaJumpEntry_label 0x0
#define MediaJumpEntry_first_index 0x4
#define MediaJumpEntry_bytes 0x8
#define MediaJumpIndex_count 0x0
#define MediaJumpIndex_entries 0x4
#define MediaList_track_data 0xc
#define MediaList_parent 0x10
#define MediaList_next 0x14
#define MediaList_child_count 0x20
#define MediaList_first_child 0x24
#define MediaList_persistent_id 0x30
#define MediaList_entry_pool 0x3c
#define MediaList_root 0x40
#define MediaList_genius_seed 0x218
#define MediaList_entry_order_index 0x224
#define MediaList_order_mode 0xc8
#define MediaList_repeat_mode 0x184
#define MediaList_shuffle_generation 0x188
#define MediaList_flags 0x18c
#define MediaList_order_flags 0x18d
#define MediaList_shuffle_index 0x3b4
#define MediaList_order_index 0x3ac
#define MediaList_jump_index 0x544
#define MediaList_kind_flags 0x1ac
#define MediaList_media_kinds 0x1a8
#define MediaList_match_cache_slots 0x1ad
#define MediaList_order_position_map 0x470
#define MediaList_kind_counts_dirty 0x618
#define MediaList_video_track_count 0x61c
#define MediaList_music_track_count 0x620
#define MediaList_notifier 0x48
#define MediaList_receiver 0x7c
#define MediaList_kind 0x198
#define MediaListController_created_model 0xb2
#define MediaListController_show_artwork 0xb0
#define MediaListController_in_videos 0xb1
#define MediaListController_show_context_menu_method 0x148
#define MediaListController_map_visible_row_method 0x130
#define MediaListController_row_flashed_method 0x124
#define MediaListController_model 0xb4
#define MediaListController_category 0xc7
#define MediaListController_list_option 0xc8
#define MediaListController_genius_row 0xc4
#define MediaListController_order_flag 0xc5
#define MediaListController_title 0xbc
#define MediaListController_layout_shown_method 0x104
#define MediaListController_visible_row_method 0x12c
#define MediaListController_reset_selection 0xc9
#define MediaListController_select_row_method 0x134
#define MediaListController_hilite_row_method 0x138
#define MediaListController_add_to_on_the_go_method 0x13c
#define MediaListController_play_row_method 0x140
#define MediaListNavigatorKeys_library_to_use 0x4
#define MediaListNavigatorKeys_reset_selection 0x8
#define MediaListNavigatorKeys_show_track_artwork 0xc
#define MediaListNavigatorKeys_in_video_hierarchy 0x10
#define MediaListSelection_model 0x18
#define MediaListSelection_all_row 0x25
#define MediaListSelection_category 0x24
#define MediaListSelection_current_row 0x2c
#define MediaListSelection_extra 0x26
#define MediaListSelection_row_artwork_enabled 0x28
#define MediaListSelection_status_icon 0x258
#define MediaListSelection_title 0x1c
#define MediaListSelection_playlist_order 0x840
#define MediaListSelection_playlist_order_built 0x84c
#define MediaListSelection_selected_status_icon 0x310
#define MediaListSelection_artwork_active 0x83c
#define MediaListSelection_artwork_category 0x83f
#define MediaListView_list 0x4
#define MediaListView_browser 0x8
#define MediaListView_generation 0xc
#define MediaListView_flags 0x10
#define MediaListView_bytes 0x14
#define MediaOrder_capacity 0x4
#define MediaOrder_bytes 0x8
#define MediaOrder_count 0xc
#define MediaOrder_entries 0x10
#define MediaParser_destroy_method 0x0
#define MediaParser_delete_method 0x4
#define MediaParser_open_method 0x8
#define MediaParser_seek_to_time_method 0x10
#define MediaParser_read_samples_method 0x14
#define MediaParser_get_info_method 0x18
#define MediaParser_set_options_method 0x1c
#define MediaParser_query_method 0x20
#define MediaParser_close_method 0x24
#define MediaParser_seek_index_method 0x38
#define MediaParser_read_mode_block_method 0x28
#define MediaParser_find_index_method 0x2c
#define MediaParser_mode_position_method 0x30
#define MediaParser_set_mode_method 0x34
#define MediaParser_get_value_method 0x3c
#define MediaParser_index_value_method 0x40
#define MediaParser_vtable_bytes 0x44
#define MediaPlaybackSource_player 0x4
#define MediaPlaybackSource_item 0x8
#define MediaPlaybackSource_path 0x20
#define MediaPlaybackSource_pending_start_id 0x28
#define MediaPlaybackSource_pending_start_ms 0x2c
#define MediaPlaybackSource_pending_stop_id 0x30
#define MediaPlaybackSource_pending_stop_ms 0x34
#define MediaPlayer_listeners 0x14
#define MediaPlayer_finish_flags 0x93c
#define MediaPlayer_play_state 0x93d
#define MediaPlayer_scan_direction 0x93e
#define MediaPlayer_plays_on_the_go 0x93f
#define MediaPlayer_repeat_locked 0x940
#define MediaPlayer_shuffle_locked 0x941
#define MediaPlayer_ignore_next_skip 0x942
#define MediaPlayer_event_recipient 0x9ac
#define MediaPlayer_last_position 0x990
#define MediaPlayer_next_chapter_start 0x994
#define MediaPlayer_chapter_start 0x998
#define MediaPlayer_position_timer 0x9b0
#define MediaPlayer_scan_forward_method 0xf4
#define MediaPlayer_scan_backward_method 0xf8
#define MediaPlayer_end_scan_method 0xfc
#define MediaPlayer_append_item_method 0x120
#define MediaPlayer_append_selection_method 0x128
#define MediaPlayer_current_track 0x54
#define MediaPlayer_prepared_track 0x58
#define MediaPlayer_browser 0x9a8
#define MediaPlayer_playback_view 0x60
#define MediaPlayer_source_view 0x74
#define MediaPlayer_artwork_session 0x88
#define MediaPlayer_playback_source 0x948
#define MediaPlayer_play_index_method 0xe0
#define MediaPlayer_remove_entry_method 0x130
#define MediaPlayer_rebuild_from_browser_method 0x134
#define MediaPlayer_current_index_method 0x158
#define MediaPlayer_current_item_method 0x15c
#define MediaPlayer_current_artwork_method 0x148
#define MediaPlayer_set_artwork_formats_method 0x144
#define MediaPlayer_item_at_index_method 0x170
#define MediaPlayer_stop_method 0xec
#define MediaPlayer_apply_eq_settings_id_method 0xa0
#define MediaPlayer_apply_audiobook_speed_method 0x90
#define MediaPlayer_set_audiobook_speed_preference_method 0x98
#define MediaPlayer_audiobook_speed_preference_method 0x9c
#define MediaPlayer_audiobook_speed 0x94c
#define MediaPlayer_eq_settings_id_method 0xa4
#define MediaPlayer_eq_menu_index_method 0xb4
#define MediaPlayer_eq_settings_id 0x94d
#define MediaPlayer_seek_method 0x100
#define MediaPlayer_current_index 0x5c
#define MediaPlayer_speed 0x950
#define MediaPlayer_mutex 0xa4c
#define MediaPlayerItemInterface_stop_method 0xa8
#define MediaPlayerItemInterface_copy_current_item_method 0xe8
#define MediaPlayerItemInterface_is_paused_method 0x110
#define MediaPlayerItemInterface_is_playing_method 0x10c
#define MediaPlayerItemInterface_is_stopped_method 0x120
#define MediaRecord_flags_14 0x14
#define MediaRecord_flags_15 0x15
#define MediaRecord_id 0x18
#define MediaRecord_entries 0x24
#define MediaRecord_track_data 0x0
#define MediaRecord_flags_1c 0x1c
#define MediaRecord_next 0x4
#define MediaRecord_previous 0x8
#define MediaRecord_extension 0x10
#define MediaRecord_track_id 0x20
#define MediaRecord_title 0x28
#define MediaRecord_artist 0x2c
#define MediaRecord_display_artist 0x30
#define MediaRecord_album 0x34
#define MediaRecord_grouping 0x38
#define MediaRecord_composer 0x3c
#define MediaRecord_genre 0x40
#define MediaRecord_kind 0x44
#define MediaRecord_eq 0x48
#define MediaRecord_comment 0x4c
#define MediaRecord_category 0x50
#define MediaRecord_eq_settings_id 0x54
#define MediaRecord_date_added 0x58
#define MediaRecord_length_ms 0x5c
#define MediaRecord_start_ms 0x60
#define MediaRecord_stop_ms 0x64
#define MediaRecord_bookmark_ms 0x68
#define MediaRecord_date_modified 0x6c
#define MediaRecord_file_size 0x70
#define MediaRecord_sample_rate 0x74
#define MediaRecord_year 0x7a
#define MediaRecord_bitrate 0x78
#define MediaRecord_volume 0x7c
#define MediaRecord_rating 0x7e
#define MediaRecord_sound_check 0x82
#define MediaRecord_track_number 0x84
#define MediaRecord_track_total 0x86
#define MediaRecord_disc_number 0x88
#define MediaRecord_disc_total 0x8a
#define MediaRecord_flags_8f 0x8f
#define MediaRecord_last_played 0x98
#define MediaRecord_last_skipped 0xa8
#define MediaRecord_play_count 0x90
#define MediaRecord_play_count_2 0x94
#define MediaRecord_play_count_synced 0x9c
#define MediaRecord_skip_count_synced 0xac
#define MediaRecord_skip_count 0xa0
#define MediaRecord_skip_count_2 0xa4
#define MediaRecord_media_kind 0xbc
#define MediaRecord_artwork_id 0xf0
#define MediaRecord_path 0xc0
#define MediaRecord_path_in_music 0xe4
#define MediaRecord_pregap 0xf8
#define MediaRecord_postgap 0xfc
#define MediaRecord_sample_count 0x100
#define MediaRecord_gapless_data 0x108
#define MediaRecord_dbid 0x110
#define MediaRecord_genius_id 0x118
#define MediaStream_tracks 0x1240
#define MediaStream_first_block 0x1064
#define MediaStream_last_block 0x1068
#define MediaStream_reserve_result 0x106c
#define MediaStream_lock 0x13a8
#define MediaStream_current_track 0x1078
#define MediaStream_track_count 0x1080
#define MediaStream_fill_state 0x1384
#define MediaStream_closed 0x123d
#define MediaStream_close_method 0x38
#define MediaStream_destroy_method 0x0
#define MediaStream_delete_method 0x4
#define MediaStream_open_method 0xc
#define MediaStream_get_path_method 0x10
#define MediaStream_fill_method 0x14
#define MediaStream_get_info_method 0x18
#define MediaStream_fetch_chunk_method 0x1c
#define MediaStream_seek_method 0x24
#define MediaStream_query_parser_method 0x30
#define MediaStream_is_opened_method 0x34
#define MediaStream_set_id_method 0x48
#define MediaStream_path 0x58
#define MediaStream_start_ms 0x1058
#define MediaStream_block_pool 0x1060
#define MediaStream_reserved_blocks 0x1074
#define MediaStream_parser 0x107c
#define MediaStream_info 0x1088
#define MediaStream_duration_ms 0x108c
#define MediaStream_opened 0x1385
#define MediaStream_fill_result 0x1390
#define MediaStream_stop_request 0x1391
#define MediaStream_id 0x1394
#define MediaStream_parser_factory 0x13c6
#define MediaStream_bytes 0x13c8
#define MediaStreamInfo_track_count 0x0
#define MediaStreamInfo_duration_ms 0x4
#define MediaStreamInfo_tracks 0x8
#define MediaStreamInfo_track_configs 0x188
#define MediaStreamInfo_alac_config 0x1ac
#define MediaStreamInfo_aac_ext_object_type 0x1b0
#define MediaStreamInfo_aac_sbr_present 0x1b1
#define MediaStreamInfo_aac_ps_present 0x1b2
#define MediaStreamInfo_he_aac 0x1b3
#define MediaStreamInfo_bytes 0x1b4
#define MediaStreamOpenParams_start_ms 0x0
#define MediaStreamOpenParams_parser_options 0x18
#define MediaStreamOpenParams_sample_count_nonzero 0x18
#define MediaStreamOpenParams_gapless_data 0x20
#define MediaStreamSlot_stream 0x0
#define MediaStreamSlot_state 0x4
#define MediaStreamSlot_lock 0x8
#define MediaStreamSlot_references 0x10
#define MediaStreamSlot_bytes 0x14
#define MediaStreamTable_slots 0x4
#define MediaStreamTable_block_pool 0x284
#define MediaStreamTable_close_callback 0x294
#define MediaStreamTable_close_callback_argument 0x298
#define MediaStreamTrack_first_block 0x0
#define MediaStreamTrack_after_block 0x4
#define MediaStreamTrack_last_block 0x8
#define MediaStreamTrack_read_block 0xc
#define MediaStreamTrack_chunk_index 0x10
#define MediaStreamTrack_unfilled_block 0x1c
#define MediaStreamTrack_last_filled_block 0x24
#define MediaStreamTrack_start_ms 0x28
#define MediaStreamTrack_end_ms 0x2c
#define MediaStreamTrack_more_data 0x38
#define MediaStreamTrack_kind 0x4e
#define MediaStreamTrack_bytes 0x50
#define MediaTrack_state 0x0
#define MediaTrack_item 0x4
#define MediaTrack_record 0xc
#define MediaTrack_list_index 0x1c
#define MediaTrack_playback_settings 0x20
#define MediaTrackInfo_kind 0x0
#define MediaTrackInfo_codec 0x1
#define MediaTrackInfo_bitrate 0x4
#define MediaTrackInfo_bits 0x8
#define MediaTrackInfo_signed_8bit 0xc
#define MediaTrackInfo_swap_16bit 0xd
#define MediaTrackInfo_channels 0x24
#define MediaTrackInfo_sample_rate 0x28
#define MediaTrackInfo_frames_per_read 0x2c
#define MediaTrackInfo_crypto_slot 0x30
#define MediaTrackInfo_bytes 0x60
#define MemoryStream_data 0xc
#define MemoryStream_size 0x10
#define MemoryStream_position 0x18
#define MemoryStream_owns_data 0x23
#define MemoryStream_bytes 0x24
#define MemoryWindow_enabled 0x0
#define MemoryWindow_virtual_base 0x4
#define MemoryWindow_physical_base 0x8
#define MemoryWindow_bytes 0xc
#define MemoryWindowOwner_token 0x8
#define MemoryWindowOwner_taken 0xc
#define MenuCellDescriptor_view_id 0x8
#define MenuCellDescriptor_top_reference 0x1c
#define MenuCellDescriptor_top_mode 0x20
#define MenuCellDescriptor_top_offset 0x24
#define MenuCellDescriptor_left_reference 0x28
#define MenuCellDescriptor_left_mode 0x2c
#define MenuCellDescriptor_left_offset 0x30
#define MenuCellDescriptor_bottom_reference 0x34
#define MenuCellDescriptor_bottom_mode 0x38
#define MenuCellDescriptor_bottom_offset 0x3c
#define MenuCellDescriptor_right_reference 0x40
#define MenuCellDescriptor_right_mode 0x44
#define MenuCellDescriptor_right_offset 0x48
#define MenuList_item_blocks 0x18
#define MenuRow_id 0x30
#define MenuRow_style 0x60
#define MenuRow_visible 0x64
#define MenuRow_title 0x68
#define MenuRow_title_from_model 0x94
#define MenuRow_bytes 0x98
#define MenuRowModel_flags 0x4
#define MenuRowModel_height 0x8
#define MenuRowModel_style 0xb4
#define MenuRowModel_create_row_view_method 0x0
#define MenuRowModel_get_property_method 0x4
#define MenuRowModel_create_cells_method 0xc
#define MenuSettingsRow_item 0x0
#define MenuSettingsRow_title 0x4
#define MenuSettingsRow_layout_kind 0x8
#define MenuSettingsRow_preference 0xc
#define MenuSettingsRow_visible 0x10
#define MenuSettingsRow_bytes 0x14
#define MessageNode_next 0x0
#define MessageNode_queue 0x4
#define MessageNode_time_us 0x8
#define MessageNode_message 0xc
#define MessageNode_used 0x10
#define MessageNode_synchronous 0x11
#define MessageNode_bytes 0x14
#define MessageQueue_lock 0x0
#define MessageQueue_free_nodes 0x14
#define MessageQueue_nodes 0x1c
#define MessageQueue_receive_lock 0x2c
#define MessageQueue_arrival 0x34
#define MessageQueue_messages 0x40
#define MessageQueue_bytes 0x48
#define MicrophoneManager_active_input 0x44
#define MicrophoneManager_microphones 0x48
#define MicrophoneManager_state 0x9c
#define MicrophoneManager_has_microphone 0x9e
#define MockupMode_enabled 0x5a
#define MockupMode_width 0x70
#define MockupMode_height 0x74
#define MockupMode_rotate 0x78
#define Model_notify_method 0x58
#define MoviesScreenController_screen_definition 0xd4
#define MoviesScreenController_layout 0x104
#define MusicNowPlayingScreenController_control_timer 0xb8
#define MusicNowPlayingScreenController_rating_changed 0xbc
#define MusicNowPlayingScreenController_screen_definition 0xec
#define MusicNowPlayingScreenController_video_on_lcd 0xe4
#define MusicNowPlayingScreenController_item_is_video 0xe5
#define MusicNowPlayingScreenController_layout 0x11c
#define MusicNowPlayingScreenController_control_timeout_method 0x134
#define MusicNowPlayingScreenController_show_default_layout_method 0x138
#define NativePath_bytes 0x8
#define NativeString_data 0x4
#define NativeString_bytes 0x8
#define Navigator_top_controller 0x4
#define Navigator_count_stop 0x8
#define Navigator_popping 0xc
#define Navigator_deferred_controller 0x20
#define Navigator_deferred_flags 0x24
#define Navigator_changed_callback 0x28
#define Navigator_changed_argument 0x2c
#define Navigator_has_screen_method 0x4c
#define NavigatorProperties_sets 0x0
#define NavigatorProperties_set_bytes 0x1c
#define NavigatorProperties_lasting_set 0x38
#define NavigatorProperties_current_set 0x54
#define NavigatorProperties_bytes 0x58
#define NestedPlaylistsController_list_view 0xd4
#define NestedPlaylistsController_context_row 0xe8
#define NestedPlaylistsScreenController_screen_definition 0xf0
#define NestedPlaylistsScreenController_layout 0x120
#define NestedVideoPlaylistsController_context_row 0xe8
#define NestedVideoPlaylistsScreenController_screen_definition 0xf4
#define NestedVideoPlaylistsScreenController_layout 0x124
#define Note_anchor_character 0x18
#define Note_links 0x3c
#define Note_is_link 0x40
#define Note_encoding 0x59
#define Note_reload 0x5a
#define Note_file_bytes 0x6c
#define NoteLink_first_character 0x0
#define NoteLink_last_character 0x4
#define NoteLink_target 0x8
#define NoteLink_text 0x10
#define NoteLink_flags 0x18
#define NoteLink_start_time 0x1c
#define NoteLink_end_time 0x20
#define NotesService_current 0xdc
#define NotesService_history_count 0xe0
#define NotesService_history 0xe4
#define NotesService_contents_alternate 0x4e8
#define NotesService_anchor_timer 0x548
#define NotesService_focus_timer 0x574
#define Notification_code 0x4
#define Notification_data 0xc
#define NotificationObserver_accessory_method 0x0
#define NotificationObserver_notify_method 0x4
#define NowPlayingModel_idle_timer 0xc0
#define NowPlayingModel_screen_opening 0xbc
#define NowPlayingModel_screen_open 0xbd
#define NowPlayingModel_lyrics 0xac
#define NowPlayingModel_lyrics_loaded 0xc5
#define NowPlayingModel_cover_image 0xcc
#define NowPlayingModel_cover_bitmap 0x18c
#define NowPlayingModel_cover_artwork_id 0x3b4
#define NowPlayingModel_current_item 0x1c
#define Object_interface_method 0x14
#define OptionBarSegment_model 0x0
#define OptionBarSegment_string 0x4
#define OptionBarSegment_width 0x8
#define OptionBarSegment_bytes 0xc
#define OptionBarView_segment_count 0xa8
#define OptionBarView_segments 0xac
#define OptionBarView_selection_dirty 0x120
#define OptionBarView_width_total 0xd0
#define OptionBarView_style 0x121
#define OptionBarView_selected 0x124
#define OptionBarView_label_color 0x1cc
#define OptionBarView_selected_label_color 0x1d0
#define OptionBarView_context 0xd8
#define OptionBarView_remove_tick_client 0x1ac
#define OptionBarViewDescriptor_source 0x5c
#define PhotoAlbum_next 0x0
#define PhotoAlbum_database 0x4
#define PhotoAlbum_id 0xc
#define PhotoAlbum_photo_count 0x18
#define PhotoAlbum_photos 0x1c
#define PhotoAlbum_name 0x20
#define PhotoAlbum_play_music 0x27
#define PhotoAlbum_playlist_id 0x38
#define PhotoAlbum_track_id 0x40
#define PhotoAlbum_bytes 0x48
#define PhotoBrowseService_mode 0x18
#define PhotoBrowseService_session 0x1c
#define PhotoBrowseService_photo 0x8b8
#define PhotoBrowseService_first_photo 0x8bc
#define PhotoBrowseService_last_photo 0x8c0
#define PhotoBrowseService_album 0x8c4
#define PhotoBrowseService_slide_period 0x8cc
#define PhotoBrowseService_slide_timer 0x8dc
#define PhotoBrowseService_bytes 0x8fc
#define PhotosMenuScreenController_screen_definition 0xb0
#define PhotosMenuScreenController_bytes 0xec
#define PictureTransition_old_surface 0x10
#define PictureTransition_new_surface 0x14
#define PictureTransition_overlay_surface 0x18
#define PictureTransition_base_surface 0x1c
#define PictureTransition_width 0x28
#define PictureTransition_height 0x2c
#define PictureTransition_end_function 0x40
#define PictureTransition_overlay_is_old 0x48
#define PictureTransition_uses_memory_window 0x49
#define PictureTransition_memory_window_token 0x4c
#define PictureTransition_nodes 0x50
#define PixelBuffer_pixels 0x0
#define PixelBuffer_width 0x4
#define PixelBuffer_height 0x6
#define PixelBuffer_bytes 0x8
#define PlaylistsScreenController_screen_definition 0xd4
#define PlaylistsScreenController_layout 0x104
#define PlistCursor_node 0x0
#define PlistCursor_kind 0x4
#define PlistDocument_root 0x0
#define PlistDocument_cursor 0x28
#define PlistDocument_status 0x30
#define PlistWriter_buffer 0x4
#define PlistWriter_capacity 0x8
#define PlistWriter_used 0xc
#define PlistWriter_missing 0x10
#define PlistWriter_indent_kind 0x14
#define PlistWriter_line 0x15
#define PlistWriter_indent_text 0x215
#define PodcastEpisodesScreenController_screen_definition 0xd0
#define PodcastEpisodesScreenController_layout 0x100
#define PodcastRow_name 0x0
#define PodcastRow_episode_count 0x4
#define PodcastRow_artwork_id 0x8
#define PodcastRow_new_episodes 0xc
#define PodcastRow_video 0xd
#define PodcastRow_bytes 0x10
#define PodcastsScreenController_screen_definition 0xd8
#define PodcastsScreenController_layout 0x108
#define PowerController_state 0x4
#define PowerController_events 0x8
#define PowerController_event_count 0x28
#define PowerController_events_lock 0x34
#define PowerController_last_event 0x3c
#define PowerController_transitions 0x40
#define PowerController_handlers 0x44
#define PowerController_model 0x48
#define PowerController_showcase_enabled 0x68
#define PowerController_clicks_enabled 0x69
#define PowerController_awake 0x6a
#define PowerController_backlight_timer 0x6c
#define PowerController_idle_timer 0x98
#define PowerController_game_running 0xd7
#define PowerController_claims_wheel_events 0xcc
#define PowerController_skips_wheel_decode 0xcd
#define PowerController_blocks_alarms 0xd4
#define PowerController_screen 0xc8
#define PowerController_sleep_after_wake 0xc4
#define Preferences_object 0x378
#define Preferences_get_method 0xdc
#define Preferences_set_method 0xd4
#define Preferences_get_typed_method 0xe0
#define Preferences_set_typed_method 0xd8
#define PreferencesFile_data 0x4
#define PreferencesFile_version 0x4
#define PreferencesFile_repeat 0x18
#define PreferencesFile_shuffle 0x1c
#define PreferencesFile_shuffle_albums 0x8e
#define PreferencesFile_backlight_timer 0xaf4
#define PreferencesFile_language_index 0xafc
#define PreferencesFile_clicker_route 0xb00
#define PreferencesFile_sort_by 0xb10
#define PreferencesFile_sound_check 0xb1a
#define PreferencesFile_time_flags 0xb20
#define PreferencesFile_main_menu_items 0xb30
#define PreferencesFile_audiobook_speed 0xb3c
#define PreferencesFile_radio_region 0xb52
#define PreferencesFile_preference_60bc 0xb4c
#define PreferencesFile_volume_limit 0xb54
#define PreferencesFile_brightness 0xb58
#define PreferencesFile_eq_settings_id 0xb64
#define PreferencesFile_time_zone_id 0xb74
#define PreferencesFile_daylight_saving 0xb70
#define PreferencesFile_clock_offset 0xb7c
#define PreferencesFile_music_menu_items 0xb84
#define PreferencesFile_main_menu_items_group1 0xb8c
#define PreferencesFile_eu_volume_limit 0xb90
#define PreferencesFile_dirty 0xb94
#define PreferencesFile_library_loaded 0x3
#define PreferencesFile_on_the_go_dirty 0xb96
#define PreferencesFile_play_counts_dirty 0xb95
#define PreferencesFile_slideshow_transition_mode 0xb3f
#define PreferencesFile_slideshow_shuffle 0xb40
#define PreferencesFile_slideshow_repeat 0xb41
#define PreferencesFile_slideshow_seconds 0xb42
#define PreferencesFile_slideshow_transition 0xb4d
#define PreferencesService_shuffle 0x2c
#define PreferencesService_repeat 0x2d
#define PreferencesService_sound_check 0x2e
#define PreferencesService_eq_menu_index 0x30
#define PreferencesService_backlight_timer 0x34
#define PreferencesService_brightness 0x38
#define PreferencesService_time_zone 0x5c
#define PreferencesService_radio_region 0x7c
#define PreferencesService_sort_by 0x4e
#define PreferencesService_language_index 0x40
#define PreferencesService_time_format_24 0x44
#define PreferencesService_time_in_title 0x45
#define PreferencesService_scratch 0x98
#define PreferencesService_browser 0xa8
#define PreferencesService_slideshow_shuffle 0x62
#define PreferencesService_slideshow_repeat 0x63
#define PreferencesService_slideshow_seconds 0x64
#define PreferencesService_slideshow_transition_mode 0x66
#define PreferencesService_slideshow_transition 0x70
#define ProcessHandle_name 0x0
#define ProcessHandle_main 0x4
#define ProcessHandle_priority 0x8
#define ProcessHandle_record 0xc
#define ProcessHandle_thread 0x10
#define ProcessHandle_start 0x14
#define ProcessHandle_bytes 0x18
#define ProcessRecord_argc 0xc
#define ProcessRecord_argv 0x10
#define ProcessRecord_queue 0x1c
#define ProcessRecord_message_handlers 0x20
#define ProcessRecord_bytes 0x54
#define ProgressBar_value_method 0x114
#define ProgressBar_set_value_method 0x118
#define ProgressBar_set_minimum_method 0x11c
#define ProgressBar_set_maximum_method 0x120
#define ProgressBar_load_bitmap_caches_method 0x134
#define ProgressBar_draw_markers_method 0x138
#define ProgressBar_value 0xa8
#define ProgressBar_minimum 0xac
#define ProgressBar_maximum 0xb0
#define ProgressBar_marker_count 0xb4
#define ProgressBar_marker_resource 0xb8
#define ProgressBar_marker_cache 0xbc
#define ProgressBar_thumb_resource 0xc0
#define ProgressBar_thumb_cache 0xc4
#define ProgressBar_empty_left_resource 0xc8
#define ProgressBar_empty_left_cache 0xcc
#define ProgressBar_empty_right_resource 0xd0
#define ProgressBar_empty_right_cache 0xd4
#define ProgressBar_empty_middle_resource 0xd8
#define ProgressBar_empty_middle_cache 0xdc
#define ProgressBar_fill_left_resource 0xe0
#define ProgressBar_fill_left_cache 0xe4
#define ProgressBar_fill_right_resource 0xe8
#define ProgressBar_fill_right_cache 0xec
#define ProgressBar_fill_middle_resource 0xf0
#define ProgressBar_fill_middle_cache 0xf4
#define ProgressBar_alternate_left_resource 0xf8
#define ProgressBar_alternate_left_cache 0xfc
#define ProgressBar_alternate_right_resource 0x100
#define ProgressBar_alternate_right_cache 0x104
#define ProgressBar_alternate_middle_resource 0x108
#define ProgressBar_alternate_middle_cache 0x10c
#define ProgressBar_style 0x110
#define ProgressBar_timer 0x114
#define ProgressBar_flags 0x140
#define ProgressBar_descriptor_byte 0x148
#define ProgressBar_bytes 0x14c
#define ProgressBar_vtable_bytes 0x13c
#define ProgressDescriptor_maximum 0x5c
#define ProgressDescriptor_minimum 0x60
#define ProgressDescriptor_source 0x64
#define ProgressDescriptor_style 0x6c
#define QuickScrollList_model 0xe8
#define QuickScrollList_state 0x198
#define QuickScrollList_wheel_reset 0x199
#define QuickScrollList_wheel_threshold 0x19c
#define QuickScrollList_label_id 0x1a0
#define QuickScrollModel_row 0x18
#define QuickScrollModel_source 0x1c
#define QuickScrollModel_visible 0x24
#define QuickScrollModel_text 0x28
#define QuickScrollModel_digits_image 0x30
#define RTXCbugState_no_paging 0x4
#define RTXCbugState_console 0x8
#define RTXCbugState_task 0xc
#define RTXCbugState_elapsed 0x10
#define RTXCbugState_leave 0x14
#define RadioBand_minimum 0x4
#define RadioBand_maximum 0x8
#define RadioBand_step 0xc
#define RadioBand_bytes 0x14
#define RadioModel_frequency 0x20
#define RadioModel_play_state 0x2c
#define RadioModel_region 0x2d
#define RadioModel_presets 0x30
#define RadioModel_band 0x74
#define RadioModel_tuner 0x88
#define RadioModel_radio_text 0x8c
#define RadioModel_presets_changed 0x9c
#define RadioModel_bytes 0xa0
#define RadioModel_select_region_method 0xac
#define RadioPreset_frequency 0x4
#define RadioPreset_name 0x8
#define RadioPreset_bytes 0x10
#define RadioRegion_name 0x0
#define RadioRegion_code 0x4
#define RadioRegion_bytes 0x8
#define RadioScreenController_scan 0xb4
#define RadioScreenController_model 0xbc
#define RadioStation_name 0x0
#define RadioStation_text 0x4
#define RadioStation_frequency 0x8
#define RadioStation_bytes 0xc
#define RadioStations_has_method 0x8
#define RadioStations_set_method 0xc
#define RadioStations_find_method 0x10
#define RadioStations_count_method 0x20
#define RadioStations_get_method 0x24
#define RadioTuner_lingo 0x44
#define RadioTuner_capabilities 0x48
#define RadioTuner_attached 0x4c
#define RadioTuner_powered 0x4e
#define RadioTuner_frequency 0x50
#define RadioTuner_region 0x54
#define RadioTuner_seeking 0x55
#define RadioTuner_rds_records 0x56
#define RadioTunerService_device 0x40
#define RadioTunerService_get_stations_method 0x64
#define RadioTunerService_get_region_stations_method 0x68
#define RadioTunerService_toggle_preset_method 0x6c
#define Recorder_recording 0x0
#define Recorder_paused 0x1
#define Recorder_file_open 0x2
#define Recorder_release_buffer 0x3
#define Recorder_lock 0x8
#define Recorder_writer 0x10
#define Recorder_channels 0x40
#define Recorder_rate 0x44
#define Recorder_bits 0x48
#define Recorder_status_callback 0x454
#define Recorder_status_context 0x458
#define Recorder_next_file_callback 0x45c
#define Recorder_next_file_context 0x460
#define RecordingBuffer_lock 0x14
#define RecordingBuffer_reserved 0x1d
#define RecordingBuffer_blocks 0x30
#define RecordingBuffer_write_index 0x330
#define RecordingBuffer_read_index 0x334
#define RecordingBuffer_last_index 0x338
#define RecordingBuffer_total_bytes 0x33c
#define Rect_top 0x0
#define Rect_left 0x4
#define Rect_bottom 0x8
#define Rect_right 0xc
#define Rect_bytes 0x10
#define RemoteUIService_active 0x30
#define RemoteUIService_image 0x34
#define RemoteUIService_has_image 0x39
#define RentalsScreenController_screen_definition 0xd4
#define RentalsScreenController_layout 0x104
#define ResistorAccessoryState_power_flag 0x0
#define ResistorAccessoryState_id 0x1
#define ResistorAccessoryState_last_read 0x2
#define ResistorAccessoryState_rearm_count 0x10
#define ResourceBank_kind 0x0
#define ResourceBank_rom_index 0x4
#define ResourceBank_overrides 0x18
#define ResourceBank_bytes 0x1c
#define ResourceBlock_length 0x0
#define ResourceBlock_kind 0x4
#define ResourceBlock_data 0x8
#define ResourceBlockList_type 0x8
#define ResourceBlockList_id 0xc
#define ResourceBlockListResource_count 0x0
#define ResourceBlockListResource_first_block 0x4
#define ResourceOverride_length 0x0
#define ResourceOverride_data 0x4
#define ResourceOverride_bytes 0x8
#define ResourceRomEntry_id 0x0
#define ResourceRomEntry_offset 0x4
#define ResourceRomEntry_length 0x8
#define ResourceRomEntry_bytes 0xc
#define ResourceRomHeader_version 0x0
#define ResourceRomHeader_index_bytes 0x4
#define ResourceRomHeader_type_count 0x8
#define ResourceRomHeader_types 0xc
#define ResourceRomHeader_bytes 0xc
#define ResourceRomType_type 0x0
#define ResourceRomType_count 0x4
#define ResourceRomType_dense 0x8
#define ResourceRomType_entries 0xc
#define ResourceRomType_bytes 0x10
#define ResourceScreenController_screen_definition 0xb0
#define ResourceScreenController_layout 0xe0
#define ResourceScreenController_show_reason 0xe4
#define ResourceScreenController_activating 0xe8
#define ResourceScreenController_bytes 0xec
#define ResourceScreenController_show_layout_method 0x124
#define ResourceScreenController_vtable_bytes 0x128
#define RomResourceIndex_index 0x0
#define RomResourceIndex_data 0x8
#define RomResourceIndex_type_count 0xc
#define RomResourceIndex_types 0x10
#define RootView_compositor 0xe8
#define RootView_compositing 0x100
#define RootView_invalidate_suspended 0x101
#define SCSIContext_media 0x0
#define SCSIContext_disk_client 0x8
#define SCSIContext_buffer 0x30
#define SCSIContext_prevent_removal 0x50
#define SCSIContext_medium_started 0x51
#define SCSIContext_last_result 0x5c
#define SCSIContext_firmware_cursor 0x454
#define SCSIContext_firmware_start_block 0x458
#define SCSIContext_firmware_changed 0x45c
#define SCSIContext_restart_pending 0x45d
#define SCSIResult_status 0x0
#define SCSIResult_sense_key 0x1
#define SCSIResult_asc_ascq 0x2
#define SCSITransport_get_command_method 0x8
#define SCSITransport_receive_method 0xc
#define SCSITransport_send_method 0x10
#define SbitFont_glyph_set 0xa0
#define ScalableFont_path 0x58
#define ScalableFont_loaded_glyph 0x60
#define ScalableFont_open 0x62
#define ScalableFont_file_slot 0x64
#define ScalableFont_size 0x68
#define ScalableFont_kerning 0x6c
#define ScalableFont_glyph_cache 0x70
#define ScalableFont_permanent_map 0x74
#define ScalableFont_permanent_count 0x78
#define ScalableFont_char_width 0x7c
#define ScalableFont_char_height 0x80
#define ScalableFont_hres 0x84
#define ScalableFont_vres 0x88
#define ScalableFont_glyph_set 0x8c
#define ScalableFont_bytes 0x90
#define ScaledFontEntry_family 0x2
#define ScaledFontEntry_file_family 0x44
#define ScaledFontEntry_style 0x84
#define ScaledFontEntry_height 0x86
#define ScaledFontEntry_size 0x88
#define ScaledFontEntry_hres 0x8a
#define ScaledFontEntry_vres 0x8c
#define ScaledFontEntry_path 0x90
#define ScaledFontEntry_record 0x94
#define ScaledFontEntry_font 0x98
#define ScaledFontEntry_bytes 0x9c
#define ScreenController_name 0x28
#define ScreenController_name_method 0x8c
#define ScreenController_timer 0x50
#define ScreenController_timer_period 0x54
#define ScreenController_timer_method 0xe0
#define ScreenController_screen_id_method 0x68
#define ScreenController_allows_idle_jump_method 0xa4
#define ScreenController_push_method 0xd0
#define ScreenController_below 0x14
#define ScreenController_selection_model 0x44
#define ScreenController_pop_method 0xbc
#define ScreenController_switch_layout_method 0x120
#define ScreenController_transition_ended_method 0x108
#define ScreenController_emit_event_method 0x11c
#define ScreenController_pop_self_method 0xb8
#define ScreenController_controller_event_method 0x10c
#define ScreenController_named_event_method 0x110
#define ScreenController_action_method 0x114
#define ScreenController_event_method 0x30
#define ScreenController_activate_method 0xec
#define ScreenController_destroy_method 0x4
#define ScreenController_deactivate_method 0xf0
#define ScreenController_push_flags 0x18
#define ScreenController_pass_through 0x20
#define ScreenController_pop_after_enter 0x41
#define ScreenController_first_enter 0x48
#define ScreenController_events 0x94
#define ScreenController_enter_method 0x78
#define ScreenController_cover_method 0x7c
#define ScreenController_leave_method 0x80
#define ScreenDefinition_layout 0x30
#define ScreenDefinition_show_reason 0x34
#define ScreenDefinition_transition 0x36
#define ScreenDefinition_screen 0x4
#define ScreenDefinition_layout_cache 0xc
#define ScreenLayoutEntry_layout 0x0
#define ScreenLayoutEntry_kind 0x4
#define ScreenLayoutEntry_refresh 0x8
#define ScreenLayoutEntry_bytes 0xc
#define ScreenLockService_screen_state 0x68
#define ScreenLockService_typed 0x6c
#define ScreenLockService_combination 0x74
#define ScreenLockService_new_combination 0x7c
#define ScreenLockService_focused_digit 0x8c
#define ScreenLockService_volume_entry 0xa0
#define ScreenLockService_volume_typed 0xa4
#define ScreenLockService_volume_combination 0xac
#define ScreenLockService_lock_state 0xb4
#define ScreenLockService_relock 0xb8
#define ScreenState_top_row 0x0
#define ScreenState_row_id 0x4
#define ScreenState_index 0x8
#define ScreenState_row_offset 0xc
#define ScreenState_bytes 0x10
#define ScrollBarView_scrolled_view 0xb4
#define ScrollBarView_style 0xb8
#define ScsiDiskClient_context 0x8
#define ScsiDiskClient_wanted 0xc
#define ScsiDiskClient_state 0xd
#define ScsiDiskMedia_last_block 0x58
#define ScsiDiskMedia_lba48 0x5c
#define ScsiDiskMedia_block_bytes 0x64
#define SearchController_service 0xbc
#define SearchController_sort_timer 0xc0
#define SearchResults_published 0x0
#define SearchResults_songs 0x4
#define SearchResults_artists 0x8
#define SearchResults_albums 0xc
#define SearchResults_query 0x10
#define SearchResults_top 0x14
#define SearchResults_scores 0x68
#define SearchResults_bytes 0x74
#define SearchRow_number 0x0
#define SearchRow_kind 0x4
#define SearchRow_score 0x6
#define SearchRow_bytes 0x8
#define SearchRows_results 0x0
#define SearchRows_sorted_count 0x4
#define SearchRows_followed_index 0x8
#define SearchRows_rows_begin 0xc
#define SearchRows_rows_end 0x10
#define SearchService_library_browser 0x28
#define SearchService_query_active 0x19
#define SearchService_kind_mode 0x1a
#define SearchService_query 0x1c
#define SearchService_results 0x2c
#define SearchService_empty_results 0x30
#define SearchService_cache 0x34
#define SearchService_cache_count 0x48
#define SearchService_rows 0x4c
#define SearchService_request 0x64
#define SearchService_top_changed 0x66
#define SearchService_busy 0x6c
#define SearchService_poll_timer 0x80
#define SeasonRow_number 0x0
#define SeasonRow_episode_count 0x4
#define SeasonRow_bytes 0x8
#define SelectionModel_current_index_method 0x168
#define SelectionModel_current_item_index_method 0x16c
#define SelectionModel_scroll_view_method 0x140
#define SelectionModel_find_view_method 0xf8
#define SelectionModel_find_view_below_method 0x100
#define SelectionModel_focused_view 0x38
#define SelectionModel_focused_view_method 0xe4
#define SelectionModel_show_alarm_method 0x17c
#define SelectionModel_mark_alarm_method 0x180
#define SelectionModel_flash_row_method 0x18c
#define SelectionModel_alarm_timer 0x78
#define SelectionModel_alarm_waiting 0x190
#define SelectionModel_glyphs_ready 0x118
#define SelectionModel_clock_date 0x14c
#define SelectionModel_clock_text 0x156
#define SerialContext_transport_id 0x0
#define SerialContext_port 0x1
#define SerialContext_resource 0x4
#define SerialContext_tx_event 0xc
#define SerialContext_restart_event 0x10
#define SerialContext_frame_event 0x14
#define SerialContext_rx_event 0x18
#define SerialContext_iap_port 0x1c
#define SerialContext_port1_byte 0x20
#define SerialContext_frames 0x22
#define SerialContext_frame_read 0x840
#define SerialContext_frame_write 0x844
#define SerialContext_parse_state 0x851
#define SerialContext_rx_ring 0x85c
#define SerialFrame_ready 0x0
#define SerialFrame_length 0x2
#define SerialFrame_payload 0x4
#define SerialFrame_bytes 0x206
#define SerialTransport_iap_port 0x8
#define SerialTransport_manager 0x10
#define SerialTransport_serial_port 0x14
#define SerialTransport_bytes 0x18
#define SeriesRow_name 0x0
#define SeriesRow_season_count 0x4
#define SeriesRow_episode_count 0x8
#define SeriesRow_artwork_id 0xc
#define SeriesRow_bytes 0x10
#define Service_interface_method 0x14
#define SettingsLanguage_name 0x0
#define SettingsLanguage_code 0x4
#define SettingsLanguage_preference 0x8
#define SettingsLanguage_bytes 0xc
#define SettingsMenuListController_settings_model 0xb0
#define SettingsMenuListScreenController_screen_definition 0xc0
#define SettingsMenuListScreenController_bytes 0xfc
#define SettingsModel_main_radio_row 0x18
#define SettingsModel_music_radio_row 0x20
#define SettingsModel_backlight_preview_index 0x2c
#define SettingsModel_preferences 0x378
#define SettingsModel_scrolling_speed 0x37c
#define Sha1HwState_partial 0x0
#define Sha1HwState_count_low 0x40
#define Sha1HwState_count_high 0x44
#define Sha1HwState_control 0x48
#define Sha1HwState_digest 0x4c
#define Sha1HwState_flags 0x50
#define Sha1HwState_bytes 0x54
#define SilverBridgeView_state 0x109
#define SilverBridgeView_font_index 0x11c
#define SilverBridgeView_build_count 0x120
#define SleepService_second_timer 0x60
#define SleepTimerChoice_label 0x0
#define SleepTimerChoice_minutes 0x4
#define SleepTimerChoice_bytes 0x8
#define SocTimer_config 0x0
#define SocTimer_command 0x4
#define SocTimer_match 0x8
#define SocTimer_prescale 0x10
#define SocTimer_counter 0x14
#define SocTimer_bytes 0x20
#define SongArtworkProvider_source_kind 0x4
#define SongArtworkProvider_model 0x8
#define SongArtworkProvider_artwork_model 0xc
#define SongArtworkProvider_bytes 0x10
#define SongArtworkProvider_get_count_method 0x8
#define SongArtworkProvider_get_artwork_id_method 0xc
#define SongArtworkProvider_get_image_location_method 0x20
#define SongListController_context_row 0xd4
#define SongListScreenController_screen_definition 0xd8
#define SongListScreenController_layout 0x108
#define SongModel_get_item_method 0x22c
#define SongRecordExtension_flags 0x0
#define SongRecordExtension_podcast_url 0x4
#define SongRecordExtension_description 0x8
#define SongRecordExtension_series_name 0xc
#define SongRecordExtension_episode_number 0x10
#define SongRecordExtension_chapter_data 0x14
#define SongRecordExtension_release_date 0x18
#define SongRecordExtension_season_number 0x20
#define SongRecordExtension_bytes 0x2c
#define SongTextWeights_entries 0x0
#define SongTextWeights_count 0x4
#define SongTextWeights_limit 0x8
#define SourceBinding_service 0x0
#define SourceBinding_property 0x4
#define SourceBinding_destination 0x8
#define SqliteDatabase_db 0x4
#define SqliteDatabase_is_open 0x8
#define SqliteDatabase_lock 0xc
#define SqliteFile_methods 0x0
#define SqliteFile_file 0x4
#define SqliteFile_is_open 0x8
#define SqliteFile_delete_on_close 0x9
#define SqliteFile_flags 0xc
#define SqliteRowReader_column_kind_method 0x18
#define SqliteRowReader_text_method 0x20
#define SqliteRowReader_int_method 0x40
#define SqliteRowReader_int64_method 0x44
#define SqliteRowReader_double_method 0x48
#define SqliteRowReader_blob_method 0x4c
#define SsinInstance_view_bindings 0x0
#define SsinInstance_template 0x4
#define SsinInstance_layout_events_id 0x8
#define SsinInstance_flags 0x10
#define SsinInstance_enter_style 0xc
#define SsinInstance_leave_style 0xe
#define SsinInstance_shared_style 0x10
#define StarView_value 0xa8
#define StarView_minimum 0xac
#define StarView_maximum 0xb0
#define StarView_filled_cache 0xb4
#define StarView_empty_cache 0xb8
#define StarView_spacing 0xbc
#define StopwatchService_sessions 0x2c
#define StopwatchService_session_count 0x34
#define StopwatchService_current_session 0x48
#define StopwatchService_running 0x4c
#define StopwatchService_timer 0x50
#define StopwatchService_state 0x7c
#define StopwatchService_selected_index 0x80
#define StopwatchService_dirty 0x98
#define StopwatchSession_last_us 0x4
#define StopwatchSession_total 0x8
#define StopwatchSession_lap 0xc
#define StopwatchSession_longest_lap 0x14
#define StopwatchSession_shortest_lap 0x18
#define StopwatchSession_average_lap 0x1c
#define StopwatchSession_start_time 0x24
#define StopwatchSession_laps 0x30
#define StopwatchSession_lap_count 0x34
#define StopwatchSession_bytes 0x48
#define StorageArbiter_active 0x10
#define StorageArbiter_clients 0x14
#define StorageArbiter_owner 0x20
#define StorageArbiter_pending 0x24
#define StreamBlockPool_entry_bytes 0x14
#define StreamBlockPool_lock 0xa00
#define StreamBlockPoolEntry_block 0x0
#define StreamBlockPoolEntry_state 0x8
#define StreamBlockPoolEntry_next 0xc
#define StreamBlockPoolEntry_owner 0x10
#define StreamEngine_stream_table 0xa0c
#define StreamEngine_read_pass 0xcb0
#define StringCache_magic 0x0
#define StringCache_flags 0x4
#define StringCache_entries 0x8
#define StringCache_ref_counts 0xc
#define StringCache_data 0x10
#define StringCache_hash_index 0x14
#define StringCache_hash_index_2 0x18
#define StringCache_entry_count 0x1c
#define StringCache_free_entry 0x20
#define StringCache_free_bytes 0x24
#define StringCache_data_step 0x28
#define StringCache_entry_step 0x2c
#define StringCache_readers 0x30
#define StringCache_released_bytes 0x34
#define StringCache_name 0x38
#define StringCache_bytes 0x58
#define StringCacheEntry_offset 0x0
#define StringCacheEntry_length 0x4
#define StringCacheEntry_bytes 0x8
#define StringInputStream_next 0x24
#define StringInputStream_end 0x28
#define StringInputStream_bytes 0x7c
#define Surface_pixels 0x0
#define Surface_stride 0x4
#define Surface_bits_per_pixel 0x8
#define Surface_bytes_per_pixel 0xc
#define Surface_format 0x10
#define Surface_bounds 0x14
#define SysInfo_writer 0xc
#define SysInfo_xml_length 0x18
#define SysInfo_codecs_enabled 0x3e0
#define TT_Face_num_tables 0x98
#define TT_Face_dir_tables 0x9c
#define TT_Face_cmap_table 0x1f0
#define TT_Face_cmap_size 0x1f4
#define TT_Face_horz_metrics 0x2a4
#define TT_Face_horz_metrics_size 0x2a8
#define TT_Face_vert_metrics 0x2ac
#define TT_Face_vert_metrics_size 0x2b0
#define TT_Face_num_locations 0x2b4
#define TT_Face_glyph_locations 0x2b8
#define TT_Face_hdmx_table 0x2bc
#define TT_Face_hdmx_table_size 0x2c0
#define TT_Face_hdmx_record_count 0x2c4
#define TT_Face_hdmx_record_size 0x2c8
#define TT_Face_hdmx_record_sizes 0x2cc
#define TT_Face_kern_table 0x2dc
#define TT_Face_kern_table_size 0x2e0
#define TT_Face_num_kern_tables 0x2e4
#define TT_Face_kern_avail_bits 0x2e8
#define TT_Face_kern_order_bits 0x2ec
#define TT_Face_bytes 0x308
#define TVEncoderRegs_clock 0x0
#define TVEncoderRegs_config 0x8
#define TVEncoderRegs_dac_power 0x3c
#define TVEncoderRegs_copy_protection 0x100
#define TVEncoderRegs_field_interrupt 0x280
#define TVEncoderRegs_field_interrupt_mask 0x284
#define TVEncoderRegs_closed_caption 0x3c0
#define TVEpisodesScreenController_screen_definition 0xd0
#define TVEpisodesScreenController_layout 0x100
#define TVMixerRegs_control 0x0
#define TVMixerRegs_config 0x4
#define TVMixerRegs_video_blend 0x8
#define TVMixerRegs_window_blend 0xc
#define TVMixerRegs_window0 0x10
#define TVMixerRegs_window_step 0xc
#define TVMixerRegs_priority 0x40
#define TVMixerRegs_background_color 0x48
#define TVOutState_video_fit 0x0
#define TVOutState_wide_screen 0x1
#define TVOutState_standard 0x2
#define TVOutState_scan 0x3
#define TVOutState_connection 0x4
#define TVOutState_copy_level 0x7
#define TVOutState_needs_video_setup 0x8
#define TVOutState_width 0x24
#define TVOutState_lines 0x20
#define TVScalerRegs_control 0x0
#define TVScalerRegs_reset 0x4
#define TVScalerRegs_update 0x8
#define TVScalerRegs_field 0xc
#define TVScalerRegs_luma 0x28
#define TVScalerRegs_cr_or_cbcr 0x2c
#define TVScalerRegs_cb 0x30
#define TVScalerRegs_luma_second 0x34
#define TVScalerRegs_cbcr_second 0x38
#define TVScalerRegs_source_x 0x44
#define TVScalerRegs_source_y 0x48
#define TVScalerRegs_source_width 0x4c
#define TVScalerRegs_source_height 0x50
#define TVScalerRegs_x 0x54
#define TVScalerRegs_y 0x58
#define TVScalerRegs_width 0x5c
#define TVScalerRegs_height 0x60
#define TVScalerRegs_horizontal_ratio 0x64
#define TVScalerRegs_vertical_ratio 0x68
#define TVScalerRegs_luma_horizontal_filter 0x6c
#define TVScalerRegs_three_planes 0x3c0
#define TVScalerRegs_luma_stride 0x3c4
#define TVScalerRegs_chroma_stride 0x3c8
#define TVScalerRegs_endian 0x3cc
#define TVSeasonsScreenController_screen_definition 0xdc
#define TVSeasonsScreenController_layout 0x10c
#define TVShowsScreenController_screen_definition 0xd8
#define TVShowsScreenController_layout 0x108
#define TemplateOwner_context 0x38
#define TemplateOwner_bounds 0x80
#define TemplateOwner_templates 0xa8
#define TemplateOwner_list_kinds 0x108
#define TemplateResource_has_styles 0x4
#define TemplateResource_styles 0x6
#define TemplateResource_control_enter 0xa
#define TemplateResource_control_leave 0xc
#define TemplateStyle_enter 0x0
#define TemplateStyle_leave 0x2
#define TemplateStyle_shared 0x8
#define TemplateStyle_bytes 0xc
#define TemplateView_control_enter_style 0x28
#define TemplateView_control_leave_style 0x2c
#define TemplateView_own_layer_method 0x12c
#define TemplateView_leave_layer_method 0x130
#define TemplateView_enter_styles 0xfc
#define TemplateView_leave_styles 0x107
#define TemplateView_shared_styles 0x112
#define TemplateView_kind 0x11e
#define TemplateView_scroll_step 0xe8
#define TemplateView_scrollable 0xf0
#define TemplateView_scrollable_method 0x160
#define TemplateView_scroll_parent_method 0x164
#define TextView_context 0xa4
#define TextView_no_property 0xe8
#define TextView_align 0xe9
#define TextView_text_flags 0xf0
#define TextView_color 0xf4
#define TextView_text 0xf8
#define TextView_wrapped_lines 0x1e0
#define TextView_text_changed 0x1f0
#define TextView_size_to_text_method 0x11c
#define TextView_cached_text 0x10c
#define TextView_cached_text_valid 0x1f1
#define TextView_caches_text_method 0x120
#define TextViewDescriptor_flags 0x5c
#define TextViewDescriptor_source 0x64
#define TextViewDescriptor_font 0x68
#define TextViewDescriptor_color 0x70
#define TextViewDescriptor_align 0x78
#define TextViewDescriptor_vertical_align 0x7c
#define TextViewDescriptor_truncation 0x80
#define ThreadMessage_kind 0x4
#define ThreadMessage_body 0x8
#define ThreadMessage_bytes 0xc
#define ThreadMessageBody_id 0x4
#define ThreadMessageBody_payload_bytes 0x8
#define ThreadMessageBody_payload 0xc
#define ThreadMessageBody_bytes 0x10
#define ThreadRecord_kernel_thread 0x0
#define ThreadRecord_entry 0x4
#define ThreadRecord_context 0x8
#define ThreadRecord_name 0xc
#define ThreadRecord_stack_base 0x40
#define ThreadRecord_bytes 0x44
#define ThreeBandEQ_enable_method 0x8
#define ThreeBandEQ_is_enabled_method 0xc
#define ThreeBandEQ_reset_method 0x10
#define ThreeBandEQ_set_sample_rate_method 0x14
#define ThreeBandEQ_output_frames_method 0x18
#define ThreeBandEQ_process_method 0x1c
#define ThreeBandEQ_sample_rate 0x4
#define ThreeBandEQ_enabled 0x8
#define ThreeBandEQ_stages 0xc
#define ThreeBandEQ_preset 0xb4
#define ThreeBandEQ_bytes 0xb8
#define TimeZone_city 0x0
#define TimeZone_city_name 0x4
#define TimeZone_region 0x8
#define TimeZone_zone_id 0xa
#define TimeZone_map_x 0xc
#define TimeZone_map_y 0xe
#define TimeZone_offset_key 0x10
#define TimeZone_bytes 0x14
#define TimeZoneOffset_minutes 0x0
#define TimeZoneOffset_key 0x2
#define TimeZoneOffset_bytes 0x4
#define TimerEventPayload_timer 0x8
#define TitleClock_states 0x18
#define TitleClock_view 0x5c
#define TitleClock_model 0x60
#define TitleClock_showing_time 0x64
#define TitleClock_wheel_touch 0x68
#define TitleClock_title_timer 0x6c
#define TitleClock_refresh_timer 0x98
#define TitleClock_time_text 0xc4
#define TitleClock_bytes 0xd8
#define TitleClock_vtable_bytes 0x78
#define Tone_valid 0x0
#define Tone_name 0x4
#define Tone_notes 0xc
#define Tone_note_count 0xfac
#define Tone_bytes 0xfb0
#define TrackData_record_count 0x24
#define TrackData_records 0x28
#define TrackData_records_tail 0x2c
#define TrackData_flags_20 0x20
#define TrackData_flags_21 0x21
#define TrackData_record_pool 0x44
#define TrackData_extension_pool 0x48
#define TrackData_notifier 0x54
#define TrackData_receiver 0x88
#define TrackData_title_cache 0xc0
#define TrackData_artist_cache 0x118
#define TrackData_display_artist_cache 0x170
#define TrackData_album_cache 0x1c8
#define TrackData_grouping_cache 0x220
#define TrackData_genre_cache 0x278
#define TrackData_kind_cache 0x2d0
#define TrackData_eq_cache 0x328
#define TrackData_comment_cache 0x380
#define TrackData_category_cache 0x3d8
#define TrackData_location_caches 0x430
#define TrackData_description_cache 0x7a0
#define TrackData_podcast_url_cache 0x7f8
#define TrackData_series_name_cache 0x850
#define TrackData_episode_number_cache 0x8a8
#define TrackData_record_index 0x900
#define TrackData_default_extension 0x918
#define TrackData_genius_playlist_size 0x90c
#define TrackData_genius_playlist_min 0x90e
#define TrackLoader_play_index_method 0x68
#define TrackLoader_advance_method 0xbc
#define TrackLoader_start_stream_method 0xc8
#define TrackLoader_select_index_method 0xcc
#define TrackLoader_open_upcoming_method 0xd0
#define TrackLoader_source 0x18
#define TrackLoader_current 0x40
#define TrackLoader_first_index 0x20
#define TrackLoader_entries 0x28
#define TrackLoader_entry_count 0x2c
#define UARTRegisters_ulcon 0x0
#define UARTRegisters_ucon 0x4
#define UARTRegisters_ufcon 0x8
#define UARTRegisters_umcon 0xc
#define UARTRegisters_utrstat 0x10
#define UARTRegisters_uerstat 0x14
#define UARTRegisters_ufstat 0x18
#define UARTRegisters_utxh 0x20
#define UARTRegisters_urxh 0x24
#define UARTRegisters_ubrdiv 0x28
#define UARTRegisters_uabrcnt 0x2c
#define UARTRegisters_uabrstat 0x30
#define UARTRegisters_ubrcontx 0x34
#define UARTRegisters_ubrconrx 0x38
#define UIEventBinding_handler 0x0
#define UIEventBinding_actions 0x4
#define UIEventBinding_actions_end 0x8
#define UIEventBinding_actions_allocation_end 0xc
#define UIEventBinding_handled 0x10
#define UIEventBinding_bytes 0x14
#define UIEventMap_blocks 0x0
#define UIEventMap_free 0x4
#define UIEventMap_next 0x8
#define UIEventMap_blocks_end 0xc
#define UIEventMap_head 0x10
#define UIEventMap_count 0x14
#define UIEventMap_allows_duplicates 0x18
#define UIEventMap_bytes 0x1c
#define UIEventMapNode_parent 0x4
#define UIEventMapNode_left 0x8
#define UIEventMapNode_right 0xc
#define UIEventMapNode_key 0x10
#define UIEventMapNode_binding 0x14
#define UIEventMapNode_bytes 0x28
#define UIGL_ready 0x0
#define UIGL_display 0x4
#define UIGL_surface 0x8
#define UIGL_context 0xc
#define UIKeyName_code 0x0
#define UIKeyName_name 0x4
#define UIKeyName_bytes 0x8
#define USBAudioState_high_speed 0x0
#define USBAudioState_streaming 0x1
#define USBAudioState_usb 0x4
#define USBAudioState_semaphore 0x8
#define USBAudioState_lock 0xc
#define USBAudioState_host_rate 0x10
#define USBAudioState_remainder 0x14
#define USBAudioStream_activate_method 0x18
#define USBAudioStream_deactivate_method 0x1c
#define USBAudioStream_set_interface_method 0x24
#define USBAudioStream_control_write_method 0x2c
#define USBController_endpoint_directions 0x4
#define USBController_dynamic_fifos 0x17
#define USBController_endpoint_count 0x1a
#define USBController_fifo_words 0x20
#define USBController_dedicated_tx_fifos 0x2b
#define USBController_control_endpoint_count 0x31
#define USBController_test_mode 0x88
#define USBController_saved_interrupt_mask 0x8c
#define USBController_setup_buffer 0x94
#define USBControllerRegisters_dsts 0x808
#define USBControllerRegisters_daint 0x818
#define USBControllerRegisters_doepctl0 0xb00
#define USBControllerRegisters_doepint0 0xb08
#define USBControllerRegisters_doeptsiz0 0xb10
#define USBControllerRegisters_doepdma0 0xb14
#define USBControllerRegisters_endpoint_stride 0x20
#define USBControllerRegisters_session_control 0x0
#define USBControllerRegisters_bus_config 0x8
#define USBControllerRegisters_phy_interface_config 0xc
#define USBControllerRegisters_reset_control 0x10
#define USBControllerRegisters_interrupt_status 0x14
#define USBControllerRegisters_interrupt_mask 0x18
#define USBControllerRegisters_receive_fifo_size 0x24
#define USBControllerRegisters_transmit_fifo0_size 0x28
#define USBControllerRegisters_transmit_fifo1_size 0x104
#define USBControllerRegisters_core_id 0x40
#define USBControllerRegisters_hardware_config1 0x44
#define USBControllerRegisters_host_port 0x440
#define USBControllerRegisters_device_config 0x800
#define USBControllerRegisters_device_control 0x804
#define USBControllerRegisters_in_control0 0x900
#define USBControllerRegisters_in_interrupt0 0x908
#define USBControllerRegisters_in_transfer_size0 0x910
#define USBControllerRegisters_in_dma_address0 0x914
#define USBControllerRegisters_phy_clock_gate 0xe00
#define USBDevice_controller 0x34
#define USBDevice_interfaces 0x38
#define USBDevice_hid 0x44
#define USBDevice_configuration_count 0x5c
#define USBDevice_descriptor_buffer 0x70
#define USBDevice_sysinfo 0x7c
#define USBDevice_manufacturer_string 0x88
#define USBDevice_product_string 0x8c
#define USBDevice_setup 0x90
#define USBDevice_request_type 0x90
#define USBDevice_request 0x91
#define USBDevice_value 0x92
#define USBDevice_index 0x94
#define USBDevice_length 0x96
#define USBDevice_max_packet 0xa0
#define USBDevice_ep0_buffer 0xb4
#define USBDevice_host_to_device 0xb8
#define USBDevice_data_length 0xbc
#define USBDevice_device_state 0xc1
#define USBDevice_configuration 0xc4
#define USBDevice_bytes 0xd0
#define USBDevice_iso_batch_packets 0xc
#define USBDevice_iso_batch_counts 0x1c
#define USBDevice_iso_batch_write 0x2c
#define USBDevice_iso_batch_read 0x30
#define USBDevice_pending_address 0xc0
#define USBDevice_suspended 0xcc
#define USBDeviceState_stop_requested 0x1
#define USBDeviceState_device 0x10
#define USBDeviceState_endpoint_slots 0x28
#define USBDeviceState_suspended_configured 0x0
#define USBDeviceState_suspend_extra_milliamps 0x2
#define USBDeviceState_extra_milliamps 0x4
#define USBDeviceState_address 0xc
#define USBDeviceTask_state 0x6
#define USBDeviceTask_lock 0x8
#define USBDeviceTask_event 0x10
#define USBDeviceTask_process 0x14
#define USBDeviceTask_usb 0x18
#define USBDeviceTask_start_method 0x18
#define USBDeviceTask_stop_method 0x24
#define USBDeviceTask_powered_method 0x30
#define USBEndpointSlot_endpoint 0x0
#define USBEndpointSlot_semaphore 0x4
#define USBEndpointSlot_residual 0x8
#define USBEndpointSlot_max_transfer 0xc
#define USBEndpointSlot_status 0x10
#define USBEndpointSlot_isochronous 0x11
#define USBEndpointSlot_interrupt 0x12
#define USBEndpointSlot_enabled 0x13
#define USBEndpointSlot_busy 0x14
#define USBEndpointSlot_size 0x18
#define USBHID_transport 0x8
#define USBHID_usb 0xc
#define USBHID_listener 0x10
#define USBHID_active 0x14
#define USBHID_report_map 0x1c
#define USBHID_in_buffer 0x2c
#define USBHID_out_buffer 0x30
#define USBHID_in_capacity 0x34
#define USBHID_out_capacity 0x38
#define USBHID_send_lock 0x44
#define USBHID_receive_paused 0x4c
#define USBHID_receive_lock 0x50
#define USBHID_link_state 0x58
#define USBHID_activate_method 0x18
#define USBHID_deactivate_method 0x1c
#define USBHID_control_write_method 0x2c
#define USBHID_send_method 0x34
#define USBHID_resume_receive_method 0x38
#define USBHIDTransport_send_method 0x0
#define USBHIDTransport_resume_receive_method 0x8
#define USBInterface_activate_method 0x18
#define USBInterface_deactivate_method 0x1c
#define USBInterface_control_read_method 0x20
#define USBInterface_no_data_request_method 0x24
#define USBInterface_write_buffer_method 0x28
#define USBInterface_control_write_method 0x2c
#define USBInterface_alternate_setting 0x4
#define USBInterface_get_descriptors_method 0x8
#define USBInterface_get_class_descriptor_method 0xc
#define USBInterface_set_device_method 0x10
#define USBInterface_owns_endpoint_method 0x14
#define USBPhyRegisters_power 0x0
#define USBPhyRegisters_clock 0x4
#define USBPhyRegisters_reset 0x8
#define USBPhyRegisters_mode 0x18
#define USBPhyRegisters_status 0x28
#define USBReportMap_high_speed 0x0
#define USBReportMap_hs_in_count 0x2
#define USBReportMap_fs_in_count 0x4
#define USBReportMap_hs_out_count 0x6
#define USBReportMap_fs_out_count 0x8
#define USBReportMap_in_table 0xc
#define USBRoleClient_phase 0x4
#define USBRoleClient_role 0x5
#define USBRoleClient_role_method 0x8
#define USBRoleManager_role 0x0
#define USBRoleManager_clients 0x4
#define USBRoleManager_lock 0x10
#define UartStatus_rx 0x0
#define UartStatus_overrun 0x4
#define UartStatus_tx 0x8
#define UartStatus_error 0xc
#define UartStatus_break_detect 0x10
#define UartStatus_frame_error 0x14
#define UartStatus_autobaud_done 0x18
#define UartStatus_bytes 0x1c
#define VideoCodecRegs_status 0x0
#define VideoCodecRegs_frame_start 0x1000c
#define VideoCodecRegs_reader_status 0x60000
#define VideoCodecRegs_reader_start 0x6000c
#define VideoCodecRegs_data 0x60018
#define VideoCodecRegs_data_end 0x6001c
#define VideoCodecRegs_reference_y 0x6002c
#define VideoCodecRegs_reference_cbcr 0x60034
#define VideoCodecRegs_output_y 0x6003c
#define VideoCodecRegs_output_cbcr 0x60044
#define VideoCodecRegs_size 0x6006c
#define VideoPicture_pool 0x54
#define VideoPicture_layout 0x58
#define VideoPicture_flags 0x5c
#define VideoPicture_height 0x60
#define VideoPicture_width 0x64
#define VideoPicture_stride 0x68
#define VideoPicture_references 0x6c
#define VideoPicture_plane_bytes 0x70
#define VideoPicture_y 0x74
#define VideoPicture_cbcr 0x78
#define VideoPicture_cb 0x7c
#define VideoPicture_cr 0x80
#define VideoPicture_time 0x84
#define VideoPicture_frame_time 0x88
#define VideoPicture_heap 0x8c
#define VideoPicture_lock 0x90
#define VideoPicture_bytes 0xa4
#define VideoPicturePool_count 0x0
#define VideoPicturePool_layout 0x8
#define VideoPicturePool_pictures 0xc
#define VideoPicturePool_in_use 0x34
#define VideoPicturePool_lock 0x40
#define VideoPicturePool_condition 0x48
#define VideoPicturePool_bytes 0x54
#define VideoPlaylistsScreenController_screen_definition 0xd4
#define VideoPlaylistsScreenController_layout 0x104
#define VideoSession_decoder 0x0
#define VideoSession_picture_pool 0x4
#define VideoSession_avs_manager 0x8
#define VideoSession_is_open 0xc
#define VideoSession_is_stopped 0xf
#define VideoSession_reopen 0x10
#define VideoSession_info 0x18
#define View_fit_children_method 0x84
#define View_layout_method 0x88
#define View_parent 0x34
#define View_model 0x38
#define View_property_type 0x40
#define View_property 0x44
#define View_refresh_method 0xd4
#define View_own_layer_method 0xac
#define View_leave_layer_method 0xb0
#define View_destroy_method 0x4
#define View_bytes 0xa4
#define View_options_bytes 0x5c
#define View_vtable_bytes 0x114
#define View_draw_method 0x74
#define View_draw_clipped_method 0x70
#define View_background_color 0x90
#define View_window 0x3c
#define View_bounds 0x80
#define View_offset_method 0xd0
#define View_reload_method 0xd8
#define View_visible_property 0x98
#define View_visible_model 0x9c
#define View_id 0x4c
#define View_find_view_method 0xe4
#define View_linked_view_method 0xfc
#define View_has_event_target_method 0x18
#define View_flags 0x48
#define View_show_method 0xa0
#define View_parent_shown_method 0xa4
#define View_enable_method 0xc0
#define View_parent_enabled_method 0xc4
#define View_children 0xa8
#define View_child_count 0xac
#define View_child_items 0xb0
#define View_constraints 0x50
#define View_set_bounds_method 0x68
#define View_scroll_by_method 0x144
#define View_scroll_children_method 0x158
#define ViewConstraints_top_reference 0x0
#define ViewConstraints_top_mode 0x4
#define ViewConstraints_top_offset 0x8
#define ViewConstraints_left_reference 0xc
#define ViewConstraints_left_mode 0x10
#define ViewConstraints_left_offset 0x14
#define ViewConstraints_bottom_reference 0x18
#define ViewConstraints_bottom_mode 0x1c
#define ViewConstraints_bottom_offset 0x20
#define ViewConstraints_right_reference 0x24
#define ViewConstraints_right_mode 0x28
#define ViewConstraints_right_offset 0x2c
#define ViewConstraints_bytes 0x30
#define ViewDescriptor_frame 0x0
#define ViewDescriptor_left_offset 0x0
#define ViewDescriptor_left_reference_view 0x4
#define ViewDescriptor_left_anchor_mode 0x8
#define ViewDescriptor_top_offset 0xc
#define ViewDescriptor_top_reference_view 0x10
#define ViewDescriptor_top_anchor_mode 0x14
#define ViewDescriptor_bottom_offset 0x18
#define ViewDescriptor_bottom_reference_view 0x1c
#define ViewDescriptor_bottom_anchor_mode 0x20
#define ViewDescriptor_right_offset 0x24
#define ViewDescriptor_right_reference_view 0x28
#define ViewDescriptor_right_anchor_mode 0x2c
#define ViewDescriptor_id 0x30
#define ViewDescriptor_type 0x4c
#define ViewDescriptor_options_bytes 0x5c
#define ViewLayout_title 0x24
#define ViewOptions_left_offset 0x0
#define ViewOptions_top_offset 0xc
#define ViewOptions_bottom_offset 0x18
#define ViewOptions_right_offset 0x24
#define ViewOptions_bytes 0x5c
#define VoiceMemos_elapsed_seconds 0x80
#define VoiceMemos_elapsed_minutes 0x81
#define VoiceMemos_elapsed_hours 0x82
#define VoiceMemos_recording 0x8a
#define VoiceMemos_paused 0x8c
#define VoiceMemos_prepared 0x8e
#define VoiceMemos_quality 0xa1
#define VoiceMemosMenu_resume_timer 0xb0
#define VoicePhrase_kind_method 0x8
#define VoicePhrase_next 0x4
#define VoicePhrase_id 0x8
#define VoicePhrase_arguments 0xc
#define VoicePhrase_pause_ms 0x10
#define VoicePhrase_bytes 0x14
#define VoicePromptEvent_code 0x8
#define VoicePromptEvent_status 0xc
#define VoicePromptEvent_player 0x10
#define VoicePromptEvent_context 0x14
#define VoicePromptEvent_bytes 0x18
#define VoicePromptPlayer_sound 0x4
#define VoicePromptPlayer_recipient 0x20
#define VoicePromptPlayer_first_sound 0x24
#define VoicePromptPlayer_last_sound 0x28
#define VoicePromptPlayer_volume 0x30
#define VoicePromptPlayer_bytes 0x38
#define VoicePromptRequest_delete_method 0x4
#define VoicePromptRequest_stream 0x4
#define VoicePromptRequest_recipient 0x8
#define VoicePromptRequest_context 0xc
#define VoicePromptRequest_voice_type 0x10
#define VoicePromptRequest_flags 0x14
#define VoicePromptRequest_parser 0x18
#define VoicePromptRequest_loader 0x1c
#define VoicePromptRequest_phrases 0x20
#define VoicePromptRequest_player 0x24
#define VoicePromptRequest_bytes 0x28
#define VoicePrompts_work_loop 0x34
#define VoicePrompts_lock 0x38
#define VoicePrompts_play_request 0x48
#define VoicePrompts_prepare_request 0x5c
#define VoicePrompts_bytes 0x6c
#define Volume_listeners 0x14
#define Volume_muted 0x51
#define Volume_apply_method 0x54
#define Volume_get_method 0x5c
#define Volume_ceiling_method 0x60
#define Volume_effective_ceiling_method 0x64
#define Volume_mute_method 0x70
#define Volume_unmute_method 0x74
#define Volume_toggle_mute_method 0x78
#define Volume_set_limit_method 0x84
#define Volume_get_limit_method 0x88
#define Volume_current 0x58
#define Volume_limit 0x5c
#define Volume_track_adjustment 0x60
#define Volume_warning_acknowledged 0x54
#define Volume_warning_changed 0x55
#define Volume_limit_enabled 0x52
#define Volume_get_limit_enabled_method 0x8c
#define VolumeAccess_lock 0xc
#define VolumeAccess_bytes 0x10
#define WAVParser_name 0x4
#define WAVParser_frames_per_read 0xc
#define WAVParser_file 0x10
#define WAVParser_path 0x14
#define WAVParser_channels 0x414
#define WAVParser_sample_rate 0x418
#define WAVParser_bits 0x41c
#define WAVParser_data_offset 0x420
#define WAVParser_data_bytes 0x424
#define WAVParser_duration_ms 0x428
#define WAVParser_bitrate 0x42c
#define WAVParser_frame_bytes 0x430
#define WAVParser_read_bytes 0x434
#define WAVParser_position 0x438
#define WAVParser_descriptor 0x43c
#define WAVParser_bytes 0x440
#define WakeAlarmSlot_active 0xe
#define WakeAlarmSlot_restart_idle 0xf
#define WakeAlarmSlot_semaphore 0x10
#define WakeAlarmSlot_bytes 0x14
#define WavWriter_file 0x4
#define WavWriter_header_bytes 0x8
#define WavWriter_data_bytes 0x10
#define WavWriter_open 0x18
#define WavWriter_channels 0x1c
#define WavWriter_sample_bytes 0x20
#define WavWriter_max_bytes 0x28
#define WavWriter_bytes 0x30
#define WheelAccumulator_last_event_time 0x0
#define WheelAccumulator_acceleration_deadline 0x4
#define WheelAccumulator_gesture_deadline 0x8
#define WheelAccumulator_multiplier 0xc
#define WheelAccumulator_last_motion 0x10
#define WheelAccumulator_remainder 0x14
#define WheelAccumulator_threshold 0x18
#define WheelAccumulator_max_multiplier 0x1c
#define WheelAccumulator_last_result 0x20
#define WheelAccumulator_accelerate 0x24
#define WheelAccumulator_multiplier_disabled 0x25
#define WheelAccumulator_fast_speed 0x28
#define WheelAccumulator_slow_speed 0x2c
#define WheelAccumulator_interval 0x30
#define WheelAccumulator_bytes 0x34
#define WheelController_control 0x0
#define WheelController_transmit_start 0x4
#define WheelController_status 0xc
#define WheelController_interrupt_enable 0x10
#define WheelController_acknowledge 0x14
#define WheelController_packet 0x18
#define WheelController_transmit 0x1c
#define WheelState_notify_pending 0x0
#define WheelState_reported_buttons 0x18
#define WheelState_buttons 0x20
#define WheelState_skip_packet 0x1
#define WheelState_threshold 0x4
#define WheelState_motion 0x8
#define WheelState_position 0xc
#define WheelState_reported_position 0x10
#define WheelState_touch_count 0x14
#define WheelState_previous_touch 0x1c
#define WheelState_touch 0x24
#define Window_parent_window 0x0
#define Window_bounds 0x20
#define Window_hidden 0x3d
#define Window_bitmap 0x54
#define Window_back_bitmap 0x58
#define Window_view 0x78
#define Window_dirty_rect 0xdc
#define Window_origin_x 0x30
#define Window_origin_y 0x34
#define Window_redraw_held 0x3e
#define Window_alpha 0x3f
#define Window_surfaces 0x48
#define Window_surface 0x50
#define Window_draw_bitmap 0x5c
#define Window_draw_clip 0xb4
#define Window_clip 0xc4
#define Window_dirty_lock 0xd4
#define Window_force_present 0xec
#define Window_transparent 0xee
#define Window_display 0xf4
#define Window_on_lcd 0xf8
#define Window_layer 0xfc
#define Window_compositor_layer 0x100
#define WorldClock_zone_id 0x0
#define WorldClock_offset_minutes 0x8
#define WorldClock_city_name 0xc
#define WorldClock_bytes 0x10
#define WorldClockService_clocks 0x28
#define WorldClockService_clock_count 0x2c
#define WorldClockService_selected_index 0x40
#define WorldClockService_preview_clock 0x44
#define WorldClockService_dirty 0x5c
#define WorldClockService_editing 0x5d
#define XmlFileStream_open_method 0x0
#define XmlFileStream_delete_method 0x8
#define XmlFileStream_volume 0xc
#define XmlFileStream_bytes 0x10
#define XmlNode_name 0x0
#define XmlNode_attributes 0x4
#define XmlNode_text 0x10
#define XmlNode_children_begin 0x14
#define XmlNode_children_end 0x18
#define XmlNode_children_capacity 0x1c
#define Yuv420Scale_source_y 0x0
#define Yuv420Scale_source_cb 0x4
#define Yuv420Scale_source_cr 0x8
#define Yuv420Scale_source_width 0xc
#define Yuv420Scale_source_height 0x10
#define Yuv420Scale_y 0x14
#define Yuv420Scale_cb 0x18
#define Yuv420Scale_cr 0x1c
#define Yuv420Scale_width 0x20
#define Yuv420Scale_height 0x24
#define Yuv420Scale_bytes 0x28
#define z_stream_next_in 0x0
#define z_stream_avail_in 0x4
#define z_stream_total_in 0x8
#define z_stream_next_out 0xc
#define z_stream_avail_out 0x10
#define z_stream_total_out 0x14
#define z_stream_msg 0x18
#define z_stream_state 0x1c
#define z_stream_zalloc 0x20
#define z_stream_zfree 0x24
#define z_stream_opaque 0x28
#define z_stream_data_type 0x2c
#define z_stream_adler 0x30

#define ATA_BASE 0x38700000
#define ATA_Interrupt 0x1d
#define AccessoryEvent_Attached 0x10001
#define AccessoryEvent_Authenticated 0x10004
#define AccessoryEvent_AuthenticationFailed 0x10005
#define AccessoryEvent_CertificateAccepted 0x10003
#define AccessoryEvent_Detached 0x10002
#define AccessoryEvent_EqualizerReady 0x40001
#define AccessoryInfoProperty_Manufacturer 0x9283
#define AccessoryInfoProperty_Model 0x9282
#define AccessoryInfoProperty_Name 0x9281
#define AccessoryInfoProperty_SerialNumber 0x9284
#define AccessoryInfoProperty_Version 0x9285
#define AccessoryNotification_Authenticated 0xa
#define AccessoryNotification_AuthenticationFailed 0xb
#define AccessoryNotification_CertificateAccepted 0x9
#define AccessoryNotification_Detached 0x8
#define AccessoryPowerMode_Off 0x1
#define AccessoryPowerMode_On 0x2
#define ActionSupportQuery 0xdeadbeef
#define AlarmTones_MaxCount 0x14
#define AlarmsProperty_Day 0x620a
#define AlarmsProperty_Frequencies 0x6214
#define AlarmsProperty_Label 0x620b
#define AlarmsProperty_LabelDetail 0x620c
#define AlarmsProperty_Labels 0x6215
#define AlarmsProperty_Playlists 0x6217
#define AlarmsProperty_Repeat 0x620e
#define AlarmsProperty_RowDetails 0x6207
#define AlarmsProperty_Rows 0x6206
#define AlarmsProperty_SleepTimerChoice 0x6211
#define AlarmsProperty_SleepTimerRemaining 0x6212
#define AlarmsProperty_SleepTimers 0x6213
#define AlarmsProperty_State 0x620d
#define AlarmsProperty_Time 0x6208
#define AlarmsProperty_TimeText 0x6209
#define AlarmsProperty_Tone 0x620f
#define AlarmsProperty_Tones 0x6216
#define AlarmsProperty_TriggeredText 0x621a
#define AlarmsProperty_TriggeredTime 0x621b
#define AlbumArtist_order_mode 0x2d
#define AlbumArtwork_Selector 0x2711
#define AlbumGroupFlags_Compilation 0x1
#define AlbumGroupFlags_PlaceholderAlbum 0x2
#define AnchorMode_Bottom 0x3
#define AnchorMode_CenterX 0x9
#define AnchorMode_CenterY 0xa
#define AnchorMode_ContentHeight 0x8
#define AnchorMode_ContentWidth 0x7
#define AnchorMode_Height 0x6
#define AnchorMode_Left 0x2
#define AnchorMode_Parent 0x0
#define AnchorMode_Right 0x4
#define AnchorMode_Top 0x1
#define AnchorMode_Width 0x5
#define AnimatedProperty_BottomEdge 0x7
#define AnimatedProperty_LeftEdge 0x6
#define AnimatedProperty_RightEdge 0x8
#define AnimatedProperty_TopEdge 0x5
#define AnimatedProperty_WindowAlpha 0x3
#define AnimatedProperty_WindowClipRight 0x4
#define AnimatedProperty_WindowX 0x0
#define AnimatedProperty_WindowY 0x1
#define AnimationEndKind_ApplyLinked 0xb
#define AnimationEndKind_ClearPane 0xe
#define AnimationEndKind_ClearPaneWide 0xf
#define AnimationEndKind_DeleteWindow 0x6
#define AnimationEndKind_DeleteWindowAndHide 0x7
#define AnimationEndKind_HideView 0x1
#define AnimationEndKind_RemoveView 0x4
#define AnimationEndKind_ResetWindow 0x9
#define AnimationEndKind_ShowView 0x2
#define AppMessage_AlarmDue 0x63800025
#define AppMessage_ClockSetByHost 0x63800026
#define AppMessage_DiskActivity 0x63800006
#define AppMessage_DiskBusyActivity 0x63800007
#define AppMessage_DiskGranted 0x63800004
#define AppMessage_DiskModeExited 0x6380002e
#define AppMessage_DiskModeRequest 0x63800003
#define AppMessage_ExternalPowerConnected 0x6380000e
#define AppMessage_ExternalPowerDisconnected 0x6380000f
#define AppMessage_FiveMinutes 0x63800012
#define AppMessage_HalfMinute 0x63800011
#define AppMessage_HeadphonesConnected 0x63800015
#define AppMessage_HeadphonesDisconnected 0x63800016
#define AppMessage_HoldOff 0x63800014
#define AppMessage_HoldOn 0x63800013
#define AppMessage_SleepTimerEnded 0x63800022
#define AppMessage_UsbPowerOff 0x6380000b
#define AppMessage_UsbPowerOn 0x6380000a
#define AppProperty_BatteryRange 0x6407
#define AppProperty_GameCount 0x63d4
#define AppProperty_ITunesUCount 0x63d2
#define AppProperty_Model 0x6405
#define AppProperty_Name 0x6400
#define AppProperty_PhotoCount 0x63cc
#define AppProperty_PodcastCount 0x63d0
#define AppProperty_PowerStatus 0x6408
#define AppProperty_SerialNumber 0x6404
#define AppProperty_SongCount 0x63ca
#define AppProperty_Version 0x6402
#define AppProperty_VideoCount 0x63ce
#define ArtworkCategory_Albums 0x3
#define ArtworkCategory_MusicVideos 0x2
#define ArtworkCategory_Podcasts 0xd
#define ArtworkFormatId_1009 0x3f1
#define ArtworkFormatId_1013 0x3f5
#define ArtworkFormatId_1015 0x3f7
#define ArtworkFormatId_1016 0x3f8
#define ArtworkFormatId_1017 0x3f9
#define ArtworkFormatId_1020 0x3fc
#define ArtworkFormatId_1021 0x3fd
#define ArtworkFormatId_1023 0x3ff
#define ArtworkFormatId_1024 0x400
#define ArtworkFormatId_1027 0x403
#define ArtworkFormatId_1028 0x404
#define ArtworkFormatId_1029 0x405
#define ArtworkFormatId_1031 0x407
#define ArtworkFormatId_1032 0x408
#define ArtworkFormatId_1035 0x40b
#define ArtworkFormatId_1036 0x40c
#define ArtworkFormatId_1050 0x41a
#define ArtworkFormatId_1051 0x41b
#define ArtworkFormatId_1052 0x41c
#define ArtworkFormatId_1053 0x41d
#define ArtworkFormatId_1054 0x41e
#define ArtworkFormatId_1055 0x41f
#define ArtworkFormatId_1060 0x424
#define ArtworkFormatId_1061 0x425
#define ArtworkFormatId_1065 0x429
#define ArtworkFormatId_1066 0x42a
#define ArtworkFormatId_1068 0x42c
#define ArtworkFormatId_1069 0x42d
#define ArtworkFormat_Cover128 0xf
#define ArtworkFormat_Cover200 0x10
#define ArtworkFormat_Cover320 0xa
#define ArtworkFormat_Cover55 0x8
#define ArtworkSource_SelectorKind 0x2
#define AudibleCodecTag_16kHz 0xc00c
#define AudibleCodecTag_8kHz 0xc010
#define AudibleCodecTag_MP3 0xc00d
#define AudibleParser_ReadBufferBytes 0x1900
#define AudioCodecPath_Headphones 0x2
#define AudioCodecPath_InputPower 0x1
#define AudioCodecPath_LineOut 0x4
#define AudioCodecRegister_HeadphoneLevel 0x1a
#define AudioCodecRegister_LineLevel 0x1c
#define AudioCodecRegister_OutputPower 0x3
#define AudioCodecRegister_PowerControl 0x2
#define AudioCodecRegister_ProcessorPower 0xf
#define AudioCodecRoute_AnalogInput 0x100
#define AudioCodecRoute_Headphones 0x2
#define AudioCodecRoute_HeadsetMicrophone 0x400
#define AudioCodecRoute_InputBoost 0x40
#define AudioCodecRoute_InputDirect 0x80
#define AudioCodecRoute_InputPower 0x1
#define AudioCodecRoute_LineOut 0x4
#define AudioCodecRoute_Record 0x200
#define AudioCodec_I2CAddress 0x4a
#define AudioDecoder_WaitTimeout 0xbb8
#define AudioMixer_FullMusicLevel 0x7fff
#define AudioMixer_VoiceCount 0x8
#define AudioOutput_BufferCount 0x2
#define AudioOutput_BufferFrames 0x400
#define AudioPCMFlags_End 0x2
#define AudioPCMFlags_First 0x1
#define AudioProperty_EQPreset 0x2
#define AudioProperty_PostGain 0x0
#define AudioProperty_Speed 0x1
#define AudioProperty_Unused 0x3
#define BMapFormat_BGRA8888 0x1888
#define BMapFormat_ByteSwapped 0x2000
#define BMapFormat_HasAlpha 0x1000
#define BMapFormat_Indexed16 0x65
#define BMapFormat_Indexed8 0x64
#define BMapFormat_Mask4 0x4
#define BMapFormat_Mask8 0x8
#define BMapFormat_RGB565 0x565
#define BMapPayloads_address 0x841b158
#define BMapPayloads_bytes 0x314506
#define BOOT_DESCRIPTOR 0x2203ff00
#define BOOT_SYSINFO_MAGIC 0x53797349
#define BacklightState_Off 0x1
#define BacklightState_On 0x4
#define BacklightTimer_10s 0x6035
#define BacklightTimer_15s 0x603a
#define BacklightTimer_20s 0x6036
#define BacklightTimer_2s 0x6033
#define BacklightTimer_30s 0x6037
#define BacklightTimer_5s 0x6034
#define BacklightTimer_AlwaysOff 0x6032
#define BacklightTimer_AlwaysOn 0x6038
#define CEATA_BASE 0x38b00000
#define CEATA_Interrupt 0x2c
#define CalendarProperty_Attendees 0x36b7
#define CalendarProperty_AttendeesLabel 0x36b6
#define CalendarProperty_Calendars 0x368f
#define CalendarProperty_Date 0x36b3
#define CalendarProperty_DateLabel 0x36b2
#define CalendarProperty_DayHasAlarm 0x36e2
#define CalendarProperty_DayHasEvent 0x36e1
#define CalendarProperty_DayRows 0x3695
#define CalendarProperty_DayText 0x36de
#define CalendarProperty_Due 0x36bb
#define CalendarProperty_DueLabel 0x36ba
#define CalendarProperty_Location 0x36b1
#define CalendarProperty_LocationLabel 0x36b0
#define CalendarProperty_MonthText 0x36df
#define CalendarProperty_Notes 0x36b9
#define CalendarProperty_NotesLabel 0x36b8
#define CalendarProperty_Priority 0x36bf
#define CalendarProperty_PriorityLabel 0x36be
#define CalendarProperty_RowTime 0x36ac
#define CalendarProperty_RowTitle 0x36aa
#define CalendarProperty_Status 0x36bd
#define CalendarProperty_StatusLabel 0x36bc
#define CalendarProperty_Summary 0x36af
#define CalendarProperty_SummaryLabel 0x36ae
#define CalendarProperty_Time 0x36b5
#define CalendarProperty_TimeLabel 0x36b4
#define CalendarProperty_ToDoRows 0x369a
#define CalendarStatus_Cancelled 0x4
#define CalendarStatus_Completed 0x2
#define CalendarStatus_InProcess 0x3
#define CalendarStatus_None 0x0
#define ChapterAtom_Chapter 0x63686170
#define ChapterAtom_Header 0x68656472
#define ChapterAtom_Name 0x6e616d65
#define ChapterDataFlags_Names 0x1
#define ChapterDataFlags_Pictures 0x2
#define ChapterData_Magic 0x63687064
#define ChapterTitle_MaxLength 0x7e
#define ChapterTitle_MaxSafeLength 0xff
#define ChargerPin_Disable 0x61
#define ChargerPin_DoubleCurrent 0x60
#define ChargerPin_HighCurrent 0x5e
#define ChargerPin_Idle 0x5c
#define ChargerPin_ReportsSuspended 0x62
#define ChargerPin_Suspend 0x5f
#define ChargerState_Charging 0x6
#define ChargerState_Disabled 0x3
#define ChargerState_Full 0x4
#define ChargerState_Suspended 0x1
#define ClickerRoute_Headphones 0x2
#define ClickerRoute_Speaker 0x1
#define Clicker_Both 0x608d
#define Clicker_Headphones 0x608f
#define Clicker_Off 0x608e
#define Clicker_Speaker 0x6090
#define ClockControl1_CpuDividerEnable 0x40000000
#define ClockControl1_CpuDividerMask 0x1f
#define ClockControl1_CpuDividerShift 0x18
#define ClockRegister_Microseconds 0x3c7000b4
#define ClockRegister_PowerGate0 0x3c500048
#define Clock_MaxMilliseconds 0x418937
#define ContactFieldKind_Address 0x10
#define ContactFieldKind_Email 0x4
#define ContactFieldKind_Gap 0x1
#define ContactFieldKind_Note 0x20
#define ContactFieldKind_Phone 0x2
#define ContactFieldKind_WebPage 0x8
#define ContactFieldsProperty_Label 0x6e01
#define ContactFieldsProperty_Value 0x6e02
#define ContactNameSource_Company 0x2
#define ContactNameSource_Email 0x3
#define ContactNameSource_FullName 0x0
#define ContactNameSource_Nickname 0x1
#define ContactNameSource_Phone 0x4
#define ContactsLoader_MaxContacts 0xfa0
#define ContactsLoader_MaxValueCharacters 0x7040
#define ContactsProperty_Address 0x6d1f
#define ContactsProperty_AddressLabel 0x6d1e
#define ContactsProperty_Company 0x6d14
#define ContactsProperty_Email 0x6d1b
#define ContactsProperty_EmailLabel 0x6d1a
#define ContactsProperty_FormattedName 0x6d10
#define ContactsProperty_Nickname 0x6d11
#define ContactsProperty_Note 0x6d15
#define ContactsProperty_NoteLabel 0x6d2a
#define ContactsProperty_NoteText 0x6d2b
#define ContactsProperty_Phone 0x6d19
#define ContactsProperty_PhoneLabel 0x6d18
#define ContactsProperty_Picture 0x6d61
#define ContactsProperty_RowDetail 0x6d0f
#define ContactsProperty_Rows 0x6d0e
#define ContactsProperty_Title 0x6d13
#define ContactsProperty_WebPage 0x6d1d
#define ContactsProperty_WebPageLabel 0x6d1c
#define CoverFlowCoverState_BackToNowPlaying 0x7
#define CoverFlowCoverState_Initialized 0x1
#define CoverFlowCoverState_MoveOut 0x2
#define CoverFlowCoverState_Retarget 0x3
#define CoverFlowCoverState_ToNowPlaying 0x6
#define CoverFlowCoverState_TurnToBack 0x4
#define CoverFlowCoverState_TurnToFront 0x5
#define CpuSpeedLevel_Slowest 0x3
#define CpuSpeedRequest_Backlight 0x20
#define CpuSpeedRequest_Disk 0x2
#define CpuSpeed_FullMHz 0xc0
#define CxxVtable_prefix_bytes 0x8
#define DISPLAY_PIPE_BASE 0x38900000
#define DMA_ChannelCount 0x8
#define DMA_ChannelRegsStart 0x100
#define DMA_ChannelRegsStride 0x20
#define DMA_Controller1 0x38200000
#define DMA_Controller2 0x39900000
#define DMA_Interrupt1 0x10
#define DMA_Interrupt2 0x11
#define DRAM_BASE 0x8000000
#define DRAM_END 0xc000000
#define DRAM_UNCACHED_ALIAS 0x80000000
#define DateFormatKind_AM 0x4
#define DateFormatKind_DateTime 0x6
#define DateFormatKind_DayMonthTime 0x7
#define DateFormatKind_DayShortMonth 0xa
#define DateFormatKind_LongDate 0x8
#define DateFormatKind_MediumDate 0xe
#define DateFormatKind_MediumDateShortYear 0xf
#define DateFormatKind_Month 0x0
#define DateFormatKind_MonthDay 0x9
#define DateFormatKind_NumericDate 0xd
#define DateFormatKind_NumericMonthYear 0xb
#define DateFormatKind_PM 0x5
#define DateFormatKind_Recent 0x13
#define DateFormatKind_ShortMonth 0x1
#define DateFormatKind_ShortMonthYear 0xc
#define DateFormatKind_ShortTime 0x11
#define DateFormatKind_ShortTimeNoAmPm 0x12
#define DateFormatKind_ShortWeekday 0x3
#define DateFormatKind_Time24Seconds 0x10
#define DateFormatKind_Weekday 0x2
#define DateTime_DefaultYear 0x7d2
#define DebugMenu_DemoMode_Item 0xdad0d60
#define DebugMenu_DiskBrowser_Item 0xdad0d5e
#define DebugMenu_Memory_Item 0xdad0d5d
#define DebugMenu_Monitor_Item 0xdad0d5f
#define DebugMenu_UnitTest_Item 0xdad0d5c
#define Debug_MainMenu_Screen 0xdad0d5a
#define Debug_MainMenu_Screen_Default 0xdad0d5b
#define Debug_TestList_Screen 0xdad0d64
#define Debug_TestResult_Screen 0xdad0d66
#define Debug_UnitTest_Screen 0xdad0d61
#define Debug_UnitTest_Screen_Default 0xdad0d62
#define DigitalAudioNotification_Connected 0x1
#define DigitalAudioNotification_Disconnected 0x2
#define DiskError_Aborted 0x4e
#define DiskError_AlreadyOpen 0xe
#define DiskError_Bit0 0x4c
#define DiskError_Bit1 0x4d
#define DiskError_BusyBeforeCommand 0x58
#define DiskError_BusyTimeout 0x5a
#define DiskError_Failed 0x5b
#define DiskError_InterruptTimeout 0x1f
#define DiskError_NoDrive 0x5
#define DiskError_NoDriver 0x11
#define DiskError_NotOpen 0x7
#define DiskError_NotReady 0x59
#define DiskError_Other 0x51
#define DiskError_PastLba28 0x20
#define DiskError_Uncorrectable 0x4f
#define DiskError_UnknownKind 0x13
#define DiskError_ZeroCount 0x9
#define DiskModeProperty_Detail 0x8c82
#define DiskModeProperty_Progress 0x8ca8
#define DiskModeProperty_SyncArrows 0x8c83
#define DiskModeProperty_Title 0x8c81
#define DiskModeState_Active 0x2e
#define DiskModeState_Entering 0x2d
#define DiskModeState_Idle 0x2a
#define DiskModeState_Reloading 0x2f
#define DiskModeState_Requested 0x2b
#define DiskModeState_Waiting 0x2c
#define DiskModeSyncArrow_FrameCount 0x12
#define DiskStorageKind_ATA 0x2
#define DiskStorageKind_CEATA 0x3
#define DisplayFormat_ARGB8888 0x7
#define DisplayFormat_RGB565 0x3
#define DisplayFormat_YUV420 0x8
#define DisplayFormat_YUV420Pairs 0x9
#define DisplayGamma_Entries 0x100
#define DisplayLayerBuffers_Caller 0x3
#define DisplayLayerBuffers_One 0x0
#define DisplayLayerBuffers_Three 0x2
#define DisplayLayerBuffers_Two 0x1
#define DisplayLayerEnable_Layer0 0x40
#define DisplayLayerEnable_Layer1 0x20
#define DisplayLayerEnable_Layer2 0x10
#define DisplayLayerEnable_Layer3 0x8
#define DisplayLayerEnable_Layer4 0x4
#define DisplayLayerEnable_Video 0x80
#define DisplayLayerFormat_ARGB8888 0x3
#define DisplayLayerFormat_RGB565 0x2
#define DisplayLayerFormat_YUV420 0x0
#define DisplayLayerFormat_YUV420Pairs 0x1
#define DisplayOutput_LCD 0x0
#define DisplayOutput_TVOut 0x1
#define DisplaySurfacePlane_ARGB8888 0x5
#define DisplaySurfacePlane_Cb 0x2
#define DisplaySurfacePlane_ChromaPairs 0x1
#define DisplaySurfacePlane_Cr 0x3
#define DisplaySurfacePlane_Luma 0x0
#define DisplaySurfacePlane_RGB565 0x4
#define DisplayVideoMode_YUV420 0x100
#define DmaChannelConfig_Enable 0x1
#define EDGE_INTERRUPT_BASE 0x38e02000
#define EQ_PresetCount 0x17
#define EQ_SettingsId_First 0x64
#define EQ_SettingsId_Flat 0x6b
#define EQ_SettingsId_Last 0x79
#define EQ_SettingsId_Off 0x0
#define EqualizerNotification_Ready 0xd
#define EventLogEvent_AlbumArtCount 0x1f
#define EventLogEvent_ArtworkDatabaseSize 0x18
#define EventLogEvent_BacklightOff 0xc
#define EventLogEvent_BacklightOn 0xb
#define EventLogEvent_BeginCharging 0x14
#define EventLogEvent_BlockManagerBlocks 0x19
#define EventLogEvent_BlockSize 0x1a
#define EventLogEvent_DiskObtainAccess 0x2
#define EventLogEvent_DiskReleaseAccess 0x3
#define EventLogEvent_DiskSpinDown 0x1
#define EventLogEvent_DiskSpinUp 0x0
#define EventLogEvent_EnterDeepSleep 0x12
#define EventLogEvent_EnterDiskMode 0xe
#define EventLogEvent_EnterLightSleep 0x10
#define EventLogEvent_ExitDeepSleep 0x13
#define EventLogEvent_ExitDiskMode 0xf
#define EventLogEvent_ExitLightSleep 0x11
#define EventLogEvent_Flush 0xd
#define EventLogEvent_FreeReserveHeap 0x1c
#define EventLogEvent_HeapEndSize 0x21
#define EventLogEvent_HeapStartSize 0x20
#define EventLogEvent_MusicDatabaseSize 0x16
#define EventLogEvent_NextTrack 0x4
#define EventLogEvent_NextTrackByUser 0x5
#define EventLogEvent_PhotoCount 0x1e
#define EventLogEvent_PhotoDatabaseSize 0x17
#define EventLogEvent_PlaybackBegin 0x7
#define EventLogEvent_PlaybackPause 0x9
#define EventLogEvent_PlaybackResume 0x8
#define EventLogEvent_PlaybackStop 0xa
#define EventLogEvent_PreviousTrackByUser 0x6
#define EventLogEvent_RequestedReserveHeap 0x1b
#define EventLogEvent_SongCount 0x1d
#define EventLogEvent_StopCharging 0x15
#define EventManager_EventCount 0x64
#define EventMessage_KeyDown 0x6b44776e
#define EventMessage_KeyLongPressAndHold 0x6b512648
#define EventMessage_KeyPressAndHold 0x6b502648
#define EventMessage_KeyRepeat 0x6b417574
#define EventMessage_KeyUp 0x6b557020
#define EventMessage_SendEvent 0x4d736753
#define EventMessage_Timer 0x74696d65
#define EventMessage_Wheel 0x5765656c
#define EventPayload_Timer 0xd00
#define EventTimer_Expired 0x65787069
#define EventTimer_Running 0x72756e20
#define EventTimer_Stopped 0x73746f70
#define Event_ModelChange 0x13
#define Event_Notification 0x16
#define Event_Timer 0xf
#define FT_OpenFlag_Driver 0x8
#define FT_OpenFlag_Memory 0x1
#define FT_OpenFlag_Params 0x10
#define FT_OpenFlag_Pathname 0x4
#define FT_OpenFlag_Stream 0x2
#define Fat_DescriptorCount 0x40
#define Fat_DriveCount 0x4
#define Fat_SectorBufferCount 0x100
#define Fat_TaskContextCount 0x8
#define FileError_EndOfFile 0xffffffd9
#define FileError_NotFound 0xffffffd5
#define FileFork_Data 0x64617461
#define FileHandle_DefaultBufferBytes 0x400
#define FileHandle_DefaultBufferCount 0x1
#define FileOpenMode_Read 0x1
#define FileOpenMode_Write 0x2
#define FileSeek_Current 0x1
#define FileSeek_End 0x2
#define FileSeek_Start 0x0
#define FileStatus_AccessDenied 0x36
#define FileStatus_BadHandle 0x4
#define FileStatus_BadRequestType 0x21
#define FileStatus_EndOfFile 0x5
#define FileStatus_ListTruncated 0x14
#define FileStatus_NoSlot 0x19
#define FileStatus_NotFound 0x7
#define FileStatus_NotPermitted 0x15
#define FileStatus_Ok 0x0
#define FileStatus_OpenForRead 0x9
#define FileStatus_OpenForWrite 0xa
#define FileStatus_TooManyOpenFiles 0x34
#define FileStatus_VolumeUnavailable 0x2
#define FileVolume_BuiltIn 0x4
#define FileVolume_Disk 0x0
#define FixedPoolChunk_AllocationBytes 0x24
#define FixedPoolChunk_Magic 0x4669784c
#define FixedPool_Magic 0x46697841
#define FontStyle_Bold 0x1
#define FontStyle_Italic 0x2
#define Font_GlyphSetCapacity 0xffff
#define GLShaderFlags_Kept 0x1
#define GLShaderFlags_Registered 0x2
#define GLShaderKind_CoverSpans 0x4
#define GLShaderKind_CoverTile 0x3
#define GLShaderKind_DrawTile 0x5
#define GLShaderKind_Line 0x2
#define GLShaderKind_Point 0x1
#define GLShaderKind_Vertex 0x6
#define GL_ArrayBuffer 0x8892
#define GL_ColorBufferBit 0x4000
#define GL_DepthBufferBit 0x100
#define GL_Fixed 0x140c
#define GL_ProjectionMatrix 0xba7
#define GL_Quads 0x7
#define GL_Viewport 0xba2
#define GameAPIModule_NameBytes 0x20
#define GameAPIModule_Tail 0x13061973
#define GameAPI_AsyncFileIO_Count 0x11
#define GameAPI_AsyncFileIO_Id0 0x60f01200
#define GameAPI_AsyncFileIO_Id1 0xa7c30511
#define GameAPI_AsyncFileIO_Id2 0x4e312551
#define GameAPI_AsyncFileIO_Id3 0x9a98aa17
#define GameAPI_Audio_Count 0x36
#define GameAPI_Audio_Id0 0xbf88e153
#define GameAPI_Audio_Id1 0xd5a3310a
#define GameAPI_Audio_Id2 0x30e865ac
#define GameAPI_Audio_Id3 0xbe00bab9
#define GameAPI_DebugUtil_Count 0x5
#define GameAPI_DebugUtil_Id0 0xeec53825
#define GameAPI_DebugUtil_Id1 0x1fc24a39
#define GameAPI_DebugUtil_Id2 0x5c05a410
#define GameAPI_DebugUtil_Id3 0x5cedfb4f
#define GameAPI_InputEvents_Count 0x2
#define GameAPI_InputEvents_Id0 0xd05733c7
#define GameAPI_InputEvents_Id1 0xbd747148
#define GameAPI_InputEvents_Id2 0xe578f302
#define GameAPI_InputEvents_Id3 0xe6e13744
#define GameAPI_MemoryAlloc_Count 0x3
#define GameAPI_MemoryAlloc_Id0 0xe3d00bdb
#define GameAPI_MemoryAlloc_Id1 0x115445bf
#define GameAPI_MemoryAlloc_Id2 0x9bf892bb
#define GameAPI_MemoryAlloc_Id3 0x9be6a996
#define GameAPI_Metadata_Count 0xa9
#define GameAPI_Metadata_Id0 0x3b6ee1e
#define GameAPI_Metadata_Id1 0x1b4d1309
#define GameAPI_Metadata_Id2 0xcac3a877
#define GameAPI_Metadata_Id3 0x7bfa9832
#define GameAPI_MiscTBD_Count 0xd
#define GameAPI_MiscTBD_Id0 0x155ee219
#define GameAPI_MiscTBD_Id1 0x93d0dcbc
#define GameAPI_MiscTBD_Id2 0xd74289cf
#define GameAPI_MiscTBD_Id3 0x221c280b
#define GameAPI_ModuleRegistryBytes 0xa84
#define GameAPI_OpenGLES_Count 0xaa
#define GameAPI_OpenGLES_Id0 0x16c6ae7d
#define GameAPI_OpenGLES_Id1 0x1a0305da
#define GameAPI_OpenGLES_Id2 0xc768a66c
#define GameAPI_OpenGLES_Id3 0xb49cfc81
#define GameAPI_Settings_Count 0x1
#define GameAPI_Settings_Id0 0x991af58f
#define GameAPI_Settings_Id1 0x1ca24585
#define GameAPI_Settings_Id2 0x70bf1e30
#define GameAPI_Settings_Id3 0x950e59f4
#define GameAPI_SoundEffect_Count 0x2a
#define GameAPI_SoundEffect_Id0 0xdb7071da
#define GameAPI_SoundEffect_Id1 0x14ce0c2b
#define GameAPI_SoundEffect_Id2 0x43bdda3b
#define GameAPI_SoundEffect_Id3 0x8df78cf7
#define GameAPI_Users_Count 0xa
#define GameAPI_Users_Id0 0x512e6d21
#define GameAPI_Users_Id1 0x78aae6d4
#define GameAPI_Users_Id2 0xc413a6df
#define GameAPI_Users_Id3 0xaf8cccef
#define GameArtworkFlag_BuiltIn 0x4
#define GameArtwork_FormatId 0x425
#define GameArtwork_HeaderBytes 0x10
#define GameArtwork_Selector 0x2718
#define GameAudio_GainMax 0x7fff
#define GameAudio_SpeedMax 0x7d0
#define GameAudio_SpeedMin 0x1f4
#define GameAudio_VolumeMax 0xff
#define GameBacklight_DimmedLevel 0x14
#define GameBacklight_LevelMax 0x64
#define GameButtonEvent_Press 0x2
#define GameButtonEvent_Release 0x1
#define GameButton_Center 0x2
#define GameButton_Menu 0x1
#define GameButton_Next 0x3
#define GameButton_Play 0x5
#define GameButton_Previous 0x4
#define GameDirectoryStatus_Last 0x1
#define GameDirectoryStatus_More 0x0
#define GameDirectory_Package 0x0
#define GameDirectory_SharedData 0x3
#define GameDirectory_Stats 0x2
#define GameDirectory_UserData 0x1
#define GameFileRequest_Close 0x2
#define GameFileRequest_Complete 0x64
#define GameFileRequest_Delete 0x8
#define GameFileRequest_ListDirectory 0xa
#define GameFileRequest_Open 0x1
#define GameFileRequest_Read 0x3
#define GameFileRequest_ReadFile 0x6
#define GameFileRequest_Rename 0x9
#define GameFileRequest_Seek 0x5
#define GameFileRequest_Write 0x4
#define GameFileRequest_WriteFile 0x7
#define GameFrameState_Done 0x6
#define GameFrameState_Running 0x0
#define GameFrameState_ShutDown 0x5
#define GameFrameState_ShuttingDown 0x4
#define GameImageEntry_Frame 0x4
#define GameImageEntry_Init 0x0
#define GameImageEntry_Shutdown 0x1
#define GameImagePixelFormat_RGB565 0x0
#define GameImagePixelFormat_RGB565ByteSwapped 0x1
#define GameImage_LoadAddress 0x18000000
#define GameImage_Magic 0x70706165
#define GameImage_MaxBytes 0x100000
#define GameImage_MaxEntries 0x5
#define GameImage_MaxVersion 0x10001000
#define GameImport_Tail 0x29061968
#define GameMediaKind_Audiobook 0x8
#define GameMediaKind_ITunesU 0x200000
#define GameMediaKind_Kind100 0x40
#define GameMediaKind_Movie 0x2
#define GameMediaKind_Music 0x1
#define GameMediaKind_MusicVideo 0x10
#define GameMediaKind_Podcast 0x4
#define GameMediaKind_Rental 0x80
#define GameMediaKind_TVShow 0x20
#define GamePlaybackOrder_Albums 0x2
#define GamePlaybackOrder_Off 0x0
#define GamePlaybackOrder_Songs 0x1
#define GamePlaybackState_Paused 0x2
#define GamePlaybackState_Playing 0x1
#define GamePlaybackState_Stopped 0x0
#define GameRepeatMode_All 0x2
#define GameRepeatMode_Off 0x0
#define GameRepeatMode_One 0x1
#define GameRuntimeStatus_Aborted 0x8
#define GameRuntimeStatus_Ended 0x3
#define GameRuntimeStatus_Flag28 0x5
#define GameRuntimeStatus_Flag29 0x6
#define GameRuntimeStatus_Flag2A 0x4
#define GameRuntimeStatus_Loading 0x1
#define GameRuntimeStatus_Running 0x2
#define GameRuntimeStatus_Stop3 0x7
#define GameSaveStatus_BadOffset 0x6
#define GameSaveStatus_BadSlot 0x8
#define GameSaveStatus_EndOfData 0x5
#define GameSaveStatus_TooLarge 0x19
#define GameSave_MaxBytes 0x19000
#define GameSave_MaxSlots 0x4
#define GameSettingsStatus_BufferTooSmall 0xffffffd0
#define GameSettingsStatus_NoMapping 0xffffffd2
#define GameSettingsStatus_NoPreference 0xffffffd1
#define GameSettingsStatus_NullBuffer 0xffffffcf
#define GameSettingsStatus_UnknownName 0xffffffce
#define GameSettings_Count 0x3
#define GameSoundFlags_QueueTone 0x2
#define GameSoundState_Paused 0x2
#define GameSoundState_Playing 0x1
#define GameSoundState_Stopped 0x3
#define GameSound_PanMax 0x7fff
#define GameSound_SampleRateMax 0xbb80
#define GameSound_SampleRateMin 0x1f40
#define GameSound_SpeedMax 0x7d0
#define GameSound_SpeedMin 0x1f4
#define GameSound_VolumeMax 0x7fff
#define GameStorage_BuiltIn 0x1
#define GameStorage_Disk 0x0
#define GameSurfaceColorMode_RGB565 0x5
#define GameSurface_Draw 0x3059
#define GameSurface_Read 0x305a
#define GameSystem_BatteryLevelMax 0x16
#define GameUser_NameBytes 0x40
#define GamesPlatform_Classic 0x3
#define GamesPlatform_IPodVideo 0x1
#define GamesPlatform_Nano3G 0x2
#define GamesProperty_Artwork 0x6610
#define GamesProperty_CountText 0x6613
#define GamesProperty_Name 0x6604
#define GamesProperty_PlayedText 0x6614
#define GamesProperty_SelectedName 0x6612
#define GlyphStrikeKind_Append 0x1
#define GlyphStrikeKind_Normal 0x0
#define GlyphStrikeKind_Permanent 0x3
#define GlyphStrikeKind_Transient 0x2
#define GpioFunction_Input 0x0
#define GpioFunction_OutputHigh 0xf
#define GpioFunction_OutputLow 0xe
#define GpioGroup0_Interrupt 0x21
#define GpioGroup3_Interrupt 0x3
#define GpioGroup4_Interrupt 0x2
#define GpioGroup5_Interrupt 0x1
#define GpioGroup6_Interrupt 0x0
#define GpioInterrupt_FirstBit 0x18
#define GpioPin_AtaReset 0x52
#define GpioPin_CodecReset 0x1b
#define GpioPin_DiskKind 0x59
#define GpioPin_HeadsetMicrophone 0x77
#define GpioPin_HeadsetRemote 0x76
#define GpioPin_None 0xc8
#define GpioPin_Piezo 0x6
#define GpioPin_Piezo2 0x7
#define GpioPin_PmuInterrupt 0x7b
#define GpioPin_UsbLineSelect0 0x5b
#define GpioPin_UsbLineSelect1 0x5a
#define GpioPin_VideoOut 0x54
#define GraphicsDrawMode_Blend 0x22
#define GraphicsDrawMode_Copy 0x0
#define GraphicsDrawMode_FadedText 0x23
#define GraphicsDrawMode_Text 0x21
#define H264Decoder_Interrupt 0x23
#define H264_BASE 0x39800000
#define HardwareChange_Accessory 0x18
#define HardwareChange_AdapterOff 0x100
#define HardwareChange_AdapterOn 0x80
#define HardwareChange_BatteryLow 0x2
#define HardwareChange_ClockAlarm 0x4
#define HardwareChange_Hold 0x200
#define HardwareChange_PowerButton 0x800
#define HardwareChange_SystemVoltageLow 0x1
#define HardwareChange_UsbPowerOff 0x40
#define HardwareChange_UsbPowerOn 0x20
#define HardwareEventIndex_AlarmDue 0x7
#define HardwareEventIndex_ChargeBlocked 0xf
#define HardwareEventIndex_ClockSetByHost 0x8
#define HardwareEventIndex_DiskGranted 0xa
#define HardwareEventIndex_DiskModeRequest 0x9
#define HardwareEventIndex_ExternalPower 0x4
#define HardwareEventIndex_Headphones 0x6
#define HardwareEventIndex_Hold 0x0
#define HardwareEventIndex_UsbPower 0x3
#define HardwareSource_AlarmDue 0x7
#define HardwareSource_ClockSetByHost 0x11
#define HardwareSource_DiskGranted 0x9
#define HardwareSource_DiskModeRequest 0x8
#define HardwareSource_ExternalPowerChanged 0x1
#define HardwareSource_HeadphonesChanged 0xd
#define HardwareSource_HoldChanged 0x6
#define HardwareSource_UsbPowerChanged 0x5
#define HeadphoneJack_GpioPin 0x56
#define HeapBlockFlag_Free 0x1
#define HeapBlockFlag_PreviousFree 0x2
#define HeapBlock_SizeMask 0x3ffffffc
#define HeapBuffer_Magic 0x4d656d48
#define HeapTag_CharacterSet 0x31
#define HeapTag_GlyphCache 0x2d
#define HeapTag_GlyphIndexSet 0x32
#define Hfs_PlusSignature 0x482b
#define HibernateHeader_Magic 0x68696265
#define I2C0_Interrupt 0x15
#define I2C_ByteDone 0x100
#define I2C_ControlAck 0x80
#define I2C_ControlContinue 0x10
#define I2C_ControlInterrupts 0x3f00
#define I2C_StatusBusy 0x20
#define I2C_StatusMasterReceive 0x80
#define I2C_StatusMasterTransmit 0xc0
#define I2C_StatusNack 0x1
#define I2C_StatusStart 0x30
#define I2C_TransferDone 0x2100
#define IAPEqualizerCommand_Ack 0x0
#define IAPEqualizerCommand_CurrentPreset 0x2
#define IAPEqualizerCommand_GetCurrentPreset 0x1
#define IAPEqualizerCommand_GetPresetCount 0x4
#define IAPEqualizerCommand_GetPresetName 0x6
#define IAPEqualizerCommand_PresetCount 0x5
#define IAPEqualizerCommand_PresetName 0x7
#define IAPEqualizerCommand_SetCurrentPreset 0x3
#define IAPFeatureFile_RadioTag 0x1
#define IAPHardwareTestCommand_Ack 0x0
#define IAPHardwareTestCommand_BatteryMillivolts 0xe
#define IAPHardwareTestCommand_GetBatteryMillivolts 0xd
#define IAPHardwareTestCommand_GetText 0x8
#define IAPHardwareTestCommand_PlayTone 0xa
#define IAPHardwareTestCommand_PostKey 0x6
#define IAPHardwareTestCommand_Reset 0x7
#define IAPHardwareTestCommand_SetAnalogPlayback 0x2
#define IAPHardwareTestCommand_SetBacklight 0xc
#define IAPHardwareTestCommand_SetDiskReader 0x5
#define IAPHardwareTestCommand_SetUSBRole 0x1
#define IAPHardwareTestCommand_Sleep 0xb
#define IAPHardwareTestCommand_Text 0x9
#define IAPIncomingMessage_Data 0x501
#define IAPIncomingMessage_Packet 0x500
#define IAPIncoming_QueueFull 0x21
#define IAPIncoming_QueueSlots 0x1e
#define IAPLingoEvent_Attached 0x4
#define IAPLingoEvent_Authentication 0x40
#define IAPLingoEvent_Detached 0x8
#define IAPLingoEvent_PlayState 0x1
#define IAPLingoEvent_Timer 0x20
#define IAPLingoId_DigitalAudio 0xa
#define IAPLingoId_DisplayRemote 0x3
#define IAPLingoId_Equalizer 0x8
#define IAPLingoId_ExtendedInterface 0x4
#define IAPLingoId_General 0x0
#define IAPLingoId_HardwareTest 0xb
#define IAPLingoId_Microphone 0x1
#define IAPLingoId_SimpleRemote 0x2
#define IAPLingoId_Sports 0x9
#define IAPLingoId_Storage 0xc
#define IAPLingoId_Transmitter 0x5
#define IAPLingoId_Tuner 0x7
#define IAPLingoId_USBHost 0x6
#define IAPManagerMode_PowerOn 0x4
#define IAPManagerMode_Sleep 0x3
#define IAPSimpleRemoteCommand_AudioButtons 0x4
#define IAPSimpleRemoteCommand_ContextButtons 0x0
#define IAPSimpleRemoteCommand_ImageButtons 0x2
#define IAPSimpleRemoteCommand_VideoButtons 0x3
#define IAPStorageCommand_Ack 0x0
#define IAPStorageCommand_Capabilities 0x2
#define IAPStorageCommand_CloseFile 0x8
#define IAPStorageCommand_FileHandle 0x4
#define IAPStorageCommand_FreeSpace 0x11
#define IAPStorageCommand_GetCapabilities 0x1
#define IAPStorageCommand_GetFreeSpace 0x10
#define IAPStorageCommand_OpenFeatureFile 0x12
#define IAPStorageCommand_OpenFile 0x3
#define IAPStorageCommand_WriteFile 0x7
#define IAPStorage_MaxWriteBytes 0x1f4
#define IAPStorage_MinFreeBytes 0x258000
#define IRAM0_END 0x22020000
#define IRAM_BASE 0x22000000
#define IRAM_END 0x22040000
#define IRAM_IMAGE_END 0x2200af98
#define IRQ_STACK_TOP 0x8b3b1b0
#define ITunesDBGlyphField_Album 0x3
#define ITunesDBGlyphField_Artist 0x1
#define ITunesDBGlyphField_Comment 0x8
#define ITunesDBGlyphField_Genre 0x5
#define ITunesDBGlyphField_Grouping 0x4
#define ITunesDBGlyphField_Kind 0x6
#define ITunesDBGlyphField_Title 0x0
#define ITunesDBString_Utf16 0x1
#define ITunesDBString_Utf8 0x2
#define ITunesDBTrackList_Magic 0x746c686d
#define ITunesDB_FormatError 0xffffff30
#define InputEvent_ButtonDoubleClick 0xa
#define InputEvent_ButtonDoubleClickAndHold 0xb
#define InputEvent_ButtonDown 0x6
#define InputEvent_ButtonLongPressAndHold 0x9
#define InputEvent_ButtonPressAndHold 0x8
#define InputEvent_ButtonTripleClick 0xc
#define InputEvent_ButtonUp 0xd
#define InputEvent_Wheel 0x15
#define InstanceStyle_FromPane 0x18
#define InstanceStyle_FromPaneClear130 0x1a
#define InstanceStyle_FromPaneClear140 0x19
#define InstanceStyle_InPlace 0x0
#define InstanceStyle_InPlaceAfterSlides 0x1
#define InstanceStyle_ListSlide 0x1c
#define InstanceStyle_SlideRight 0x8
#define InstanceStyle_SlideRightLayer2 0x13
#define InstanceStyle_StatusBarFromAbove 0x5
#define InstanceStyle_StillLayer1 0xd
#define InstanceStyle_StillLayer2 0xc
#define Interface_AppDataService 0x2480
#define Interface_List 0x1700
#define Interface_Model 0x5
#define Interface_Note 0x4a80
#define Interface_OptionBar 0x9080
#define Interface_ResourceService 0x6
#define Interface_Template 0x3b80
#define Interface_TextView 0x1580
#define KernelResource_CpuSpeed 0x16
#define KernelResource_I2C0 0x5
#define KernelResource_PMU 0x11
#define KernelResult_AlreadySignalled 0xe
#define KernelResult_BadCount 0x8
#define KernelResult_BadTimer 0x4
#define KernelResult_Nested 0xa
#define KernelResult_NoEqualTask 0xd
#define KernelResult_OK 0x0
#define KernelResult_QueueEmpty 0x7
#define KernelResult_QueueFull 0x6
#define KernelResult_ResourceOwned 0x9
#define KernelResult_SemaphoreBusy 0x1
#define KernelResult_TaskNotInactive 0xc
#define KernelResult_TaskZero 0xb
#define KernelResult_Timeout 0x5
#define KernelResult_TimerNotRunning 0x3
#define KernelSemaphore_HeadphoneJack 0x7
#define KernelSemaphore_MikeyAttention 0x3f
#define KernelSemaphore_MikeyPlugChange 0x40
#define KernelSemaphore_MikeyRetry 0x41
#define KernelTaskStatus_Blocked 0x10
#define KernelTaskStatus_Delayed 0x4
#define KernelTaskStatus_Inactive 0x100
#define KernelTaskStatus_Suspended 0x1
#define KernelTaskStatus_WaitMessage 0x20
#define KernelTaskStatus_WaitQueue 0x80
#define KernelTaskStatus_WaitResource 0x8
#define KernelTaskStatus_WaitSemaphore 0x40
#define KernelTimerKind_Delay 0x0
#define KernelTimerKind_MailboxWait 0x5
#define KernelTimerKind_QueueWait 0x3
#define KernelTimerKind_ResourceWait 0x4
#define KernelTimerKind_SemaphoreWait 0x1
#define KernelTimerKind_SignalSemaphore 0x6
#define Kernel_StackPaintWord 0x5da35da3
#define Kernel_timer_count 0x10
#define LCD_BASE 0x38300000
#define LanguageBankImages_bytes 0xcc8f0
#define LanguageResource_TimeFormat24 0xa9
#define LayoutKind_Clock 0x7
#define LayoutKind_CoverFlow 0x2
#define LayoutKind_FullScreen 0x8
#define LayoutKind_List 0x5
#define LayoutKind_Menu 0x3
#define LayoutKind_MenuPane 0x6
#define LayoutKind_NowPlaying 0x1
#define LayoutKind_Page 0x9
#define LayoutKind_SplitList 0x4
#define LayoutKind_System 0xa
#define LcdDcs_Columns 0x2a
#define LcdDcs_PictureOff 0x28
#define LcdDcs_PictureOn 0x29
#define LcdDcs_PixelFormat 0x3a
#define LcdDcs_Pixels 0x2c
#define LcdDcs_Rows 0x2b
#define LcdDcs_SleepIn 0x10
#define LcdDcs_SleepOut 0x11
#define LcdDcs_SyncOutputOn 0x35
#define LcdPanelMode_Idle 0xb
#define LcdPanelMode_Normal 0x3d
#define LcdPanelReg_IdleMode 0xb
#define LcdPanelReg_Pixels 0x202
#define LcdPanelReg_StartX 0x200
#define LcdPanelReg_StartY 0x201
#define LcdPanelReg_WindowFirst 0x210
#define LcdResetGpio 0x36
#define LcdSyncGpio 0x37
#define LcdTypeGpio0 0x34
#define LcdTypeGpio1 0x35
#define LibraryBrowserOwnership_Borrowed 0x3
#define LibraryBrowserOwnership_Child 0x2
#define LibraryBrowserOwnership_Main 0x0
#define LibraryBrowserOwnership_Secondary 0x1
#define LibraryGrouping_Albums 0x5
#define LibraryGrouping_Artists 0x4
#define LibraryGrouping_Compilations 0xa
#define LibraryGrouping_Composers 0x7
#define LibraryGrouping_Genres 0x6
#define LibraryGrouping_Podcasts 0x2
#define LibraryGrouping_Songs 0x1
#define LibrarySort_Album 0x3
#define LibrarySort_Artist 0x2
#define LibrarySort_Composer 0x5
#define LibrarySort_Genre 0x4
#define LibrarySort_Title 0x1
#define LineBreakAction_Allowed 0x2
#define LineBreakAction_Always 0x1
#define LineBreakAction_None 0x0
#define ListViewOptions_EmptyRows 0x10000
#define ListViewOptions_SpreadRest 0x20000
#define ListViewOptions_Stripes 0x40000
#define ListViewOptions_Wrap 0x1
#define LoadProgressStage_Artwork 0x2
#define LoadProgressStage_FontGlyphs 0x6
#define LoadProgressStage_ITunesDB 0x3
#define LoadProgressStage_Photos 0x1
#define LoadProgressStage_PostImport 0x4
#define LoadProgressStage_Prepare 0x0
#define LoadProgressStage_ScreenGlyphs 0x5
#define LocaleDateTimeResource_Id 0x80
#define Lock_bytes 0x8
#define MMIO_BASE 0x38000000
#define MMU_TRANSLATION_TABLE 0x2200c000
#define MMU_UNMAPPED_ADDRESS 0x10000000
#define MP3Parser_FirstBlockBytes 0x10000
#define MP3Parser_HeaderMask 0xfffe0c00
#define MP3Parser_ID3Tag 0x49443300
#define MP3Parser_SyncScanBytes 0x1000
#define MP3SeekTable_None 0x2
#define MP3SeekTable_VBRI 0x1
#define MP3SeekTable_Xing 0x0
#define MP4Parser_FirstAACBlockBytes 0x10000
#define MP4Parser_MaxSamplesPerBlock 0x600
#define MP4_AACFramesPerRead 0x400
#define MP4_ALACFramesPerRead 0x1000
#define MP4_ChunkOffsetWindow 0x4000
#define MP4_HEAACFramesPerRead 0x800
#define MP4_SampleSizeWindow 0x8000
#define MP4_SampleToChunkWindow 0x8000
#define MP4_TimeToSampleWindow 0x8000
#define MainMenuSettings_row_count 0x22
#define MarqueeTextView_MaxLines 0x5
#define MeCCADecoder_HEAACDelay 0x3c2
#define MeCCADecoder_MP3Delay 0x211
#define MeCCA_FrameWaitTicks 0x1f4
#define MediaArtworkAlbumSource_SlotCount 0x4
#define MediaBlockTrailer_ChunkCount 0x8
#define MediaBlockTrailer_FirstDescriptor 0x1c
#define MediaBlockTrailer_LengthMs 0x10
#define MediaBlockTrailer_StartMs 0xc
#define MediaBlockTrailer_ZeroWord 0x4
#define MediaEngine_ConfigYAddress 0xfd80
#define MediaEngine_IdMagic 0x4e7309
#define MediaEngine_Interrupt 0x12
#define MediaEngine_PrimeCellPart 0x902
#define MediaEngine_ProgramLaneBytes 0x4000
#define MediaEngine_ProgramLanes 0x4
#define MediaEngine_StatusFrameDone 0x4
#define MediaEngine_StatusYAddress 0xfd94
#define MediaEntryFlags_Group 0x100
#define MediaEntryFlags_HasVideo 0x1000
#define MediaField_Album 0x2
#define MediaField_Artist 0x4
#define MediaField_Compilation 0x80000000
#define MediaField_Composer 0x4000000
#define MediaField_DateAdded 0x2000000
#define MediaField_DiscNumber 0x100000000
#define MediaField_DisplayArtist 0x8000000
#define MediaField_EntryId 0x8000
#define MediaField_Genre 0x40
#define MediaField_RecordId 0x4000
#define MediaField_ShuffleRank 0x1000
#define MediaField_Title 0x1
#define MediaField_TrackNumber 0x200
#define MediaField_Year 0x20
#define MediaFileRead_BigEndian 0x1
#define MediaFileRead_Native 0x0
#define MediaFileRead_Raw 0x2
#define MediaKind_Audiobook 0x8
#define MediaKind_ITunesU 0x200000
#define MediaKind_Movie 0x2
#define MediaKind_Music 0x1
#define MediaKind_MusicVideo 0x20
#define MediaKind_Podcast 0x4
#define MediaKind_Rental 0x8000
#define MediaKind_TVShow 0x40
#define MediaListCategory_Albums 0x3
#define MediaListCategory_Artists 0x5
#define MediaListCategory_AudiobookChapters 0xa
#define MediaListCategory_Audiobooks 0x9
#define MediaListCategory_Composers 0x4
#define MediaListCategory_Episodes 0xc
#define MediaListCategory_Genius 0x16
#define MediaListCategory_GeniusMixes 0x17
#define MediaListCategory_Genres 0x6
#define MediaListCategory_Movies 0xf
#define MediaListCategory_MusicVideos 0x2
#define MediaListCategory_NestedPlaylists 0x8
#define MediaListCategory_NestedVideoPlaylists 0x11
#define MediaListCategory_PlaylistChooser 0x14
#define MediaListCategory_Playlists 0x7
#define MediaListCategory_Podcasts 0xd
#define MediaListCategory_Rentals 0x15
#define MediaListCategory_Songs 0x1
#define MediaListCategory_TVSeasons 0x10
#define MediaListCategory_TVShows 0xb
#define MediaListCategory_VideoPlaylists 0x12
#define MediaListCategory_iTunesU 0xe
#define MediaListFlags_ShuffleAlbums 0x2
#define MediaListFlags_ShuffleOrderBuilt 0x4
#define MediaListFlags_Shuffled 0x1
#define MediaListFlags_Unlisted 0x80
#define MediaListKindFlags_GeniusMix 0x40
#define MediaListKindFlags_ITunesU 0x20
#define MediaListKindFlags_Podcasts 0x10
#define MediaListKindFlags_Smart 0x1
#define MediaListOrderFlags_Restricted 0x40
#define MediaListOrderFlags_Reversed 0x4
#define MediaOrderMode_Album 0x6
#define MediaOrderMode_Artist 0x7
#define MediaOrderMode_Composer 0x18
#define MediaOrderMode_Database 0x1
#define MediaOrderMode_DateAdded 0x16
#define MediaOrderMode_Genre 0x9
#define MediaOrderMode_LastCached 0x30
#define MediaOrderMode_Playback 0x33
#define MediaOrderMode_RecordId 0x3
#define MediaOrderMode_Shuffle 0x2
#define MediaOrderMode_Title 0x5
#define MediaOrderMode_Year 0xf
#define MediaOrderSelector_Album 0x3
#define MediaOrderSelector_Artist 0x1
#define MediaOrderSelector_Composer 0x2
#define MediaOrderSelector_Database 0x5
#define MediaOrderSelector_Genre 0x0
#define MediaOrderSelector_Title 0x4
#define MediaParserFactory_NoParser 0x1
#define MediaParserResult_Ended 0x1
#define MediaParserResult_Failed 0x3
#define MediaParserResult_Ok 0x0
#define MediaParserResult_Stopped 0x2
#define MediaParserType_AIFF 0x1
#define MediaParserType_Audible 0x5
#define MediaParserType_MP3 0x0
#define MediaParserType_MP4 0x2
#define MediaParserType_PCM 0x4
#define MediaParserType_WAV 0x3
#define MediaPlaybackEvent_PlayedOut 0x3
#define MediaPlaybackEvent_ReadPassFilled 0x4
#define MediaPlaybackEvent_StreamDrained 0x1
#define MediaPlaybackEvent_StreamEnd 0x0
#define MediaPlaybackEvent_StreamFailed 0x2
#define MediaPlaybackEvent_VolumeWarning 0x5
#define MediaPlayerEvent_ArtworkChanged 0x8000d
#define MediaPlayerEvent_ChapterChanged 0x8000b
#define MediaPlayerEvent_ItemChanged 0x80009
#define MediaPlayerEvent_OrderIndexChanged 0x8000a
#define MediaPlayerEvent_PlayStateChanged 0x8000c
#define MediaPlayerEvent_PlaybackOrderChanged 0x8000f
#define MediaPlayerEvent_PositionChanged 0x80008
#define MediaPlayerEvent_RepeatModeChanged 0x80010
#define MediaPlayerRepeat_All 0x2
#define MediaPlayerRepeat_Off 0x0
#define MediaPlayerRepeat_One 0x1
#define MediaPlayerRepeat_Preference 0x3
#define MediaRecordFlags15_Compilation 0x2
#define MediaRecordFlags1C_Deleted 0x4000
#define MediaRecordFlags1C_HasArtwork 0x40
#define MediaRecordFlags1C_HasChapterArtwork 0x800
#define MediaRecordFlags1C_MhitByte103 0x400
#define MediaRecordFlags8F_HasLyrics 0x10
#define MediaRecordFlags8F_PlaceholderAlbum 0x80
#define MediaRecordFlags8F_Played 0x8
#define MediaRecordFlags8F_Podcast 0x1
#define MediaRecordFlags8F_RemembersPosition 0x4
#define MediaRecordFlags8F_Unplayable 0x40
#define MediaRecordFlags8F_Video 0x20
#define MediaRecordPath_MaxChars 0x23
#define MediaRepeat_All 0x1
#define MediaRepeat_One 0x2
#define MediaStreamOpen_Failed 0x1
#define MediaStreamOpen_Opened 0x0
#define MediaStreamOpen_Partial 0x2
#define MediaStreamTable_SlotCount 0x20
#define MediaStream_BlockBytes 0x80000
#define MediaStream_SeekEndMarginMs 0x1388
#define MediaStream_StopRequested 0x1
#define MediaTrackCodec_AAC 0x0
#define MediaTrackCodec_AIFF 0x4
#define MediaTrackCodec_ALAC 0x3
#define MediaTrackCodec_Audible 0x5
#define MediaTrackCodec_H264 0x9
#define MediaTrackCodec_HEAAC 0x7
#define MediaTrackCodec_MP3 0x1
#define MediaTrackCodec_MPEG4Video 0x8
#define MediaTrackCodec_None 0xff
#define MediaTrackCodec_PCM 0x6
#define MediaTrackCodec_WAV 0x2
#define MediaTrackKind_Audio 0x0
#define MediaTrackKind_Video 0x1
#define MediaTrackState_Counted 0x5
#define MediaTrackState_Started 0x3
#define MediaTrackState_StartedLoaded 0x4
#define MediaTrackState_Stopped 0x6
#define MenuRowStyle_Artwork 0xd
#define MenuRowStyle_ArtworkSubmenu 0xe
#define MenuRowStyle_Check 0x3
#define MenuRowStyle_CheckIndented 0x4
#define MenuRowStyle_Icon 0x11
#define MenuRowStyle_IconSubmenu 0x12
#define MenuRowStyle_IconTitle 0xf
#define MenuRowStyle_IconTitleSubmenu 0x10
#define MenuRowStyle_InlineValue 0xc
#define MenuRowStyle_ModelLayout 0x1
#define MenuRowStyle_Refresh 0x13
#define MenuRowStyle_Submenu 0x5
#define MenuRowStyle_TallSubmenu 0x14
#define MenuRowStyle_Text 0x2
#define MenuRowStyle_TwoLine 0x6
#define MenuRowStyle_TwoLineSubmenu 0x7
#define MicrophoneInput_Dock 0x1
#define MicrophoneInput_Headset 0x0
#define MikeyRegister_Buttons 0x5
#define MikeyRegister_Control 0x0
#define MikeyRegister_Identification 0x4
#define MikeyRegister_InterruptMask 0x3
#define MikeyRegister_InterruptStatus 0x6
#define Mikey_I2CAddress 0x39
#define Mpeg4Decoder_Interrupt 0x2d
#define MusicMenuSettings_row_count 0xd
#define MusicVideoArtwork_Selector 0x2714
#define Mutex_bytes 0x1c
#define NavigatorPopFlags_Standard 0x10
#define NoteLinkFlags_FullScreen 0x40
#define NoteLinkFlags_Highlighted 0x10
#define NoteLinkFlags_NowPlaying 0x20
#define NoteLinkFlags_PopAll 0x100
#define NoteLinkFlags_PushHistory 0x80
#define NoteLinkFlags_Selectable 0x1
#define NoteLinkFlags_TypeMask 0x6
#define NoteLinkFlags_TypeShift 0x1
#define NoteLinkFlags_Visible 0x8
#define NoteLinkType_Music 0x2
#define NoteLinkType_Note 0x1
#define NoteLinkType_Video 0x3
#define Note_MaxFileBytes 0x1000
#define NotesLoader_MaxNotes 0x3e8
#define NotesProperty_Name 0x41a1
#define NotesProperty_Text 0x4190
#define NotificationTopic_Accessory 0x0
#define NotificationTopic_AccessoryStorage 0xc
#define NotificationTopic_DigitalAudio 0xa
#define NotificationTopic_Equalizer 0x8
#define NotificationTopic_HardwareTest 0xb
#define NotificationTopic_Microphone 0x1
#define NotificationTopic_SimpleRemote 0x2
#define NotificationTopic_Sports 0x9
#define NotificationTopic_Tuner 0x7
#define NotificationTopic_UsbHost 0x6
#define Notification_ControllerEvent 0x2a
#define Notification_LayoutChanged 0x2503
#define Notification_LayoutShown 0x2502
#define Notification_RowFlashed 0x0
#define Notify_AddListItem 0x61706c69
#define Notify_All 0x2a2a2a2a
#define Notify_None 0x4e6f6e65
#define Notify_RecordBookmark 0x6d746274
#define Notify_RecordChanged 0x6d747269
#define Notify_TrackDataChanged 0x74646472
#define NowPlayingEvent_ChapterChanged 0x7f28
#define NowPlayingEvent_ItemChanged 0x7f26
#define NowPlayingEvent_Stopped 0x7f25
#define NowPlayingEvent_VolumeChanged 0x7f29
#define OptionBarView_MaxSegments 0x3
#define PMU_BacklightEnableRegister 0x29
#define PMU_BacklightEnabled 0x1
#define PMU_CodecSupplyIndex 0x3
#define PMU_GpioStatusRegister 0x87
#define PMU_GpioStatus_HoldUnlocked 0x2
#define PMU_HcldoIndex 0x6
#define PMU_I2CWriteAddress 0xe6
#define PMU_UsbSupplyIndex 0x0
#define PanicKind_Abort 0x8
#define PanicKind_DataAbort 0x4
#define PanicKind_Fiq 0x7
#define PanicKind_PrefetchAbort 0x3
#define PanicKind_ReservedVector 0x5
#define PanicKind_Undefined 0x1
#define PartitionKind_Firmware 0x2
#define PartitionKind_FirmwareAlternate 0x1
#define PhotoBrowseMode_Grid 0x1
#define PhotoBrowseMode_None 0x0
#define PhotoBrowseMode_Photo 0x2
#define PhotoBrowseMode_Preview 0x4
#define PhotoBrowseMode_Slideshow 0x3
#define PlayCounts_Magic 0x7064686d
#define PmuAdcKind_Accessory 0x1
#define PmuAdcKind_Battery 0x2
#define PmuAdcKind_UsbLine 0x4
#define PodcastArtwork_Selector 0x2713
#define PowerEvent_BacklightTimeout 0x0
#define PowerEvent_BacklightTimerChanged 0x15
#define PowerEvent_GameStarted 0x6
#define PowerEvent_IdleTimer 0xe
#define PowerEvent_PlaybackStarted 0x1
#define PowerEvent_PlaybackStopped 0x2
#define PowerEvent_RecordingClosed 0x2e
#define PowerEvent_RecordingOpened 0x2d
#define PowerEvent_Sleep 0xf
#define PowerEvent_SleepAgain 0x12
#define PowerGate0_AES 0x400
#define PowerGate0_ATA 0x20
#define PowerGate0_CEATA 0x200
#define PowerGate0_DisplayPipe 0x2080
#define PowerGate0_H264Decoder 0x20000
#define PowerGate0_LCD 0x2
#define PowerGate0_MediaEngine 0x10
#define PowerGate0_Mpeg4Decoder 0x40000
#define PowerGate0_SHA1 0x1
#define PowerGate0_USB 0x4
#define PowerGate0_VideoOut 0x1c000
#define PowerGate1_I2C0 0x10
#define PowerGate1_I2S0 0x80
#define PowerGate1_I2S1 0x400
#define PowerGate1_I2S2 0x10000
#define PowerGate1_Random 0x1
#define PowerGate1_UART 0x200
#define PowerGate1_UsbPhy 0x8
#define PowerProperty_LockBlack 0x8c01
#define PowerProperty_LockWhite 0x8c02
#define PowerSource_Adapter 0x2
#define PowerSource_Battery 0x1
#define PowerSource_BatteryLow 0x0
#define PowerSource_Usb 0x3
#define PowerState_BacklightOff 0x1
#define PowerState_BacklightOn 0x0
#define PowerState_Charging 0xe
#define PowerState_EnteringSleep 0xa
#define PowerState_IdleClock 0x4
#define PowerState_IdleSleep 0xb
#define PowerState_PlayingBacklightOff 0x3
#define PowerState_PlayingBacklightOn 0x2
#define PowerState_RecordingBacklightOff 0x26
#define PowerState_RecordingBacklightOn 0x25
#define PowerState_RequestedSleep 0xc
#define PowerStatusChild_Charge 0x19
#define PowerStatusChild_ChargeDisk 0x18
#define PowerStatusChild_ChargeDiskAlt 0x17
#define PowerStatusChild_ChargeGauge 0x1c
#define PowerStatusChild_LevelMax 0x16
#define PowerStatusChild_None 0x1e
#define PowerStatusChild_Plug 0x1b
#define PowerStatusChild_Voltage 0x1d
#define PreferenceType_Uint32 0x55693332
#define Preference_60BC 0x60bc
#define Preference_AudiobookFaster 0x6048
#define Preference_AudiobookNormal 0x6047
#define Preference_AudiobookSlower 0x6046
#define Preference_AudiobookSpeed 0x6045
#define Preference_BacklightTimer 0x6031
#define Preference_Brightness 0x6056
#define Preference_Clicker 0x608c
#define Preference_EQMenuIndex 0x6063
#define Preference_Language 0x6066
#define Preference_LanguageFirst 0x6067
#define Preference_Off 0x602f
#define Preference_On 0x602e
#define Preference_Repeat 0x605e
#define Preference_RepeatAll 0x6061
#define Preference_RepeatOff 0x605f
#define Preference_RepeatOne 0x6060
#define Preference_Shuffle 0x6059
#define Preference_ShuffleAlbums 0x605c
#define Preference_ShuffleOff 0x605a
#define Preference_ShuffleSongs 0x605b
#define Preference_SortBy 0x60db
#define Preference_SoundCheck 0x60ba
#define Preference_SpeakersBacklight 0x6004
#define Preference_SpeakersLargeAlbumArt 0x6005
#define Preference_TimeFormat 0x60a8
#define Preference_TimeFormat12 0x60a9
#define Preference_TimeFormat24 0x60aa
#define Preference_TimeInTitle 0x60ac
#define Preference_Toggle 0x60bf
#define PreferencesFile_DataBytes 0xb90
#define Property_AlbumArtist 0x780e
#define Property_AlbumName 0x780c
#define Property_AlbumSongCount 0x780f
#define Property_ArtistName 0x7814
#define Property_AudiobookAuthor 0x7829
#define Property_AudiobookTitle 0x7827
#define Property_Bitmap 0x424d6170
#define Property_Boolean 0x426f6f6c
#define Property_ChapterTitle 0x782a
#define Property_ComposerName 0x7812
#define Property_Control 0x436e746c
#define Property_Count 0x564d6178
#define Property_CurrentIndex 0x494e4478
#define Property_DateTime 0x4474546d
#define Property_Drawable 0x44726177
#define Property_EpisodeDate 0x782c
#define Property_EpisodeTitle 0x782b
#define Property_GeniusSongArtist 0x781a
#define Property_GeniusSongTitle 0x7819
#define Property_GenreDetail 0x7818
#define Property_GenreName 0x7816
#define Property_ITunesUEpisodeCount 0x7839
#define Property_ITunesUGroupStatus 0x783a
#define Property_ITunesUGroupStatusSelected 0x783b
#define Property_ITunesUName 0x7837
#define Property_ITunesUNameAlt 0x7838
#define Property_ITunesUStatus 0x783c
#define Property_ITunesUStatusSelected 0x783d
#define Property_IdleClockTime 0x7f1d
#define Property_ItemChanged 0x4c697445
#define Property_ItemId 0x4c69746d
#define Property_Layout 0x4c4c6179
#define Property_LayoutSet 0x4c4c6180
#define Property_MediaListTitle 0x7801
#define Property_Minimum 0x564d696e
#define Property_MovieLength 0x784f
#define Property_MovieTitle 0x784e
#define Property_NestedPlaylistDetail 0x7806
#define Property_NestedPlaylistIcon 0x781f
#define Property_NestedPlaylistIconSelected 0x7820
#define Property_NestedPlaylistRow 0x7804
#define Property_NestedVideoPlaylistDetail 0x7852
#define Property_NestedVideoPlaylistRow 0x7851
#define Property_NowPlayingAlbum 0x7f03
#define Property_NowPlayingChapterTitle 0x7f04
#define Property_NowPlayingPosition 0x7f0f
#define Property_NowPlayingTitleAndChapter 0x7f09
#define Property_PlayStateBlack 0x7f0d
#define Property_PlayStateTVOut 0x7f0e
#define Property_PlayStateWhite 0x7f0c
#define Property_PlaylistDetail 0x7821
#define Property_PlaylistIcon 0x781d
#define Property_PlaylistIconSelected 0x781e
#define Property_PlaylistName 0x781c
#define Property_PodcastEpisodeCount 0x782f
#define Property_PodcastGroupStatus 0x7833
#define Property_PodcastGroupStatusSelected 0x7834
#define Property_PodcastName 0x782d
#define Property_PodcastNameAlt 0x782e
#define Property_PodcastStatus 0x7835
#define Property_PodcastStatusSelected 0x7836
#define Property_RadioTitle 0x6282
#define Property_RentalTimeLeft 0x7825
#define Property_RentalTitle 0x7824
#define Property_RepeatImage 0x7f16
#define Property_RowArtwork 0x7811
#define Property_ScreenLockDigit0 0x5795
#define Property_ScreenLockDigit1 0x5796
#define Property_ScreenLockDigit2 0x5797
#define Property_ScreenLockDigit3 0x5798
#define Property_ScreenLockFocus0 0x5799
#define Property_ScreenLockFocus1 0x579a
#define Property_ScreenLockFocus2 0x579b
#define Property_ScreenLockFocus3 0x579c
#define Property_SearchBusy 0x7681
#define Property_SearchCountText 0x7692
#define Property_SearchQuery 0x7684
#define Property_SearchQueryText 0x7691
#define Property_SearchResults 0x7682
#define Property_SearchRowCountText 0x7693
#define Property_SearchRowDetail 0x7695
#define Property_SearchRowIcon 0x7697
#define Property_SearchRowPlayingIcon 0x7698
#define Property_SearchRowTitle 0x7694
#define Property_SearchTitle 0x7683
#define Property_ShuffleImage 0x7f15
#define Property_SongArtist 0x7805
#define Property_SongTitle 0x7802
#define Property_String 0x53747220
#define Property_TVSeasonEpisodeCount 0x784d
#define Property_TVSeasonName 0x784c
#define Property_TVShowDetail 0x784b
#define Property_TVShowName 0x784a
#define Property_VideoPlaylistCount 0x7823
#define Property_VideoPlaylistName 0x7822
#define Property_Visible 0x56566973
#define Property_VoiceMemoNextName 0x3d15
#define QuickScrollProperty_DigitsImage 0x286
#define QuickScrollProperty_Text 0x285
#define QuickScrollProperty_Visible 0x284
#define RadioPlayState_Paused 0x1
#define RadioPlayState_Playing 0x0
#define RadioPlayState_Stopped 0x2
#define RadioRegion_Americas 0x1
#define RadioRegion_Asia 0xb
#define RadioRegion_Australia 0x4
#define RadioRegion_Europe 0x2
#define RadioRegion_Japan 0x3
#define ResistorAccessory_None 0x64
#define ResourceBankKind_Heap 0x1
#define ResourceBankKind_Rom 0x2
#define ResourceNameTable_count 0xf94
#define ResourceRomHeader_Version 0x3
#define ResourceRomImage_bytes 0x431924
#define Resource_BMap 0x424d6170
#define Resource_CEVT 0x43455654
#define Resource_Draw 0x44726177
#define Resource_FONT 0x464f4e54
#define Resource_ITEM 0x4954454d
#define Resource_LDTm 0x4c44546d
#define Resource_SCST 0x53435354
#define Resource_SEVT 0x53455654
#define Resource_SLst 0x534c7374
#define Resource_SLyt 0x534c7974
#define Resource_SORC 0x534f5243
#define Resource_SSin 0x5353696e
#define Resource_StQN 0x5374514e
#define Resource_String 0x53747220
#define Resource_TEVT 0x54455654
#define Resource_TMLT 0x544d4c54
#define Resource_VCrv 0x56437276
#define Resource_VCvs 0x56437673
#define Resource_VLyt 0x564c7974
#define Resource_VSlt 0x56536c74
#define Resource_View 0x56696577
#define SCSICommand_Firmware 0xc6
#define SCSIFirmwareCommand_Begin 0x90
#define SCSIFirmwareCommand_Finish 0x92
#define SCSIFirmwareCommand_ReadSize 0x95
#define SCSIFirmwareCommand_Resize 0x94
#define SCSIFirmwareCommand_Write 0x91
#define ScreenLockState_Locked 0x1
#define ScreenLockState_Mismatch 0x4
#define ScreenLockState_NewCombination 0x2
#define ScreenLockState_NotLoaded 0x3
#define ScreenLockState_Unlocked 0x0
#define ScrollBarStyle_Images 0x2
#define ScsiDiskClientState_Granted 0x2
#define ScsiDiskClientState_Pending 0x1
#define ScsiDiskClientState_Refused 0x0
#define SearchRowKind_Album 0x1
#define SearchRowKind_Artist 0x0
#define SearchRowKind_Song 0x2
#define SelectionBarColor_BottomLine 0x4386
#define SelectionBarColor_GradientEnd 0x63d3
#define SelectionBarColor_GradientStart 0x9a4e1
#define SelectionBarColor_TopLine 0x96c5da
#define SelectionModelProperty_DateTime 0x80aa
#define SelectionModelProperty_LongDate 0x80ab
#define SelectionModelProperty_MediumDate 0x80ad
#define SelectionModelProperty_MonthDay 0x80ac
#define SelectionModelProperty_MonthDayTime 0x80b0
#define SelectionModelProperty_NumericDateTime 0x80b1
#define SelectionModelProperty_Time 0x80ae
#define SelectionModelProperty_TimeNoAmPm 0x80af
#define SelectionModelProperty_Weekday 0x80b2
#define Semaphore_RTXCbug 0x38
#define SemihostOp_Open 0x1
#define SemihostOp_Read 0x6
#define SemihostOp_ReadChar 0x7
#define SemihostOp_WriteChar 0x3
#define SemihostOp_WriteString 0x4
#define SerialAccessory_FrameGapMicroseconds 0x3d090
#define SerialAccessory_MaxPayload 0x200
#define SerialRing_Escape 0xaa
#define SerialRing_EscapedByte 0x1
#define SerialRing_EscapedOverrun 0x2
#define Serial_LogicalPort 0x1
#define Service_AccessoryInfo 0x9280
#define Service_Alarms 0x6200
#define Service_App 0x6380
#define Service_Calendar 0x3680
#define Service_ContactFields 0x6e00
#define Service_Contacts 0x6d00
#define Service_ContextMenu 0x8180
#define Service_CoverFlow 0x7a00
#define Service_DiskMode 0x8c80
#define Service_Games 0x6600
#define Service_MediaArtwork 0x7f80
#define Service_MediaListSelection 0x7800
#define Service_MockupMode 0x7980
#define Service_Notes 0x4180
#define Service_NowPlaying 0x7f00
#define Service_PhotoBrowse 0x8480
#define Service_Preferences 0x6000
#define Service_Radio 0x6280
#define Service_RemoteUI 0x4e00
#define Service_ScreenLock 0x5780
#define Service_Search 0x7680
#define Service_Settings 0x8900
#define Service_Speakers 0x8f00
#define Service_Stopwatch 0x5680
#define Service_String 0x80
#define Service_VoiceMemos 0x8780
#define Service_WorldClock 0x6180
#define SettingsBacklight_row_count 0x7
#define SettingsLanguage_row_count 0x15
#define SettingsProperty_Brightness 0x890d
#define SettingsProperty_BrightnessText 0x8919
#define SettingsProperty_ClickerDescription 0x8914
#define SettingsProperty_ClickerImage 0x8925
#define SettingsProperty_ClickerValue 0x8912
#define SettingsProperty_EUVolumeLimit 0x8918
#define SettingsProperty_MainMenuRows 0x8909
#define SettingsProperty_MusicMenuRows 0x890a
#define SettingsProperty_VolumeLimitText 0x8917
#define Sha1HwFlag_Finish 0x2
#define Sha1HwFlag_Start 0x1
#define ShowReason_Push 0x0
#define ShowReason_Return 0x1
#define ShowReason_Switch 0x2
#define ShowcaseAngle_Down 0x9
#define ShowcaseAngle_Left 0x6
#define ShowcaseAngle_None 0xc
#define ShowcaseAngle_Right 0x0
#define ShowcaseAngle_Up 0x3
#define SleepTimerChoice_Count 0x6
#define SlideshowTransition_CornerZoom 0x16
#define SlideshowTransition_CrossFade 0xe
#define SlideshowTransition_FadeToBlack 0x5
#define SlideshowTransition_FadeToWhite 0x17
#define SlideshowTransition_GrowWindow 0x14
#define SlideshowTransition_None 0x0
#define SlideshowTransition_Random 0x-1
#define SlideshowTransition_Reveal 0x12
#define SlideshowTransition_RevealAlternate 0x13
#define SlideshowTransition_SlideIn 0x10
#define SlideshowTransition_SlideInAlternate 0x11
#define SlideshowTransition_Wipe 0x1
#define SlideshowTransition_WipeAlternate 0xf
#define SlideshowTransition_WipeCenter 0x3
#define SlideshowTransition_ZoomIn 0x15
#define SlideshowTransition_ZoomOut 0x18
#define SocClock_Audio 0x6
#define SocClock_Bus 0x2
#define SocClock_Cpu 0x0
#define SocClock_Engine 0x8
#define SocClock_Peripheral 0x4
#define SocClock_Timer 0x5
#define SocClock_Video 0xe
#define SocTimer_Interrupt 0x8
#define SortBy_First 0x60dc
#define SortBy_Last 0x60dd
#define SourceDestination_InlineValue 0xa
#define SourceDestination_RowBitmap 0xc
#define SourceDestination_RowIconBitmap 0x11
#define SourceDestination_RowIconSelectedBitmap 0x12
#define SourceDestination_RowStatusBitmap 0x13
#define SourceDestination_RowStatusSelectedBitmap 0x14
#define SourceDestination_Title 0x1
#define StreamFrameFlags_AfterSeek 0x2
#define StreamFrameFlags_GaplessEnd 0x1
#define StringCacheEntry_Free 0x80000000
#define StringCacheEntry_Released 0x80000001
#define StringCacheFlags_Counted 0x1
#define StringCacheFlags_HashIndex 0x4
#define StringCacheFlags_ReadOnly 0x40
#define StringInputStream_DestroyComplete 0x2
#define StringInputStream_ResourceMode 0xc
#define SystemEvent_TimeZoneChanged 0x60000004
#define TVConnection_Component 0x2
#define TVConnection_Composite 0x0
#define TVConnection_SVideo 0x1
#define TVOut_Interrupt 0x1e
#define TVScan_Interlaced 0x1
#define TVScan_Progressive 0x0
#define TVStandard_NTSC 0x0
#define TVStandard_PAL 0x1
#define TV_ENCODER_BASE 0x39300000
#define TV_MIXER_BASE 0x39200000
#define TV_SCALER_BASE 0x39100000
#define TaskMessageClient_GlyphBuild 0x21
#define TaskMessageClient_ResumeRecording 0xd
#define TaskMessageClient_Unused 0x29
#define TemplateKind_List 0x2
#define TemplateKind_Standard 0x1
#define TextAlign_Center 0x1
#define TextAlign_Left 0x0
#define TextAlign_Right 0x2
#define TextEncoding_Big5 0x7
#define TextEncoding_EucCn 0x8
#define TextEncoding_EucKr 0x9
#define TextEncoding_Latin1 0x1
#define TextEncoding_MacJapanese 0x6
#define TextEncoding_MacRoman 0x2
#define TextEncoding_Unknown 0xa
#define TextEncoding_Utf16 0x4
#define TextEncoding_Utf16Swapped 0x5
#define TextEncoding_Utf8 0x3
#define TextFlags_Engraved 0x1000
#define TextFlags_KeepText 0x10
#define TextTruncation_End 0x4
#define TextTruncation_None 0x0
#define TextTruncation_Start 0x1
#define TextVerticalAlign_Bottom 0x6
#define TextVerticalAlign_Center 0x3
#define TextVerticalAlign_CenterAscent 0x4
#define TextVerticalAlign_Top 0x5
#define TextViewDescriptorFlags_Engraved 0x10
#define TextViewDescriptorFlags_TitleClock 0x80
#define TextViewDescriptorFlags_Wrapped 0x20
#define TextViewFlags_VerticalBottom 0x4000000
#define TextViewFlags_VerticalCenter 0x1000000
#define TextViewFlags_VerticalCenterAscent 0x2000000
#define TextViewFlags_Wrapped 0x8000000
#define TextViewTruncation_End 0xa
#define TextViewTruncation_Hidden 0x9
#define TextViewTruncation_None 0x7
#define TextViewTruncation_Start 0x8
#define ThreadMessageKind_Body 0x0
#define ThreadMessageKind_Timer 0x1
#define TimeZoneOffset_Count 0x20
#define TimeZoneRegion_Africa 0x1
#define TimeZoneRegion_Asia 0x2
#define TimeZoneRegion_Atlantic 0x4
#define TimeZoneRegion_Australia 0x3
#define TimeZoneRegion_Europe 0x5
#define TimeZoneRegion_NorthAmerica 0x6
#define TimeZoneRegion_Pacific 0x7
#define TimeZoneRegion_SouthAmerica 0x8
#define TimeZone_Count 0xcd
#define Tone_MaxNotes 0x3e8
#define TrackDataFlags20_ImportingTracks 0x2
#define TrackDataFlags21_Destroying 0x2
#define TrackData_Magic 0x74646174
#define TrackLoader_StreamStarted 0x1
#define Transition_ControlSlide 0x5
#define Transition_ForegroundPush 0x2
#define Transition_Hidden 0x1
#define Transition_Instant 0x6
#define Transition_ListSlide 0x4
#define Transition_ScreenPush 0x3
#define Transition_Standard 0x0
#define UART0_Interrupt 0x18
#define UARTAutobaudState_Counting 0x2
#define UARTControl_AutobaudStart 0x20000
#define UARTControl_Interrupts 0x15c85
#define UART_AutobaudMaxCount 0x55f
#define UART_AutobaudMinCount 0xb9
#define UART_Base 0x3cc00000
#define UART_ClockHz 0xb71b00
#define UART_FifoBytes 0x10
#define UART_PortStride 0x4000
#define UIKey_AudioFastForward 0x2d
#define UIKey_AudioMute 0x26
#define UIKey_AudioNext 0x1a
#define UIKey_AudioNextAlbum 0x21
#define UIKey_AudioNextChapter 0x27
#define UIKey_AudioNextPlaylist 0x29
#define UIKey_AudioPause 0x25
#define UIKey_AudioPlay 0x24
#define UIKey_AudioPlayPause 0x17
#define UIKey_AudioPrevious 0x1b
#define UIKey_AudioPreviousAlbum 0x22
#define UIKey_AudioPreviousChapter 0x28
#define UIKey_AudioPreviousPlaylist 0x2a
#define UIKey_AudioRecord 0x2f
#define UIKey_AudioRepeat 0x2c
#define UIKey_AudioRewind 0x2e
#define UIKey_AudioShuffle 0x2b
#define UIKey_AudioStop 0x23
#define UIKey_AudioVolumeDown 0x19
#define UIKey_AudioVolumeUp 0x18
#define UIKey_Center 0x6f
#define UIKey_DownArrow 0x58
#define UIKey_ImageNext 0x2
#define UIKey_ImagePause 0x6
#define UIKey_ImagePlay 0x5
#define UIKey_ImagePlayPause 0x1
#define UIKey_ImagePrevious 0x3
#define UIKey_ImageRepeat 0x8
#define UIKey_ImageShuffle 0x7
#define UIKey_ImageStop 0x4
#define UIKey_Menu 0x6e
#define UIKey_MikeyAll 0x7e
#define UIKey_MikeyCenter 0x79
#define UIKey_MikeyVolumeDown 0x7a
#define UIKey_MikeyVolumeUp 0x7b
#define UIKey_Next 0x5a
#define UIKey_Play 0x10
#define UIKey_Previous 0x59
#define UIKey_RemoteBacklight 0x46
#define UIKey_RemoteBacklightOff 0x4d
#define UIKey_RemoteCenter 0x4a
#define UIKey_RemoteDownArrow 0x4c
#define UIKey_RemoteEvent 0x30
#define UIKey_RemoteFastForward 0x47
#define UIKey_RemoteMenu 0x49
#define UIKey_RemoteMute 0x3d
#define UIKey_RemoteNext 0x1e
#define UIKey_RemoteNextAlbum 0x38
#define UIKey_RemoteNextChapter 0x3e
#define UIKey_RemoteNextPlaylist 0x40
#define UIKey_RemoteOff 0x45
#define UIKey_RemoteOn 0x44
#define UIKey_RemotePause 0x3c
#define UIKey_RemotePlay 0x3b
#define UIKey_RemotePlayPause 0x1c
#define UIKey_RemotePrevious 0x1d
#define UIKey_RemotePreviousAlbum 0x39
#define UIKey_RemotePreviousChapter 0x3f
#define UIKey_RemotePreviousPlaylist 0x41
#define UIKey_RemoteRepeat 0x43
#define UIKey_RemoteRewind 0x48
#define UIKey_RemoteShuffle 0x42
#define UIKey_RemoteStop 0x3a
#define UIKey_RemoteUpArrow 0x4b
#define UIKey_RemoteVolumeDown 0x1f
#define UIKey_RemoteVolumeUp 0x20
#define UIKey_UpArrow 0x57
#define UIKey_VideoCaption 0x16
#define UIKey_VideoFastForward 0xf
#define UIKey_VideoNext 0xa
#define UIKey_VideoNextChapter 0x12
#define UIKey_VideoNextFrame 0x14
#define UIKey_VideoPause 0xe
#define UIKey_VideoPlay 0xd
#define UIKey_VideoPlayPause 0x9
#define UIKey_VideoPrevious 0xb
#define UIKey_VideoPreviousChapter 0x13
#define UIKey_VideoPreviousFrame 0x15
#define UIKey_VideoRewind 0x11
#define UIKey_VideoStop 0xc
#define UITask_stack_bytes 0x20000
#define USB_Interrupt 0x13
#define UsbPowerLevel_1000mA 0x7
#define UsbPowerLevel_100mA 0x4
#define UsbPowerLevel_200mA 0x5
#define UsbPowerLevel_500mA 0x6
#define UsbPowerLevel_Sleep 0x2
#define UsbPowerLevel_Suspend 0x1
#define UsbPowerLevel_Unplugged 0x3
#define VIDEO_CODEC_BASE 0x39600000
#define VideoOut_Interrupt 0x1e
#define ViewBinding_ItemTable 0x3f1
#define ViewEdgeMode_Center 0x80000042
#define ViewEdgeMode_ContentHeight 0x80000028
#define ViewEdgeMode_ContentWidth 0x80000024
#define ViewEdgeMode_Height 0x80000008
#define ViewEdgeMode_Parent 0x80000002
#define ViewEdgeMode_Width 0x80000004
#define ViewFlags_BackgroundStyle 0x38000
#define ViewFlags_CenterInParent 0x100
#define ViewFlags_ChildLayoutPending 0x40
#define ViewFlags_Disabled 0x600
#define ViewFlags_EnablePending 0x400
#define ViewFlags_Enabled 0x200
#define ViewFlags_FrameColor 0x1c0000
#define ViewFlags_FrameStyle 0xe00000
#define ViewFlags_Hidden 0x1800
#define ViewFlags_Highlighted 0x8
#define ViewFlags_LayoutPending 0x20
#define ViewFlags_ShowPending 0x1000
#define ViewFlags_SizeToContent 0x10
#define ViewFlags_Visible 0x800
#define ViewOption_BottomEdge 0x3ea
#define ViewOption_LeftEdge 0x3e9
#define ViewOption_RightEdge 0x3eb
#define ViewOption_TopEdge 0x3e8
#define ViewOption_Visible 0x3ed
#define ViewType_AnalogClock 0x61636c6b
#define ViewType_BitmapDigits 0x626d6467
#define ViewType_Calendar 0x63616c76
#define ViewType_Capacity 0x63706374
#define ViewType_Date 0x64617465
#define ViewType_GeniusSlider 0x736c7377
#define ViewType_Image 0x696d6167
#define ViewType_Keyboard 0x6b627264
#define ViewType_List 0x6c697374
#define ViewType_OptionBar 0x6f706272
#define ViewType_Picker 0x70636b72
#define ViewType_Progress 0x70676f67
#define ViewType_Sprite 0x73707274
#define ViewType_Star 0x73746172
#define ViewType_Text 0x74657874
#define VoiceClip_MaxBytes 0x7ffff
#define VoiceMemosQuality_High 0x1
#define VoiceMemosQuality_Low 0x0
#define VoicePhraseKind_Argument 0x2
#define VoicePhraseKind_Phrase 0x0
#define VoicePromptCode_Ended 0x202
#define VoicePromptCode_Finished 0x203
#define VoicePromptCode_LoadClip 0x206
#define VoicePromptCode_Play 0x205
#define VoicePromptCode_Prepare 0x204
#define VoicePromptCode_Prepared 0x201
#define VoicePromptCode_Release 0x207
#define VoicePromptError_BadPhrase 0x9
#define VoicePromptError_Busy 0x15
#define VoicePromptError_ClipMissing 0x20013002
#define VoicePromptEvent_Kind 0x18
#define VoiceType_Attaboy 0x1
#define VoiceType_Sports 0x0
#define VolumeEvent_Changed 0x70001
#define WAVParser_FileBufferBytes 0x400
#define WAVParser_ReadGroupBytes 0x10000
#define WarmBootMode_DiskMode 0x1
#define WarmBootMode_DiskScan 0x2
#define WarmBootMode_None 0x0
#define WarmBootMode_RetailOS 0x4
#define WarmBootMode_SoftwareUpdate 0x3
#define WarmBootTag_address 0x2203ff00
#define WheelButton_Center 0x1
#define WheelButton_Menu 0x10
#define WheelButton_Next 0x2
#define WheelButton_Play 0x8
#define WheelButton_Previous 0x4
#define WheelController_Acknowledge 0x7
#define WheelController_Enable 0x200000
#define WheelController_Ready 0x1
#define WheelEvent_Signal 0x5
#define WheelPacket_ButtonsMask 0x8000ffff
#define WheelPacket_ButtonsValue 0x8000023a
#define WheelPacket_Mask 0xbc0000ff
#define WheelPacket_Value 0x8000001a
#define WheelPins_Active 0x20200
#define WheelPins_Mask 0xf0f00
#define WheelPositions 0x60
#define WheelTouch_Down 0x40000000
#define WheelTouch_PositionMask 0xff
#define Wheel_Interrupt 0x17
#define WorldClockProperty_Date 0x6185
#define WorldClockProperty_Time 0x6181

#define RES_AboutScreen_FractionalGB_String 0x0dad0b13
#define RES_AboutScreen_FractionalKB_String 0x0dad0b17
#define RES_AboutScreen_FractionalMB_String 0x0dad0b15
#define RES_AboutScreen_WholeBytes_String 0x0dad0b18
#define RES_AboutScreen_WholeGB_String 0x0dad0b12
#define RES_AboutScreen_WholeKB_String 0x0dad0b16
#define RES_AboutScreen_WholeMB_String 0x0dad0b14
#define RES_About_AccessoryID_Template 0x0dad0b32
#define RES_About_Accessory_Screen 0x0dad0b70
#define RES_About_Band_Image 0x0dad0ae0
#define RES_About_Capacity_Template 0x0dad0b4e
#define RES_About_Count_Template 0x0dad0b3e
#define RES_About_ID_Template 0x0dad0b2a
#define RES_About_Screen 0x0dad0b6c
#define RES_About_Top_Template 0x0dad0b24
#define RES_AddressViewer_ContactDetails_Background_Template 0x0dad0290
#define RES_AddressViewer_ContactDetails_Background_Template_Default 0x0dad0291
#define RES_AddressViewer_ContactDetails_ContactPortrait 0x0dad0293
#define RES_AddressViewer_ContactDetails_Divider 0x0dad0294
#define RES_AddressViewer_ContactDetails_List 0x0dad0295
#define RES_AddressViewer_ContactDetails_Screen 0x0dad029d
#define RES_AddressViewer_ContactDetails_Screen_Default 0x0dad029e
#define RES_AddressViewer_ContactDetails_Template 0x0dad0292
#define RES_AddressViewer_ContactDetails_Template_Default 0x0dad0296
#define RES_AddressViewer_Main_Screen 0x0dad029a
#define RES_AddressViewer_Main_Screen_Default 0x0dad029b
#define RES_AddressViewer_NoContactPict_Image 0x0dad026d
#define RES_AddressViewer_NoGroupPict_Image 0x0dad026e
#define RES_AddressViewer_No_Content_Default 0x0dad029c
#define RES_AddressViewer_PartialLoad_Screen 0x0dad029f
#define RES_AddressViewer_PartialLoad_Screen_Default 0x0dad02a0
#define RES_AlarmProperties_Date_Item 0x0dad0328
#define RES_AlarmProperties_Delete_Item 0x0dad032d
#define RES_AlarmProperties_Items 0x00000006
#define RES_AlarmProperties_Label_Item 0x0dad032c
#define RES_AlarmProperties_Repeat_Item 0x0dad032a
#define RES_AlarmProperties_Sound_Item 0x0dad032b
#define RES_AlarmProperties_Time_Item 0x0dad0329
#define RES_AlarmProperties_Toggle_Item 0x0dad0327
#define RES_AlarmsMenu_Alarms_Item 0x0dad031f
#define RES_AlarmsMenu_Items 0x00000004
#define RES_Alarms_Alarm_Clock_Triggered_Screen 0x0dad0342
#define RES_Alarms_Alarm_Clock_Triggered_Screen_Default 0x0dad0343
#define RES_Alarms_Alarm_Triggered_Screen 0x0dad0344
#define RES_Alarms_Alarm_Triggered_Screen_Default 0x0dad0345
#define RES_Alarms_Menu_Screen 0x0dad031e
#define RES_Alarms_Menu_Screen_Analog 0x0dad0321
#define RES_Alarms_Menu_Screen_Default 0x0dad0320
#define RES_Alarms_PickDate_Preivew_NumericDay 0x0dad030e
#define RES_Alarms_Set_Alarm_Date_Default 0x0dad0341
#define RES_Alarms_Set_Alarm_Date_Screen 0x0dad0340
#define RES_Alarms_Set_Alarm_Frequency_Screen 0x0dad032e
#define RES_Alarms_Set_Alarm_Frequency_Screen_Default 0x0dad032f
#define RES_Alarms_Set_Alarm_Label_Screen 0x0dad0331
#define RES_Alarms_Set_Alarm_Label_Screen_Default 0x0dad0332
#define RES_Alarms_Set_Alarm_Playlist_Screen 0x0dad033c
#define RES_Alarms_Set_Alarm_Playlist_Screen_Default 0x0dad033d
#define RES_Alarms_Set_Alarm_Sound_Screen 0x0dad0334
#define RES_Alarms_Set_Alarm_Sound_Screen_Default 0x0dad0335
#define RES_Alarms_Set_Alarm_Time_Default 0x0dad033f
#define RES_Alarms_Set_Alarm_Time_Screen 0x0dad033e
#define RES_Alarms_Set_Alarm_Tones_Screen 0x0dad0338
#define RES_Alarms_Set_Alarm_Tones_Screen_Default 0x0dad0339
#define RES_Alarms_Sleep_Timer_Screen 0x0dad0322
#define RES_Alarms_Sleep_Timer_Screen_Default 0x0dad0323
#define RES_Alarms_Timer_Props_Screen 0x0dad0325
#define RES_Alarms_Timer_Props_Screen_Default 0x0dad0326
#define RES_Alarms_Timer_Time_Panel 0x0dad02f9
#define RES_Alarms_Timer_Time_Panel_Focus 0x0dad02fa
#define RES_Background_Template 0x0dad01d8
#define RES_BigDaisyPetal0 0x0dad0257
#define RES_BigDaisyPetal1 0x0dad0258
#define RES_BigDaisyPetal2 0x0dad0259
#define RES_BigDaisyPetal3 0x0dad025a
#define RES_BigDaisyPetal4 0x0dad025b
#define RES_BigDaisyPetal5 0x0dad025c
#define RES_Calendar_Active_Cell 0x0dad0369
#define RES_Calendar_Alarm 0x0dad0316
#define RES_Calendar_Day_Screen 0x0dad0395
#define RES_Calendar_Day_Screen_Default 0x0dad0396
#define RES_Calendar_Empty_Instances 0x00000026
#define RES_Calendar_Empty_Layout 0x0dad0397
#define RES_Calendar_Empty_Template 0x0dad0372
#define RES_Calendar_Empty_Text 0x0dad0374
#define RES_Calendar_Event_Heading_Font 0x0dad000a
#define RES_Calendar_Event_Screen 0x0dad0398
#define RES_Calendar_Event_Screen_Default 0x0dad0399
#define RES_Calendar_Flag 0x0dad0368
#define RES_Calendar_Hilite_Cell 0x0dad036b
#define RES_Calendar_Inactive_Cell 0x0dad036a
#define RES_Calendar_List_Calendars 0x0dad0392
#define RES_Calendar_Menu_Screen 0x0dad0390
#define RES_Calendar_Menu_Screen_Default 0x0dad0391
#define RES_Calendar_Monthly_Screen 0x0dad0393
#define RES_Calendar_Monthly_Screen_Default 0x0dad0394
#define RES_Calendar_Small_Alarm 0x0dad0367
#define RES_CapacityView_Detailed_AudioCenter_Image 0x0dad0af3
#define RES_CapacityView_Detailed_AudioRight_Image 0x0dad0af4
#define RES_CapacityView_Detailed_Edge_Image 0x0dad0aee
#define RES_CapacityView_Detailed_EmptyCenter_Image 0x0dad0af0
#define RES_CapacityView_Detailed_EmptyRight_Image 0x0dad0af1
#define RES_CapacityView_Detailed_OtherCenter_Image 0x0dad0afc
#define RES_CapacityView_Detailed_OtherRight_Image 0x0dad0afd
#define RES_CapacityView_Detailed_PhotosCenter_Image 0x0dad0af9
#define RES_CapacityView_Detailed_PhotosRight_Image 0x0dad0afa
#define RES_CapacityView_Detailed_VideoCenter_Image 0x0dad0af6
#define RES_CapacityView_Detailed_VideoRight_Image 0x0dad0af7
#define RES_CapacityView_Simple_EmptyCenter_Image 0x0dad0ae9
#define RES_CapacityView_Simple_EmptyLeft_Image 0x0dad0ae8
#define RES_CapacityView_Simple_EmptyRight_Image 0x0dad0aea
#define RES_CapacityView_Simple_FillCenter_Image 0x0dad0aec
#define RES_CapacityView_Simple_FillLeft_Image 0x0dad0aeb
#define RES_CapacityView_Simple_FillRight_Image 0x0dad0aed
#define RES_Capacity_Audio_Segment 0x0dad0af2
#define RES_Capacity_Audio_Swatch_Bitmap 0x0dad0ae4
#define RES_Capacity_Free_Segment 0x0dad0aef
#define RES_Capacity_Other_Segment 0x0dad0afb
#define RES_Capacity_Other_Swatch_Bitmap 0x0dad0ae7
#define RES_Capacity_Photos_Segment 0x0dad0af8
#define RES_Capacity_Photos_Swatch_Bitmap 0x0dad0ae6
#define RES_Capacity_Video_Segment 0x0dad0af5
#define RES_Capacity_Video_Swatch_Bitmap 0x0dad0ae5
#define RES_Capacity_View 0x0dad0b4f
#define RES_Caption_LeftEndcapBottom_Image 0x0dad08a6
#define RES_Caption_LeftEndcapTop_Image 0x0dad08a5
#define RES_Caption_RightEndcapBottom_Image 0x0dad08a8
#define RES_Caption_RightEndcapTop_Image 0x0dad08a7
#define RES_ChargingMode_Charged_Layout 0x0dad0e3e
#define RES_ChargingMode_Charging_Layout 0x0dad0e3d
#define RES_ChargingMode_Image_Critical 0x0dad0e35
#define RES_ChargingMode_Image_Empty_CapLeft 0x0dad0e2c
#define RES_ChargingMode_Image_Empty_CapRight 0x0dad0e2d
#define RES_ChargingMode_Image_Empty_Middle 0x0dad0e2e
#define RES_ChargingMode_Image_Green_CapLeft 0x0dad0e2f
#define RES_ChargingMode_Image_Green_CapRight 0x0dad0e30
#define RES_ChargingMode_Image_Green_Middle 0x0dad0e31
#define RES_ChargingMode_Image_Green_Middle_Cap 0x0dad0e32
#define RES_ChargingMode_Image_ToggleCharged 0x0dad0e34
#define RES_ChargingMode_Image_ToggleCharging 0x0dad0e33
#define RES_ChargingMode_Screen 0x0dad0e3c
#define RES_Clock_Africa_City_Screen 0x0dad04f3
#define RES_Clock_Asia_City_Screen 0x0dad0514
#define RES_Clock_Atlantic_City_Screen 0x0dad054f
#define RES_Clock_Australia_City_Screen 0x0dad0554
#define RES_Clock_CenterCap_Image 0x0dad048e
#define RES_Clock_Europe_City_Screen 0x0dad055e
#define RES_Clock_Hours_Image_0 0x0dad0490
#define RES_Clock_Hours_Image_1 0x0dad0491
#define RES_Clock_Hours_Image_10 0x0dad049a
#define RES_Clock_Hours_Image_11 0x0dad049b
#define RES_Clock_Hours_Image_12 0x0dad049c
#define RES_Clock_Hours_Image_13 0x0dad049d
#define RES_Clock_Hours_Image_14 0x0dad049e
#define RES_Clock_Hours_Image_15 0x0dad049f
#define RES_Clock_Hours_Image_16 0x0dad04a0
#define RES_Clock_Hours_Image_17 0x0dad04a1
#define RES_Clock_Hours_Image_18 0x0dad04a2
#define RES_Clock_Hours_Image_19 0x0dad04a3
#define RES_Clock_Hours_Image_2 0x0dad0492
#define RES_Clock_Hours_Image_20 0x0dad04a4
#define RES_Clock_Hours_Image_21 0x0dad04a5
#define RES_Clock_Hours_Image_22 0x0dad04a6
#define RES_Clock_Hours_Image_23 0x0dad04a7
#define RES_Clock_Hours_Image_24 0x0dad04a8
#define RES_Clock_Hours_Image_25 0x0dad04a9
#define RES_Clock_Hours_Image_26 0x0dad04aa
#define RES_Clock_Hours_Image_27 0x0dad04ab
#define RES_Clock_Hours_Image_28 0x0dad04ac
#define RES_Clock_Hours_Image_29 0x0dad04ad
#define RES_Clock_Hours_Image_3 0x0dad0493
#define RES_Clock_Hours_Image_4 0x0dad0494
#define RES_Clock_Hours_Image_5 0x0dad0495
#define RES_Clock_Hours_Image_6 0x0dad0496
#define RES_Clock_Hours_Image_7 0x0dad0497
#define RES_Clock_Hours_Image_8 0x0dad0498
#define RES_Clock_Hours_Image_9 0x0dad0499
#define RES_Clock_Large_Image 0x0dad048d
#define RES_Clock_Mins_Image_0 0x0dad04ae
#define RES_Clock_Mins_Image_1 0x0dad04af
#define RES_Clock_Mins_Image_10 0x0dad04b8
#define RES_Clock_Mins_Image_11 0x0dad04b9
#define RES_Clock_Mins_Image_12 0x0dad04ba
#define RES_Clock_Mins_Image_13 0x0dad04bb
#define RES_Clock_Mins_Image_14 0x0dad04bc
#define RES_Clock_Mins_Image_15 0x0dad04bd
#define RES_Clock_Mins_Image_2 0x0dad04b0
#define RES_Clock_Mins_Image_3 0x0dad04b1
#define RES_Clock_Mins_Image_4 0x0dad04b2
#define RES_Clock_Mins_Image_5 0x0dad04b3
#define RES_Clock_Mins_Image_6 0x0dad04b4
#define RES_Clock_Mins_Image_7 0x0dad04b5
#define RES_Clock_Mins_Image_8 0x0dad04b6
#define RES_Clock_Mins_Image_9 0x0dad04b7
#define RES_Clock_NorthAmerica_City_Screen 0x0dad0582
#define RES_Clock_Pacific_City_Screen 0x0dad05b6
#define RES_Clock_Region_Screen 0x0dad04e9
#define RES_Clock_Screen 0x0dad05d0
#define RES_Clock_Secs_Image_0 0x0dad04be
#define RES_Clock_Secs_Image_1 0x0dad04bf
#define RES_Clock_Secs_Image_10 0x0dad04c8
#define RES_Clock_Secs_Image_11 0x0dad04c9
#define RES_Clock_Secs_Image_12 0x0dad04ca
#define RES_Clock_Secs_Image_13 0x0dad04cb
#define RES_Clock_Secs_Image_14 0x0dad04cc
#define RES_Clock_Secs_Image_15 0x0dad04cd
#define RES_Clock_Secs_Image_2 0x0dad04c0
#define RES_Clock_Secs_Image_3 0x0dad04c1
#define RES_Clock_Secs_Image_4 0x0dad04c2
#define RES_Clock_Secs_Image_5 0x0dad04c3
#define RES_Clock_Secs_Image_6 0x0dad04c4
#define RES_Clock_Secs_Image_7 0x0dad04c5
#define RES_Clock_Secs_Image_8 0x0dad04c6
#define RES_Clock_Secs_Image_9 0x0dad04c7
#define RES_Clock_Shadow_Image 0x0dad048f
#define RES_Clock_Small_Image 0x0dad048b
#define RES_Clock_Small_Night_Image 0x0dad048c
#define RES_Clock_SouthAmerica_City_Screen 0x0dad05bd
#define RES_ContextMenu_AddToOnTheGo_String 0x0dad011b
#define RES_ContextMenu_BrowseAlbum_String 0x0dad0119
#define RES_ContextMenu_BrowseArtist_String 0x0dad0118
#define RES_ContextMenu_BrowseCompilation_String 0x0dad011a
#define RES_ContextMenu_Cancel_String 0x0dad011d
#define RES_ContextMenu_Item 0x0dad01cb
#define RES_ContextMenu_Items 0x00000001
#define RES_ContextMenu_Layout 0x0dad01ca
#define RES_ContextMenu_RemoveFromOnTheGo_String 0x0dad011c
#define RES_ContextMenu_Screen 0x0dad01c9
#define RES_ContextMenu_StartGenius_String 0x0dad0117
#define RES_ContextMenu_Title_String 0x0dad011e
#define RES_CoverFlow_AlbumArtist_Text 0x0dad05df
#define RES_CoverFlow_AlbumInfo_Text_Color 0x0dad05d4
#define RES_CoverFlow_AlbumTitle_Text 0x0dad05de
#define RES_CoverFlow_Backside_AlbumArtist_Text 0x0dad05e7
#define RES_CoverFlow_Backside_AlbumInfo_Background 0x0dad05e5
#define RES_CoverFlow_Backside_AlbumTitle_Text 0x0dad05e6
#define RES_CoverFlow_Backside_Background 0x0dad05e4
#define RES_CoverFlow_Backside_Background_Color 0x0dad05d9
#define RES_CoverFlow_Backside_Border_Color 0x0dad05d8
#define RES_CoverFlow_Backside_Info_Text_Color 0x0dad05d7
#define RES_CoverFlow_Backside_List_Background 0x0dad05e8
#define RES_CoverFlow_Backside_Template 0x0dad05e3
#define RES_CoverFlow_Backside_Template_Default 0x0dad05eb
#define RES_CoverFlow_Backside_Text_Color 0x0dad05d6
#define RES_CoverFlow_Backside_Top_Image 0x0dad05da
#define RES_CoverFlow_Backside_Tracks_List 0x0dad05e9
#define RES_CoverFlow_Backside_Tracks_ListItem 0x0dad05ea
#define RES_CoverFlow_Classic_Text_Color 0x0dad05d5
#define RES_CoverFlow_GLESView 0x0dad05dd
#define RES_CoverFlow_Proxy_Image 0x0dad0128
#define RES_CoverFlow_Proxy_Image_iTunesU 0x0dad0129
#define RES_CoverFlow_Screen 0x0dad05ec
#define RES_CoverFlow_Screen_Backside 0x0dad05f2
#define RES_CoverFlow_Screen_BacksideForCapture 0x0dad05f3
#define RES_CoverFlow_Screen_Default 0x0dad05ed
#define RES_CoverFlow_Screen_DefaultNoAlbumInfo 0x0dad05f1
#define RES_CoverFlow_Screen_DefaultNoTextNoStatusBar 0x0dad05f0
#define RES_CoverFlow_Template 0x0dad05dc
#define RES_CoverFlow_Template_Classic 0x0dad05e1
#define RES_CoverFlow_Template_Default 0x0dad05e0
#define RES_CoverFlow_Template_NoText 0x0dad05e2
#define RES_DateTimePicker_Bar 0x0dad0254
#define RES_DateTimePicker_Focus 0x0dad0263
#define RES_DateTimePicker_Selection 0x0dad0255
#define RES_DateTimePicker_Value1 0x0dad0264
#define RES_DateTimePicker_Value2 0x0dad0265
#define RES_DateTimePicker_Value3 0x0dad0266
#define RES_DateTimePicker_Well 0x0dad0256
#define RES_DemoMode_Icon 0x0dad0636
#define RES_DemoMode_Screen 0x0dad063b
#define RES_DemoMode_Screen_Default 0x0dad063c
#define RES_DialogNotice_DetailView 0x0dad0c44
#define RES_DialogNotice_SettingsOptions 0x0dad0c45
#define RES_DialogNotice_View 0x0dad0c43
#define RES_Dialog_Off_String 0x0dad0235
#define RES_Dialog_On_String 0x0dad0234
#define RES_DiskModeImage_ConnectedIcon 0x0dad0dfb
#define RES_DiskModeImage_DisconnectIcon 0x0dad0dfc
#define RES_DiskModeImage_Progress_Empty_Fill 0x0dad0e11
#define RES_DiskModeImage_Progress_Empty_LeftCap 0x0dad0e0f
#define RES_DiskModeImage_Progress_Empty_RightCap 0x0dad0e10
#define RES_DiskModeImage_Progress_Full_Fill 0x0dad0e14
#define RES_DiskModeImage_Progress_Full_LeftCap 0x0dad0e12
#define RES_DiskModeImage_Progress_Full_RightCap 0x0dad0e13
#define RES_DiskModeImage_SyncArrow1 0x0dad0dfd
#define RES_DiskModeImage_SyncArrow11 0x0dad0e02
#define RES_DiskModeImage_SyncArrow13 0x0dad0e03
#define RES_DiskModeImage_SyncArrow15 0x0dad0e04
#define RES_DiskModeImage_SyncArrow17 0x0dad0e05
#define RES_DiskModeImage_SyncArrow19 0x0dad0e06
#define RES_DiskModeImage_SyncArrow21 0x0dad0e07
#define RES_DiskModeImage_SyncArrow23 0x0dad0e08
#define RES_DiskModeImage_SyncArrow25 0x0dad0e09
#define RES_DiskModeImage_SyncArrow27 0x0dad0e0a
#define RES_DiskModeImage_SyncArrow29 0x0dad0e0b
#define RES_DiskModeImage_SyncArrow3 0x0dad0dfe
#define RES_DiskModeImage_SyncArrow31 0x0dad0e0c
#define RES_DiskModeImage_SyncArrow33 0x0dad0e0d
#define RES_DiskModeImage_SyncArrow35 0x0dad0e0e
#define RES_DiskModeImage_SyncArrow5 0x0dad0dff
#define RES_DiskModeImage_SyncArrow7 0x0dad0e00
#define RES_DiskModeImage_SyncArrow9 0x0dad0e01
#define RES_DiskModeImage_SyncIcon 0x0dad0ad1
#define RES_DiskModeLargeFont 0x0dad0035
#define RES_DiskModeSmallFont 0x0dad0036
#define RES_DiskMode_Arrows_Color 0x0dad0df2
#define RES_DiskMode_ConnectedIcon_Image 0x0dad0e17
#define RES_DiskMode_ConnectedIcon_Source 0x0000088d
#define RES_DiskMode_Connected_StatusBar_Bindings 0x0000043b
#define RES_DiskMode_Connected_StatusBar_Source 0x000008af
#define RES_DiskMode_Connected_String 0x0dad0df3
#define RES_DiskMode_Connected_Text1_Source 0x00000897
#define RES_DiskMode_Connected_Text2_Source 0x00000898
#define RES_DiskMode_Detail_Source 0x0000089f
#define RES_DiskMode_DisconnectIcon_Image 0x0dad0e19
#define RES_DiskMode_DisconnectIcon_Source 0x0000088f
#define RES_DiskMode_Disconnected_StatusBar_Bindings 0x00000441
#define RES_DiskMode_Disconnected_StatusBar_Source 0x000008b1
#define RES_DiskMode_Disconnected_Text1_Source 0x000008a5
#define RES_DiskMode_Disconnected_Text2_Source 0x000008a6
#define RES_DiskMode_EjectingPleaseWait_String 0x0dad0df7
#define RES_DiskMode_EjectingYouMayDisconnect_String 0x0dad0df8
#define RES_DiskMode_Loading_StatusBar_Bindings 0x00000444
#define RES_DiskMode_Loading_StatusBar_Source 0x000008b2
#define RES_DiskMode_Loading_String 0x0dad0df9
#define RES_DiskMode_Loading_Text1_Source 0x000008ac
#define RES_DiskMode_PleaseWait_String 0x0dad0df6
#define RES_DiskMode_Progress_Source 0x00000892
#define RES_DiskMode_Progress_View 0x0dad0e1c
#define RES_DiskMode_Screen 0x0dad0e21
#define RES_DiskMode_ScreenLayout_Connected 0x0dad0e22
#define RES_DiskMode_ScreenLayout_Connected_Instances 0x000001c1
#define RES_DiskMode_ScreenLayout_Disconnected 0x0dad0e24
#define RES_DiskMode_ScreenLayout_Disconnected_Instances 0x000001c3
#define RES_DiskMode_ScreenLayout_Loading 0x0dad0e25
#define RES_DiskMode_ScreenLayout_Loading_Instances 0x000001c4
#define RES_DiskMode_ScreenLayout_Synchronizing 0x0dad0e23
#define RES_DiskMode_ScreenLayout_Synchronizing_Instances 0x000001c2
#define RES_DiskMode_SyncArrows_Image 0x0dad0e18
#define RES_DiskMode_SyncArrows_Source 0x0000088e
#define RES_DiskMode_SyncIcon_Image 0x0dad0e16
#define RES_DiskMode_SyncIcon_Source 0x0000088c
#define RES_DiskMode_Synchronizing_StatusBar_Bindings 0x0000043e
#define RES_DiskMode_Synchronizing_StatusBar_Source 0x000008b0
#define RES_DiskMode_Synchronizing_String 0x0dad0df5
#define RES_DiskMode_Text1 0x0dad0e1a
#define RES_DiskMode_Text1_Source 0x00000890
#define RES_DiskMode_Text2 0x0dad0e1b
#define RES_DiskMode_Text2_Source 0x00000891
#define RES_DiskMode_Text_Color 0x0dad0df1
#define RES_DiskMode_Title_Source 0x0000089e
#define RES_DiskMode_UseiTunesToEject_String 0x0dad0df4
#define RES_DiskMode_View 0x0dad0e15
#define RES_DiskMode_View_Connected 0x0dad0e1d
#define RES_DiskMode_View_Disconnected 0x0dad0e1f
#define RES_DiskMode_View_Loading 0x0dad0e20
#define RES_DiskMode_View_Synchronizing 0x0dad0e1e
#define RES_DiskMode_iPod 0x0dad0dfa
#define RES_EUVolumeDialog_Caption_Source 0x0000072d
#define RES_EUVolumeDialog_Choices_Source 0x0000072e
#define RES_EUVolumeDialog_Main_Source 0x0000072c
#define RES_EUVolumeDialog_Title_Source 0x000007bb
#define RES_Events_Event_Attendees 0x0dad0380
#define RES_Events_Event_Attendees_Header 0x0dad037f
#define RES_Events_Event_Date 0x0dad037a
#define RES_Events_Event_Date_Header 0x0dad0379
#define RES_Events_Event_Location 0x0dad037e
#define RES_Events_Event_Location_Header 0x0dad037d
#define RES_Events_Event_Notes 0x0dad0382
#define RES_Events_Event_Notes_Header 0x0dad0381
#define RES_Events_Event_Summary 0x0dad0378
#define RES_Events_Event_Summary_Header 0x0dad0377
#define RES_Events_Event_Time 0x0dad037c
#define RES_Events_Event_Time_Header 0x0dad037b
#define RES_Events_Template 0x0dad0376
#define RES_Events_Template_Default 0x0dad0384
#define RES_ExtrasMenu_Alarms_Item 0x0dad01d0
#define RES_ExtrasMenu_Alarms_Layout 0x0dad01d7
#define RES_ExtrasMenu_Calendars_Item 0x0dad01ce
#define RES_ExtrasMenu_Calendars_Layout 0x0dad01e0
#define RES_ExtrasMenu_Clocks_Item 0x0dad01cd
#define RES_ExtrasMenu_Clocks_Layout 0x0dad01f0
#define RES_ExtrasMenu_Contacts_Item 0x0dad01cf
#define RES_ExtrasMenu_Contacts_Layout 0x0dad01dd
#define RES_ExtrasMenu_Debug_Item 0x0dad01d5
#define RES_ExtrasMenu_Games_Item 0x0dad01d1
#define RES_ExtrasMenu_Games_Layout 0x0dad01dc
#define RES_ExtrasMenu_Items 0x00000002
#define RES_ExtrasMenu_Layout 0x0dad01d6
#define RES_ExtrasMenu_Lock_Layout 0x0dad01e8
#define RES_ExtrasMenu_Notes_Item 0x0dad01d2
#define RES_ExtrasMenu_Notes_Layout 0x0dad01e5
#define RES_ExtrasMenu_Screen 0x0dad01cc
#define RES_ExtrasMenu_ScreenLock_Item 0x0dad01d3
#define RES_ExtrasMenu_Stopwatch_Item 0x0dad01d4
#define RES_ExtrasMenu_Stopwatch_Layout 0x0dad01ed
#define RES_ExtrasPreview_Alarms_Image 0x0dad02fb
#define RES_ExtrasPreview_Alarms_Template 0x0dad01da
#define RES_ExtrasPreview_Background_Bindings 0x0dad01d9
#define RES_ExtrasPreview_Background_Image 0x0dad012d
#define RES_ExtrasPreview_Background_View 0x0dad04ce
#define RES_ExtrasPreview_Calendars_Image 0x0dad030b
#define RES_ExtrasPreview_Calendars_Lines_Template 0x0dad01e3
#define RES_ExtrasPreview_Calendars_Template 0x0dad01e1
#define RES_ExtrasPreview_Clocks_Backdrop_Template 0x0dad01f1
#define RES_ExtrasPreview_Clocks_City_Text 0x0dad04d5
#define RES_ExtrasPreview_Clocks_Clock_View 0x0dad04d8
#define RES_ExtrasPreview_Clocks_Date_Text 0x0dad04d7
#define RES_ExtrasPreview_Clocks_Overlay_Image 0x0dad048a
#define RES_ExtrasPreview_Clocks_Region_Text 0x0dad04d6
#define RES_ExtrasPreview_Clocks_Template 0x0dad01f3
#define RES_ExtrasPreview_Contacts_Image 0x0dad026c
#define RES_ExtrasPreview_Contacts_Template 0x0dad01de
#define RES_ExtrasPreview_Games_Caption_Text 0x0dad019e
#define RES_ExtrasPreview_Games_Image 0x0dad019a
#define RES_ExtrasPreview_Games_Image_View 0x0dad019d
#define RES_ExtrasPreview_Games_Template 0x0dad019c
#define RES_ExtrasPreview_Lock_Caption_Template 0x0dad01eb
#define RES_ExtrasPreview_Lock_Template 0x0dad01e9
#define RES_ExtrasPreview_Notes_Image 0x0dad09d7
#define RES_ExtrasPreview_Notes_Template 0x0dad01e6
#define RES_Extras_Screen_NikePlus 0x0dad01f8
#define RES_FirstBoot_Screen 0x0dad082e
#define RES_Font_Bold 0x0dad0000
#define RES_Font_BoldSmall 0x0dad0001
#define RES_Font_RegularSmall 0x0dad0020
#define RES_FullScreenImage_Template 0x0dad06b4
#define RES_Game_Memory_Error_Layout 0x0dad0662
#define RES_Game_Running_Layout 0x0dad0664
#define RES_Game_Screen 0x0dad065e
#define RES_Game_Screen_Layout 0x0dad065f
#define RES_Game_Signing_Error_Layout 0x0dad0661
#define RES_Game_Unknown_Error_Layout 0x0dad0663
#define RES_Game_Version_Error_Layout 0x0dad0660
#define RES_GamesMenu_GameCount_String 0x0dad0640
#define RES_GamesMenu_NeverPlayed_String 0x0dad0641
#define RES_GamesMenu_NoGames_String 0x0dad063e
#define RES_GamesMenu_OneGame_String 0x0dad063f
#define RES_GamesMenu_PlayedOnce_String 0x0dad0642
#define RES_GamesMenu_PlayedTimes_String 0x0dad0643
#define RES_GamesMenu_Title_String 0x0dad063d
#define RES_Games_Menu_Layout 0x0dad065d
#define RES_Games_Menu_Screen 0x0dad065c
#define RES_Games_Proxy_Image 0x0dad0650
#define RES_GeniusMixes_Background_Image 0x0dad073d
#define RES_GeniusMixes_Intro_Screen 0x0dad083b
#define RES_GeniusMixes_Intro_Screen_Default 0x0dad083c
#define RES_GeniusSlider_Slider_View 0x0dad08fe
#define RES_GeniusSlider_Text 0x0dad08fd
#define RES_Genius_Error_Screen 0x0dad020a
#define RES_Genius_Error_Screen_NoGenius 0x0dad020b
#define RES_Genius_Error_Screen_NoGeniusInfoForTrack 0x0dad020f
#define RES_Genius_Intro_Screen 0x0dad0842
#define RES_Genius_Intro_Screen_Default 0x0dad0843
#define RES_Genius_Slider_Endcap_Image 0x0dad08c1
#define RES_Genius_Slider_Fill_Image 0x0dad08c2
#define RES_Genius_Slider_Icon_Image 0x0dad08c3
#define RES_Genius_Slider_Image 0x0dad08c0
#define RES_LockConfirmation_Default_Layout 0x0dad06a9
#define RES_LockConfirmation_Lock_Layout 0x0dad06aa
#define RES_LockConfirmation_Passkey_Layout 0x0dad06ab
#define RES_LockConfirmation_Screen 0x0dad06a8
#define RES_LockScreen_Padlock_Image 0x0dad0671
#define RES_LockScreen_TumblerBgnd_Image 0x0dad0672
#define RES_LockScreen_TumblerDigit0_View 0x0dad0688
#define RES_LockScreen_TumblerDigit1_View 0x0dad0689
#define RES_LockScreen_TumblerDigit2_View 0x0dad068a
#define RES_LockScreen_TumblerDigit3_View 0x0dad068b
#define RES_LockScreen_TumblerFocus_Image 0x0dad0673
#define RES_Lock_Screen 0x0dad06ac
#define RES_Lock_Screen_Confirm_Layout 0x0dad06b0
#define RES_Lock_Screen_Default_Layout 0x0dad06ad
#define RES_Lock_Screen_Enter_Layout 0x0dad06ae
#define RES_Lock_Screen_Incorrect_Layout 0x0dad06b1
#define RES_Lock_Screen_New_Layout 0x0dad06af
#define RES_LockediPod_Default_Layout 0x0dad06a4
#define RES_LockediPod_Incorrect_Layout 0x0dad06a7
#define RES_LockediPod_Locked_Layout 0x0dad06a5
#define RES_LockediPod_Screen 0x0dad06a3
#define RES_LockediPod_Unlock_Layout 0x0dad06a6
#define RES_Lozenge_Left_White_Image 0x0dad0178
#define RES_Lozenge_Middle_White_Image 0x0dad0179
#define RES_Lozenge_Right_White_Image 0x0dad017a
#define RES_MainMenuPreview_Radio_Badge_Image 0x0dad0aa1
#define RES_MainMenuPreview_Radio_Badge_View 0x0dad0aa8
#define RES_MainMenuPreview_Radio_Frequency_Text 0x0dad0aa7
#define RES_MainMenuPreview_Radio_Image 0x0dad0aa2
#define RES_MainMenuPreview_Radio_Image_View 0x0dad0aa6
#define RES_MainMenuPreview_Radio_Template 0x0dad079a
#define RES_MainMenu_Alarms_Item 0x0dad0788
#define RES_MainMenu_Albums_Item 0x0dad0774
#define RES_MainMenu_Artists_Item 0x0dad0773
#define RES_MainMenu_Audiobooks_Item 0x0dad0779
#define RES_MainMenu_Backlight_Image 0x0dad071c
#define RES_MainMenu_Backlight_Item 0x0dad0795
#define RES_MainMenu_Calendars_Item 0x0dad0789
#define RES_MainMenu_Clocks_Item 0x0dad0787
#define RES_MainMenu_Compilations_Item 0x0dad0775
#define RES_MainMenu_Composers_Item 0x0dad0778
#define RES_MainMenu_Contacts_Item 0x0dad078a
#define RES_MainMenu_CoverFlow_Item 0x0dad0770
#define RES_MainMenu_Extras_Item 0x0dad0786
#define RES_MainMenu_Games_Item 0x0dad078b
#define RES_MainMenu_GeniusMixes_Item 0x0dad0771
#define RES_MainMenu_Genres_Item 0x0dad0777
#define RES_MainMenu_Items 0x0000001a
#define RES_MainMenu_Movies_Item 0x0dad077d
#define RES_MainMenu_MusicVideos_Item 0x0dad077f
#define RES_MainMenu_Music_Item 0x0dad076f
#define RES_MainMenu_NikePlus_Item 0x0dad078f
#define RES_MainMenu_Notes_Item 0x0dad078c
#define RES_MainMenu_NowPlaying_Item 0x0dad0797
#define RES_MainMenu_Photos_Item 0x0dad0781
#define RES_MainMenu_Playlists_Item 0x0dad0772
#define RES_MainMenu_Podcasts_Item 0x0dad0784
#define RES_MainMenu_Radio_Item 0x0dad0792
#define RES_MainMenu_Rentals_Item 0x0dad0780
#define RES_MainMenu_ScreenLock_Item 0x0dad078d
#define RES_MainMenu_Search_Item 0x0dad077a
#define RES_MainMenu_Settings_Item 0x0dad0793
#define RES_MainMenu_ShuffleSongs_Item 0x0dad0794
#define RES_MainMenu_Shuffle_Image 0x0dad071b
#define RES_MainMenu_Sleep_Image 0x0dad071d
#define RES_MainMenu_Sleep_Item 0x0dad0796
#define RES_MainMenu_Songs_Item 0x0dad0776
#define RES_MainMenu_Speakers_Item 0x0dad0791
#define RES_MainMenu_Stopwatch_Item 0x0dad078e
#define RES_MainMenu_TVShows_Item 0x0dad077e
#define RES_MainMenu_VideoPlaylists_Item 0x0dad077c
#define RES_MainMenu_Videos_Item 0x0dad077b
#define RES_MainMenu_VoiceMemos_Item 0x0dad0790
#define RES_MainMenu_iTunesU_Item 0x0dad0785
#define RES_MainMenus_Main_Layout 0x0dad0798
#define RES_MainMenus_Main_Radio_Layout 0x0dad0799
#define RES_MainMenus_Main_Screen 0x0dad076e
#define RES_MainMenus_Main_Screen_Backlight 0x0dad07c2
#define RES_MainMenus_Main_Screen_NikePlus 0x0dad079c
#define RES_MainMenus_Main_Screen_Shuffle 0x0dad07c1
#define RES_MainMenus_Main_Screen_Sleep 0x0dad07c3
#define RES_MainMenus_Main_Screen_Speakers 0x0dad07a1
#define RES_MainMenus_Main_Screen_VoiceMemos 0x0dad07a4
#define RES_MainMenus_Music_Screen 0x0dad07c8
#define RES_MediaLists_AlbumCount_String 0x0dad06dd
#define RES_MediaLists_Albums_Screen 0x0dad07ed
#define RES_MediaLists_Albums_String 0x0dad06bb
#define RES_MediaLists_Albums_WithArtistName_Layout 0x0dad07ef
#define RES_MediaLists_Albums_WithTrackCount_Layout 0x0dad07ee
#define RES_MediaLists_AllAlbums_String 0x0dad06cd
#define RES_MediaLists_AllArtists_String 0x0dad06cc
#define RES_MediaLists_AllSongs_String 0x0dad06ce
#define RES_MediaLists_ArtistCount_String 0x0dad06df
#define RES_MediaLists_Artists_Screen 0x0dad07f0
#define RES_MediaLists_Artists_Screen_Default 0x0dad07f1
#define RES_MediaLists_Artists_String 0x0dad06ba
#define RES_MediaLists_AudiobookChapters_Plain_Layout 0x0dad07e4
#define RES_MediaLists_AudiobookChapters_Resume_Item 0x0dad07e5
#define RES_MediaLists_AudiobookChapters_Screen 0x0dad07e3
#define RES_MediaLists_Audiobooks_Screen 0x0dad07e1
#define RES_MediaLists_Audiobooks_String 0x0dad06c5
#define RES_MediaLists_Audiobooks_WithAuthorName_Layout 0x0dad07e2
#define RES_MediaLists_ClearPlaylist_String 0x0dad06f8
#define RES_MediaLists_Composers_Screen 0x0dad07f4
#define RES_MediaLists_Composers_Screen_Default 0x0dad07f5
#define RES_MediaLists_Composers_String 0x0dad06be
#define RES_MediaLists_EpisodeCount_String 0x0dad06e1
#define RES_MediaLists_GeniusMixes_Screen 0x0dad07e6
#define RES_MediaLists_GeniusMixes_Screen_Default 0x0dad07e7
#define RES_MediaLists_GeniusMixes_SingleMix_Layout 0x0dad07e8
#define RES_MediaLists_GeniusMixes_String 0x0dad06cb
#define RES_MediaLists_GeniusPlaylist_Refresh_Item 0x0dad084a
#define RES_MediaLists_GeniusPlaylist_Screen 0x0dad0848
#define RES_MediaLists_GeniusPlaylist_Screen_Default 0x0dad0849
#define RES_MediaLists_Genius_Refresh_Item 0x0dad0846
#define RES_MediaLists_Genius_Save_Item 0x0dad0847
#define RES_MediaLists_Genius_Screen 0x0dad0844
#define RES_MediaLists_Genius_Screen_Default 0x0dad0845
#define RES_MediaLists_Genius_String 0x0dad06ca
#define RES_MediaLists_Genres_Screen 0x0dad07f2
#define RES_MediaLists_Genres_Screen_Default 0x0dad07f3
#define RES_MediaLists_Genres_String 0x0dad06bd
#define RES_MediaLists_MixedVideoTracks_Screen 0x0dad0812
#define RES_MediaLists_MixedVideoTracks_WithSubInfo_Layout 0x0dad0813
#define RES_MediaLists_Movies_Screen 0x0dad0804
#define RES_MediaLists_Movies_String 0x0dad06c0
#define RES_MediaLists_Movies_WithTime_Layout 0x0dad0805
#define RES_MediaLists_Music_Videos_String 0x0dad06c1
#define RES_MediaLists_NestedPlaylists_Clear_Item 0x0dad080a
#define RES_MediaLists_NestedPlaylists_Rows_Item 0x0dad080b
#define RES_MediaLists_NestedPlaylists_Save_Item 0x0dad0809
#define RES_MediaLists_NestedPlaylists_Screen 0x0dad0808
#define RES_MediaLists_NestedPlaylists_Screen_Default 0x0dad080c
#define RES_MediaLists_NestedPlaylists_Screen_OTGDialog 0x0dad080d
#define RES_MediaLists_NoSeason_String 0x0dad06e6
#define RES_MediaLists_OnTheGo_String 0x0dad06f6
#define RES_MediaLists_OneAlbum_String 0x0dad06de
#define RES_MediaLists_OneArtist_String 0x0dad06e0
#define RES_MediaLists_OneEpisode_String 0x0dad06e2
#define RES_MediaLists_OnePhoto_String 0x0dad06ea
#define RES_MediaLists_OnePlaylist_String 0x0dad06d9
#define RES_MediaLists_OnePodcast_String 0x0dad06d7
#define RES_MediaLists_OneSeason_String 0x0dad06e4
#define RES_MediaLists_OneSong_String 0x0dad06d5
#define RES_MediaLists_OneVideo_String 0x0dad06da
#define RES_MediaLists_PhotoCount_String 0x0dad06eb
#define RES_MediaLists_PlaylistCount_String 0x0dad06d8
#define RES_MediaLists_Playlists_Screen 0x0dad0806
#define RES_MediaLists_Playlists_Screen_Default 0x0dad0807
#define RES_MediaLists_Playlists_String 0x0dad06c3
#define RES_MediaLists_PodcastCount_String 0x0dad06d6
#define RES_MediaLists_PodcastEpisodes_Plain_Layout 0x0dad07f9
#define RES_MediaLists_PodcastEpisodes_Screen 0x0dad07f8
#define RES_MediaLists_Podcasts_Screen 0x0dad07f6
#define RES_MediaLists_Podcasts_String 0x0dad06c6
#define RES_MediaLists_Podcasts_WithEpisodeCount_Layout 0x0dad07f7
#define RES_MediaLists_Refresh_String 0x0dad0710
#define RES_MediaLists_Rentals_Screen 0x0dad0810
#define RES_MediaLists_Rentals_Screen_Default 0x0dad0811
#define RES_MediaLists_Rentals_String 0x0dad06c9
#define RES_MediaLists_Resume_String 0x0dad06c8
#define RES_MediaLists_SavePlaylist_String 0x0dad06f7
#define RES_MediaLists_SeasonCount_String 0x0dad06e3
#define RES_MediaLists_Season_String 0x0dad06e5
#define RES_MediaLists_SecondCount_String 0x0dad06e9
#define RES_MediaLists_SongCount_String 0x0dad06d4
#define RES_MediaLists_Songs_Plain_Layout 0x0dad07ea
#define RES_MediaLists_Songs_Screen 0x0dad07e9
#define RES_MediaLists_Songs_String 0x0dad06bc
#define RES_MediaLists_Songs_WithArtistAndArtwork_Layout 0x0dad07ec
#define RES_MediaLists_Songs_WithArtist_Layout 0x0dad07eb
#define RES_MediaLists_TVEpisodes_Plain_Layout 0x0dad0803
#define RES_MediaLists_TVEpisodes_Screen 0x0dad0802
#define RES_MediaLists_TVSeasons_Screen 0x0dad0800
#define RES_MediaLists_TVSeasons_Screen_Default 0x0dad0801
#define RES_MediaLists_TVShows_Screen 0x0dad07fe
#define RES_MediaLists_TVShows_String 0x0dad06bf
#define RES_MediaLists_TVShows_WithEpisodeCount_Layout 0x0dad07ff
#define RES_MediaLists_UnknownAlbum_String 0x0dad06ef
#define RES_MediaLists_UnknownArtist_String 0x0dad06ee
#define RES_MediaLists_UnknownReleaseDate_String 0x0dad06e7
#define RES_MediaLists_UnknownTrack_String 0x0dad06f0
#define RES_MediaLists_Unknown_String 0x0dad06e8
#define RES_MediaLists_VariousArtists_String 0x0dad06f4
#define RES_MediaLists_VideoCount_String 0x0dad06db
#define RES_MediaLists_VideoPlaylists_Screen 0x0dad080e
#define RES_MediaLists_VideoPlaylists_Screen_Default 0x0dad080f
#define RES_MediaLists_VideoPlaylists_String 0x0dad06c4
#define RES_MediaLists_iTunesUEpisodes_Plain_Layout 0x0dad07fd
#define RES_MediaLists_iTunesUEpisodes_Screen 0x0dad07fc
#define RES_MediaLists_iTunesU_Screen 0x0dad07fa
#define RES_MediaLists_iTunesU_String 0x0dad06c7
#define RES_MediaLists_iTunesU_WithEpisodeCount_Layout 0x0dad07fb
#define RES_MediaMenuPreview_Bindings 0x0dad01be
#define RES_MediaMenuPreview_Caption_Text 0x0dad01bb
#define RES_MediaMenuPreview_Detail2_Text 0x0dad01bd
#define RES_MediaMenuPreview_Detail_Text 0x0dad01bc
#define RES_MediaMenuPreview_Image_View 0x0dad01ba
#define RES_MediaMenuPreview_Template 0x0dad01b9
#define RES_MediaStatus_AudioSelected_Bitmap 0x0dad0716
#define RES_MediaStatus_Audio_Bitmap 0x0dad0717
#define RES_MediaStatus_VideoSelected_Bitmap 0x0dad0714
#define RES_MediaStatus_Video_Bitmap 0x0dad0715
#define RES_Media_AlbumsProxy_Image 0x0dad071f
#define RES_Media_AllAlbumsProxy_Image 0x0dad071e
#define RES_Media_ArtistsProxy_Image 0x0dad0720
#define RES_Media_AudioBooksProxy_Image 0x0dad0722
#define RES_Media_AudioProxy_Image 0x0dad0721
#define RES_Media_DocumentsProxy_Image 0x0dad0723
#define RES_Media_Genius_Large_Image 0x0dad0734
#define RES_Media_Genius_Normal_Image 0x0dad0732
#define RES_Media_Genius_Refresh_Hi_Image 0x0dad0736
#define RES_Media_Genius_Refresh_Image 0x0dad0735
#define RES_Media_Genius_Selected_Image 0x0dad0733
#define RES_Media_MusicVideosProxy_Image 0x0dad0724
#define RES_Media_NowPlayingIcon_Playlist_Black_Image 0x0dad072e
#define RES_Media_NowPlayingIcon_Playlist_White_Image 0x0dad072f
#define RES_Media_OTGPlaylist_Image 0x0dad072b
#define RES_Media_PhotosProxy_Image 0x0dad0725
#define RES_Media_PlaylistsProxy_Image 0x0dad0726
#define RES_Media_PodcastsProxy_Image 0x0dad0727
#define RES_Media_SearchProxy_Image 0x0dad0728
#define RES_Media_TVShowsProxy_Image 0x0dad0729
#define RES_Media_VideoStatusIcon_Image 0x0dad0730
#define RES_Media_VideoStatusIcon_White_Image 0x0dad0731
#define RES_Media_VideosProxy_Image 0x0dad072a
#define RES_MenuPreview_Artwork_Bindings 0x0dad01c3
#define RES_MenuPreview_Artwork_Template 0x0dad01c1
#define RES_MenuPreview_Artwork_View 0x0dad01c2
#define RES_Menu_CheckedSelected_Bitmap 0x0dad0c09
#define RES_Menu_Checked_Bitmap 0x0dad0c08
#define RES_Menu_Chevron_Bitmap 0x0dad0125
#define RES_Menu_PlayingSelected_Bitmap 0x0dad072d
#define RES_Menu_Playing_Bitmap 0x0dad072c
#define RES_MusicMenu_Albums_Item 0x0dad07cd
#define RES_MusicMenu_Artists_Item 0x0dad07cc
#define RES_MusicMenu_Audiobooks_Item 0x0dad07d3
#define RES_MusicMenu_Compilations_Item 0x0dad07ce
#define RES_MusicMenu_Composers_Item 0x0dad07d2
#define RES_MusicMenu_CoverFlow_Item 0x0dad07c9
#define RES_MusicMenu_GeniusMixes_Item 0x0dad07ca
#define RES_MusicMenu_Genres_Item 0x0dad07d1
#define RES_MusicMenu_Items 0x0000001b
#define RES_MusicMenu_Layout 0x0dad07d5
#define RES_MusicMenu_Playlists_Item 0x0dad07cb
#define RES_MusicMenu_Radio_Item 0x0dad07d0
#define RES_MusicMenu_Search_Item 0x0dad07d4
#define RES_MusicMenu_Songs_Item 0x0dad07cf
#define RES_MusicMenu_Songs_Layout 0x0dad07dc
#define RES_NikePlusBackground_Template 0x0dad01f9
#define RES_NikePlus_Apple_Icon_Template 0x0dad079f
#define RES_NikePlus_Swoosh_Icon_Template 0x0dad079d
#define RES_NoContent_Screen 0x0dad0763
#define RES_NoContent_Screen_NoAudiobooks 0x0dad0767
#define RES_NoContent_Screen_NoMovies 0x0dad0769
#define RES_NoContent_Screen_NoMusic 0x0dad0764
#define RES_NoContent_Screen_NoMusicVideos 0x0dad076a
#define RES_NoContent_Screen_NoPhotos 0x0dad076b
#define RES_NoContent_Screen_NoPlaylists 0x0dad076c
#define RES_NoContent_Screen_NoPodcasts 0x0dad0766
#define RES_NoContent_Screen_NoRentals 0x0dad076d
#define RES_NoContent_Screen_NoTVShows 0x0dad0768
#define RES_NoContent_Screen_NoVideos 0x0dad0765
#define RES_NoPhotosMenu_Items 0x0000003b
#define RES_No_Content_Albums_Small_Image 0x0dad012f
#define RES_No_Content_AudioBooks_Small_Image 0x0dad0130
#define RES_No_Content_Audiobooks_Preview_Image 0x0dad0137
#define RES_No_Content_Contacts_Preview_Image 0x0dad0138
#define RES_No_Content_Movies_Preview_Image 0x0dad0139
#define RES_No_Content_MusicVideos_Small_Image 0x0dad0131
#define RES_No_Content_Music_Preview_Image 0x0dad0136
#define RES_No_Content_Music_Video_Preview_Image 0x0dad013a
#define RES_No_Content_Notes_Preview_Image 0x0dad013b
#define RES_No_Content_Photo_Preview_Image 0x0dad013c
#define RES_No_Content_Playlist_Preview_Image 0x0dad013d
#define RES_No_Content_Podcast_Preview_Image 0x0dad013e
#define RES_No_Content_Podcasts_Small_Image 0x0dad0132
#define RES_No_Content_TVShow_Preview_Image 0x0dad0140
#define RES_No_Content_TVShows_Small_Image 0x0dad0134
#define RES_No_Content_Videos_Small_Image 0x0dad0135
#define RES_No_Content_iTunesU_Preview_Image 0x0dad013f
#define RES_No_Content_iTunesU_Small_Image 0x0dad0133
#define RES_No_Photos_Screen 0x0dad0a44
#define RES_No_Photos_Screen_Default 0x0dad0a45
#define RES_Notes_Contents_Screen 0x0dad09fc
#define RES_Notes_Contents_Screen_Alt 0x0dad09fe
#define RES_Notes_Contents_Screen_Alt_Default 0x0dad09ff
#define RES_Notes_Contents_Screen_Default 0x0dad09fd
#define RES_Notes_Image_Screen 0x0dad0a00
#define RES_Notes_Image_Screen_Default 0x0dad0a01
#define RES_Notes_Image_Screen_Error 0x0dad0a02
#define RES_Notes_Instructions_Screen 0x0dad0a03
#define RES_Notes_Instructions_Screen_Default 0x0dad0a04
#define RES_Notes_List_Screen 0x0dad09f8
#define RES_Notes_List_Screen_Alt 0x0dad09fa
#define RES_Notes_List_Screen_Alt_Default 0x0dad09fb
#define RES_Notes_List_Screen_Default 0x0dad09f9
#define RES_NowPlaying_Animated_Image 0x0dad08c6
#define RES_NowPlaying_Battery_ImageView 0x0dad08d3
#define RES_NowPlaying_Black_FF_Image 0x0dad0870
#define RES_NowPlaying_Black_Pause_Image 0x0dad086b
#define RES_NowPlaying_Black_Play_Image 0x0dad086c
#define RES_NowPlaying_Black_Record_Image 0x0dad086d
#define RES_NowPlaying_Black_Rew_Image 0x0dad0871
#define RES_NowPlaying_Black_Volume_Locked_Image 0x0dad088c
#define RES_NowPlaying_Blue_Dot_Image 0x0dad087e
#define RES_NowPlaying_Blue_Star_Image 0x0dad087d
#define RES_NowPlaying_ChapterArt_BackgroundImage_View 0x0dad092d
#define RES_NowPlaying_Chaptermark_Image 0x0dad08a4
#define RES_NowPlaying_Classic_Repeat_Image 0x0dad0869
#define RES_NowPlaying_Classic_Repeat_Once_Image 0x0dad086a
#define RES_NowPlaying_Classic_Shuffle_Image 0x0dad0868
#define RES_NowPlaying_Dot_Image 0x0dad0889
#define RES_NowPlaying_Genius_Icon 0x0dad08bf
#define RES_NowPlaying_Genius_Template 0x0dad08fc
#define RES_NowPlaying_Idle_Battery_0_Image 0x0dad0899
#define RES_NowPlaying_Idle_Battery_1_Image 0x0dad089a
#define RES_NowPlaying_Idle_Battery_2_Image 0x0dad089b
#define RES_NowPlaying_Idle_Battery_3_Image 0x0dad089c
#define RES_NowPlaying_Idle_Battery_4_Image 0x0dad089d
#define RES_NowPlaying_Idle_Battery_5_Image 0x0dad089e
#define RES_NowPlaying_Idle_Battery_6_Image 0x0dad089f
#define RES_NowPlaying_Idle_Battery_7_Image 0x0dad08a0
#define RES_NowPlaying_Idle_Colon_Image 0x0dad0898
#define RES_NowPlaying_Idle_Digit_0_Image 0x0dad088e
#define RES_NowPlaying_Idle_Digit_1_Image 0x0dad088f
#define RES_NowPlaying_Idle_Digit_2_Image 0x0dad0890
#define RES_NowPlaying_Idle_Digit_3_Image 0x0dad0891
#define RES_NowPlaying_Idle_Digit_4_Image 0x0dad0892
#define RES_NowPlaying_Idle_Digit_5_Image 0x0dad0893
#define RES_NowPlaying_Idle_Digit_6_Image 0x0dad0894
#define RES_NowPlaying_Idle_Digit_7_Image 0x0dad0895
#define RES_NowPlaying_Idle_Digit_8_Image 0x0dad0896
#define RES_NowPlaying_Idle_Digit_9_Image 0x0dad0897
#define RES_NowPlaying_Idle_Layout 0x0dad098a
#define RES_NowPlaying_Idle_Lock_Image 0x0dad08a1
#define RES_NowPlaying_Idle_Play_Image 0x0dad08a2
#define RES_NowPlaying_Idle_Radio_Image 0x0dad08a3
#define RES_NowPlaying_Idle_Screen 0x0dad0989
#define RES_NowPlaying_Idle_Template 0x0dad0925
#define RES_NowPlaying_Large_Blue_Star_Image 0x0dad0888
#define RES_NowPlaying_Large_Shuffle_Image 0x0dad087f
#define RES_NowPlaying_Music_Background_Template 0x0dad08c4
#define RES_NowPlaying_Music_Background_Template_Default 0x0dad08d0
#define RES_NowPlaying_Overlay_Image 0x0dad0864
#define RES_NowPlaying_Paused_Image 0x0dad087b
#define RES_NowPlaying_ProgressBar_Active_Background_Image 0x0dad0882
#define RES_NowPlaying_ProgressBar_Active_Fill_Image 0x0dad0883
#define RES_NowPlaying_ProgressBar_Active_Fill_Orange_Image 0x0dad0884
#define RES_NowPlaying_ProgressBar_Growth_Image 0x0dad0876
#define RES_NowPlaying_ProgressBar_Inactive_Background_Image 0x0dad0880
#define RES_NowPlaying_ProgressBar_Inactive_Fill_Image 0x0dad0881
#define RES_NowPlaying_ProgressBar_LeftEndcap_Image 0x0dad0874
#define RES_NowPlaying_ProgressBar_RightEndcap_Image 0x0dad0875
#define RES_NowPlaying_ProgressBar_Scrub_Image 0x0dad0885
#define RES_NowPlaying_ProgressFill_Growth_Image 0x0dad0879
#define RES_NowPlaying_ProgressFill_LeftEndcap_Image 0x0dad0877
#define RES_NowPlaying_ProgressFill_RightEndcap_Image 0x0dad0878
#define RES_NowPlaying_Rating_Star_View 0x0dad08fa
#define RES_NowPlaying_Rating_Template 0x0dad08f9
#define RES_NowPlaying_Rental_Warning_Overlay_Fill 0x0dad08be
#define RES_NowPlaying_Rental_Warning_Overlay_Left 0x0dad08bc
#define RES_NowPlaying_Rental_Warning_Overlay_Right 0x0dad08bd
#define RES_NowPlaying_Repeat_Image 0x0dad0866
#define RES_NowPlaying_Repeat_Once_Image 0x0dad0867
#define RES_NowPlaying_Screen 0x0dad096c
#define RES_NowPlaying_Screen_ChapterArt 0x0dad0977
#define RES_NowPlaying_Screen_ExtraInfo 0x0dad0974
#define RES_NowPlaying_Screen_ExtraInfoLoadFailed 0x0dad0976
#define RES_NowPlaying_Screen_ExtraInfoLoading 0x0dad0975
#define RES_NowPlaying_Screen_Genius 0x0dad0972
#define RES_NowPlaying_Screen_Initial 0x0dad096d
#define RES_NowPlaying_Screen_Progress 0x0dad096e
#define RES_NowPlaying_Screen_Rating 0x0dad0970
#define RES_NowPlaying_Screen_Scrub 0x0dad0971
#define RES_NowPlaying_Screen_Shuffle 0x0dad0973
#define RES_NowPlaying_Screen_TVOutAsk 0x0dad0967
#define RES_NowPlaying_Screen_TVOut_ConnectCable 0x0dad096a
#define RES_NowPlaying_Screen_Video_Brightness 0x0dad097e
#define RES_NowPlaying_Screen_Video_Caption 0x0dad097a
#define RES_NowPlaying_Screen_Video_Default 0x0dad0978
#define RES_NowPlaying_Screen_Video_Progress 0x0dad097b
#define RES_NowPlaying_Screen_Video_RentalWarning 0x0dad097f
#define RES_NowPlaying_Screen_Video_Scrub 0x0dad097c
#define RES_NowPlaying_Screen_Video_StatusBar 0x0dad0979
#define RES_NowPlaying_Screen_Video_TVOut 0x0dad0980
#define RES_NowPlaying_Screen_Video_Volume 0x0dad097d
#define RES_NowPlaying_Screen_Volume 0x0dad096f
#define RES_NowPlaying_Scrub_Image 0x0dad087a
#define RES_NowPlaying_ShuffleAlbums_String 0x0dad0854
#define RES_NowPlaying_ShuffleOff_String 0x0dad0852
#define RES_NowPlaying_ShuffleSelector_Template 0x0dad0900
#define RES_NowPlaying_ShuffleSelector_Template_Default 0x0dad0903
#define RES_NowPlaying_ShuffleSongs_String 0x0dad0853
#define RES_NowPlaying_Shuffle_Image 0x0dad0865
#define RES_NowPlaying_Small_Grey_Star_Image 0x0dad0887
#define RES_NowPlaying_Small_White_Star_Image 0x0dad0886
#define RES_NowPlaying_Star_Image 0x0dad087c
#define RES_NowPlaying_StatusBarWhite_Template 0x0dad05ee
#define RES_NowPlaying_StatusBarWhite_Template_Default 0x0dad05ef
#define RES_NowPlaying_StatusBar_Image 0x0dad0863
#define RES_NowPlaying_TrackCount_String 0x0dad0855
#define RES_NowPlaying_White_Background_View 0x0dad08c5
#define RES_NowPlaying_White_FF_Image 0x0dad0872
#define RES_NowPlaying_White_Pause_Image 0x0dad086e
#define RES_NowPlaying_White_Play_Image 0x0dad086f
#define RES_NowPlaying_White_Progress_LeftPlaceholder_View 0x0dad0905
#define RES_NowPlaying_White_Progress_RightPlaceholder_View 0x0dad0906
#define RES_NowPlaying_White_Progress_Template 0x0dad0904
#define RES_NowPlaying_White_Progress_TimeElapsed_View 0x0dad0909
#define RES_NowPlaying_White_Progress_TimeRemaining_View 0x0dad0908
#define RES_NowPlaying_White_Progress_View 0x0dad0907
#define RES_NowPlaying_White_Repeat_ImageView 0x0dad08c8
#define RES_NowPlaying_White_Rew_Image 0x0dad0873
#define RES_NowPlaying_White_Scrub_LeftPlaceholder_View 0x0dad090c
#define RES_NowPlaying_White_Scrub_RightPlaceholder_View 0x0dad090d
#define RES_NowPlaying_White_Scrub_Template 0x0dad090b
#define RES_NowPlaying_White_Scrub_TimeElapsed_View 0x0dad090f
#define RES_NowPlaying_White_Scrub_TimeRemaining_View 0x0dad0910
#define RES_NowPlaying_White_Scrub_View 0x0dad090e
#define RES_NowPlaying_White_Shuffle_ImageView 0x0dad08c9
#define RES_NowPlaying_White_VolumeLeft_ImageView 0x0dad0915
#define RES_NowPlaying_White_VolumeRight_ImageView 0x0dad0916
#define RES_NowPlaying_White_Volume_High_Image 0x0dad088b
#define RES_NowPlaying_White_Volume_Locked_Image 0x0dad088d
#define RES_NowPlaying_White_Volume_Low_Image 0x0dad088a
#define RES_NowPlaying_White_Volume_ProgressView 0x0dad0914
#define RES_NowPlaying_White_Volume_Template 0x0dad0912
#define RES_OnTheGo_Instructions_Screen 0x0dad0814
#define RES_OnTheGo_Instructions_Screen_Default 0x0dad0815
#define RES_OptionBar_Black_Thumb_Center_Image 0x0dad018b
#define RES_OptionBar_Black_Thumb_LeftCap_Image 0x0dad018a
#define RES_OptionBar_Black_Thumb_RightCap_Image 0x0dad018c
#define RES_OptionBar_Black_Well_Center_Image 0x0dad0188
#define RES_OptionBar_Black_Well_LeftCap_Image 0x0dad0187
#define RES_OptionBar_Black_Well_RightCap_Image 0x0dad0189
#define RES_OptionBar_NowPlaying_Thumb_Center_Image 0x0dad0191
#define RES_OptionBar_NowPlaying_Thumb_LeftCap_Image 0x0dad0190
#define RES_OptionBar_NowPlaying_Thumb_RightCap_Image 0x0dad0192
#define RES_OptionBar_NowPlaying_Well_Center_Image 0x0dad018e
#define RES_OptionBar_NowPlaying_Well_LeftCap_Image 0x0dad018d
#define RES_OptionBar_NowPlaying_Well_RightCap_Image 0x0dad018f
#define RES_OptionBar_White_Thumb_Center_Image 0x0dad0185
#define RES_OptionBar_White_Thumb_LeftCap_Image 0x0dad0184
#define RES_OptionBar_White_Thumb_RightCap_Image 0x0dad0186
#define RES_OptionBar_White_Well_Center_Image 0x0dad0182
#define RES_OptionBar_White_Well_LeftCap_Image 0x0dad0181
#define RES_OptionBar_White_Well_RightCap_Image 0x0dad0183
#define RES_Page_White_Active_Image 0x0dad025e
#define RES_Page_White_Inactive_Image 0x0dad025d
#define RES_PhotoBrowse_Screen 0x0dad0a56
#define RES_PhotosMenu_Album_Item 0x0dad0a43
#define RES_PhotosMenu_AllPhotos_Item 0x0dad0a41
#define RES_PhotosMenu_Items 0x0000003a
#define RES_PhotosMenu_Layout 0x0dad0a40
#define RES_PhotosMenu_Screen 0x0dad0a3f
#define RES_PhotosMenu_Settings_Item 0x0dad0a42
#define RES_PhotosSettings_Screen 0x0dad0a46
#define RES_Photos_All_Photos_Browse_String 0x0dad0a12
#define RES_Photos_All_Photos_Menu_String 0x0dad0a0f
#define RES_Photos_SettingsMenu 0x0dad0a47
#define RES_Photos_Slideshow_Top_Strip 0x0dad0a36
#define RES_Playlist_Folder_Icon 0x0dad073c
#define RES_Playlist_Genius_Icon 0x0dad0737
#define RES_Playlist_Genius_Icon_Hi 0x0dad0738
#define RES_Playlist_Regular_Icon 0x0dad073b
#define RES_Playlist_Saved_Genius_Icon 0x0dad0739
#define RES_Playlist_Smart_Icon 0x0dad073a
#define RES_Podcasts_spacer_Image 0x0dad0718
#define RES_Podcasts_video_solo_Image 0x0dad0719
#define RES_Podcasts_video_white_solo_Image 0x0dad071a
#define RES_PreviewArea_MainMenu_Backlight_Template 0x0dad074f
#define RES_PreviewArea_MainMenu_Shuffle_Template 0x0dad074a
#define RES_PreviewArea_MainMenu_Sleep_Template 0x0dad0754
#define RES_PreviewArea_Shadow_Image 0x0dad012e
#define RES_QuickScroll_123 0x0dad01ac
#define RES_QuickScroll_Background 0x0dad01ab
#define RES_QuickScroll_Font 0x0dad0007
#define RES_QuickScroll_Template 0x0dad01aa
#define RES_QuickScroll_Text 0x0dad01ad
#define RES_QuickScroll_Text_Color 0x0dad00d0
#define RES_RadioRegion_Americas_String 0x0dad0bb5
#define RES_RadioRegion_Asia_String 0x0dad0bb6
#define RES_RadioRegion_Australia_String 0x0dad0bb7
#define RES_RadioRegion_Europe_String 0x0dad0bb8
#define RES_RadioRegion_Japan_String 0x0dad0bb9
#define RES_Radio_Bottom_Background_Image 0x0dad0a88
#define RES_Radio_Bottom_Bar_Image 0x0dad0a87
#define RES_Radio_Current_Image 0x0dad0a97
#define RES_Radio_Digit_0_Image 0x0dad0a8b
#define RES_Radio_Digit_1_Image 0x0dad0a8c
#define RES_Radio_Digit_2_Image 0x0dad0a8d
#define RES_Radio_Digit_3_Image 0x0dad0a8e
#define RES_Radio_Digit_4_Image 0x0dad0a8f
#define RES_Radio_Digit_5_Image 0x0dad0a90
#define RES_Radio_Digit_6_Image 0x0dad0a91
#define RES_Radio_Digit_7_Image 0x0dad0a92
#define RES_Radio_Digit_8_Image 0x0dad0a93
#define RES_Radio_Digit_9_Image 0x0dad0a94
#define RES_Radio_Digit_Period_Image 0x0dad0a95
#define RES_Radio_MHz_Image 0x0dad0a98
#define RES_Radio_Preset_Image 0x0dad0a96
#define RES_Radio_Scanning_1_Image 0x0dad0a99
#define RES_Radio_Scanning_2_Image 0x0dad0a9a
#define RES_Radio_Scanning_3_Image 0x0dad0a9b
#define RES_Radio_Scanning_4_Image 0x0dad0a9c
#define RES_Radio_Scanning_5_Image 0x0dad0a9d
#define RES_Radio_Scanning_6_Image 0x0dad0a9e
#define RES_Radio_Scanning_7_Image 0x0dad0a9f
#define RES_Radio_Screen 0x0dad0abe
#define RES_Radio_Screen_Default_Layout 0x0dad0abf
#define RES_Radio_Screen_TuningJapan_Layout 0x0dad0ac1
#define RES_Radio_Screen_Tuning_Layout 0x0dad0ac0
#define RES_Radio_Screen_Volume_Layout 0x0dad0ac2
#define RES_Radio_Signal_Indicator_Light_Image 0x0dad0aa0
#define RES_Radio_Ticks_Image 0x0dad0a89
#define RES_Radio_Ticks_Japan_Image 0x0dad0a8a
#define RES_RemoteUI_Icon_Apple 0x0dad0acb
#define RES_RemoteUI_Screen 0x0dad0adb
#define RES_RemoteUI_Screen_DisplayImage 0x0dad0add
#define RES_RemoteUI_Screen_Main 0x0dad0adc
#define RES_RentalError_Notification_Screen 0x0dad09d3
#define RES_RentalError_Notification_Screen_Default 0x0dad09d4
#define RES_RentalInfo_Screen 0x0dad09be
#define RES_RentalInfo_Screen_Default 0x0dad09bf
#define RES_RentalInfo_Screen_ExpiresToday 0x0dad09c3
#define RES_RentalInfo_Screen_ExpiringSoon 0x0dad09c1
#define RES_RentalInfo_Screen_NoAlbumArt_Default 0x0dad09c0
#define RES_RentalInfo_Screen_NoAlbumArt_ExpiresToday 0x0dad09c4
#define RES_RentalInfo_Screen_NoAlbumArt_ExpiringSoon 0x0dad09c2
#define RES_RentalInfo_White_Background_View 0x0dad09ae
#define RES_Search_InputArea_Left_View 0x0dad0dda
#define RES_Search_InputArea_Right_View 0x0dad0ddb
#define RES_Search_Input_Text 0x0dad0ddc
#define RES_Search_Keyboard 0x0dad0ddd
#define RES_Search_Keyboard_Template 0x0dad0dd7
#define RES_Search_Main_Screen 0x0dad0ddf
#define RES_Search_Main_Screen_NoKeyboard 0x0dad0de1
#define RES_Search_Main_Screen_WithKeyboard 0x0dad0de2
#define RES_Search_Main_Screen_WithKeyboardNow 0x0dad0de3
#define RES_Search_Overlay_Left_View 0x0dad0dd8
#define RES_Search_Overlay_Right_View 0x0dad0dd9
#define RES_SettingsInfo_Template_Brightness_Layout 0x0dad0c39
#define RES_SettingsInfo_Template_Legal_Layout 0x0dad0c40
#define RES_SettingsList_Shadow_View 0x0dad01b5
#define RES_SettingsList_Template 0x0dad01b2
#define RES_SettingsList_Template_FullWidth 0x0dad01b6
#define RES_SettingsList_Template_HalfWidth 0x0dad01b7
#define RES_SettingsList_Template_PartialWidth 0x0dad01b8
#define RES_SettingsList_View 0x0dad01b3
#define RES_SettingsMenu_AboutWithAccessory_Screen_Accessory_Layout 0x0dad0b74
#define RES_SettingsMenu_AboutWithAccessory_Screen_Basic_Layout 0x0dad0b73
#define RES_SettingsMenu_AboutWithAccessory_Screen_Capacity_Layout 0x0dad0b71
#define RES_SettingsMenu_AboutWithAccessory_Screen_Count_Layout 0x0dad0b72
#define RES_SettingsMenu_About_Item 0x0dad0c6b
#define RES_SettingsMenu_About_Screen_Basic_Layout 0x0dad0b6f
#define RES_SettingsMenu_About_Screen_Capacity_Layout 0x0dad0b6d
#define RES_SettingsMenu_About_Screen_Count_Layout 0x0dad0b6e
#define RES_SettingsMenu_Audiobooks_Item 0x0dad0c73
#define RES_SettingsMenu_Backlight_Item 0x0dad0c71
#define RES_SettingsMenu_Brightness_Item 0x0dad0c72
#define RES_SettingsMenu_Clicker_Item 0x0dad0c77
#define RES_SettingsMenu_DateTime_Item 0x0dad0c78
#define RES_SettingsMenu_EQ_Item 0x0dad0c75
#define RES_SettingsMenu_EUVolumeLimit_String 0x0dad0b80
#define RES_SettingsMenu_Items 0x00000041
#define RES_SettingsMenu_Language_Item 0x0dad0c7a
#define RES_SettingsMenu_Legal_Item 0x0dad0c7b
#define RES_SettingsMenu_MainMenu_Item 0x0dad0c6e
#define RES_SettingsMenu_Main_Layout 0x0dad0c7f
#define RES_SettingsMenu_Main_Screen 0x0dad0c6a
#define RES_SettingsMenu_MusicMenu_Item 0x0dad0c6f
#define RES_SettingsMenu_RadioRegions_Item 0x0dad0c74
#define RES_SettingsMenu_Repeat_Item 0x0dad0c6d
#define RES_SettingsMenu_ResetSettings_Item 0x0dad0c7c
#define RES_SettingsMenu_Shuffle_Item 0x0dad0c6c
#define RES_SettingsMenu_SortBy_Item 0x0dad0c79
#define RES_SettingsMenu_SoundCheck_Item 0x0dad0c76
#define RES_SettingsMenu_VolumeLimit_Item 0x0dad0c70
#define RES_SettingsMenus_AdjustScrolling_Default_Layout 0x0dad0cb9
#define RES_SettingsMenus_AdjustScrolling_Screen 0x0dad0cb8
#define RES_SettingsMenus_Brightness_Layout 0x0dad0c84
#define RES_SettingsMenus_DialogNotice_EULimitConfirmation_Layout 0x0dad0c46
#define RES_SettingsMenus_DialogNotice_Template 0x0dad02a3
#define RES_SettingsMenus_EUVolume_Confirmation_Screen 0x0dad0cac
#define RES_SettingsMenus_EUVolume_Confirmation_Screen_Default 0x0dad0cad
#define RES_SettingsMenus_Legal_Layout 0x0dad0c8e
#define RES_SettingsMenus_VolumeLimitEU_Screen_Default 0x0dad0cab
#define RES_SettingsPreview_Background_Image 0x0dad0bf5
#define RES_SettingsPreview_Background_View 0x0dad0c2f
#define RES_SettingsPreview_Capacity_Template 0x0dad07c6
#define RES_SettingsPreview_Caption_Text 0x0dad0618
#define RES_SettingsPreview_Template 0x0dad0c2e
#define RES_Settings_About_Bubble_Deselected_Image 0x0dad0aff
#define RES_Settings_About_Bubble_Selected_Image 0x0dad0afe
#define RES_Settings_About_Capacity_Fill_Image 0x0dad0ae2
#define RES_Settings_About_Capacity_LeftCap_Image 0x0dad0ae1
#define RES_Settings_About_Capacity_RightCap_Image 0x0dad0ae3
#define RES_Settings_About_Logo_Image 0x0dad0b00
#define RES_Settings_Accessory_TitleBand_Image 0x0dad0b01
#define RES_Settings_AppleLogoPreview_Image 0x0dad0bf4
#define RES_Settings_AppleLogo_Image 0x0dad0bf3
#define RES_Settings_AudiobookFaster_String 0x0dad0bb4
#define RES_Settings_AudiobookNormal_String 0x0dad0bb3
#define RES_Settings_AudiobookSlower_String 0x0dad0bb2
#define RES_Settings_Audiobooks_Image 0x0dad0c00
#define RES_Settings_Backlight_10s_Image 0x0dad0c0d
#define RES_Settings_Backlight_20s_Image 0x0dad0c0e
#define RES_Settings_Backlight_2s_Image 0x0dad0c0b
#define RES_Settings_Backlight_30s_Image 0x0dad0c0f
#define RES_Settings_Backlight_5s_Image 0x0dad0c0c
#define RES_Settings_Backlight_Image 0x0dad0bfe
#define RES_Settings_Backlight_off_Image 0x0dad0c11
#define RES_Settings_Backlight_on_Image 0x0dad0c10
#define RES_Settings_BasePanelWide_Image 0x0dad0c13
#define RES_Settings_Both_String 0x0dad0bd5
#define RES_Settings_Brightness_Bar 0x0dad0c60
#define RES_Settings_Brightness_Image 0x0dad0bff
#define RES_Settings_Brightness_Screen 0x0dad0c98
#define RES_Settings_Brightness_Screen_Default 0x0dad0c99
#define RES_Settings_Brightness_Template 0x0dad0c5a
#define RES_Settings_Brightness_Value_Text 0x0dad0c61
#define RES_Settings_ClickerBoth_Description 0x0dad0bd9
#define RES_Settings_ClickerHeadphones_Description 0x0dad0bd8
#define RES_Settings_ClickerOff_Description 0x0dad0bd6
#define RES_Settings_ClickerOff_Image 0x0dad0c04
#define RES_Settings_ClickerOn_Image 0x0dad0c03
#define RES_Settings_ClickerSpeaker_Description 0x0dad0bd7
#define RES_Settings_DateTime_Capsule_Hilite 0x0dad05f6
#define RES_Settings_DateTime_Capsule_Image 0x0dad05f5
#define RES_Settings_DateTime_NumericDay 0x0dad0607
#define RES_Settings_DateTime_Preivew_NumericDay 0x0dad061e
#define RES_Settings_DateTime_Screen 0x0dad0625
#define RES_Settings_DateTime_SetDate_Screen 0x0dad062e
#define RES_Settings_DateTime_SetDate_Screen_Default 0x0dad062f
#define RES_Settings_DateTime_SetTimeZone_Screen 0x0dad0632
#define RES_Settings_DateTime_SetTimeZone_Screen_Default 0x0dad0633
#define RES_Settings_DateTime_SetTime_Screen 0x0dad0630
#define RES_Settings_DateTime_SetTime_Screen_Default 0x0dad0631
#define RES_Settings_DateTime_TimeZonePin_Image 0x0dad05f4
#define RES_Settings_EQ_Acoustic_Image 0x0dad0c14
#define RES_Settings_EQ_BassBooster_Image 0x0dad0c15
#define RES_Settings_EQ_BassReducer_Image 0x0dad0c16
#define RES_Settings_EQ_Classical_Image 0x0dad0c17
#define RES_Settings_EQ_Dance_Image 0x0dad0c18
#define RES_Settings_EQ_Deep_Image 0x0dad0c19
#define RES_Settings_EQ_Electronic_Image 0x0dad0c1a
#define RES_Settings_EQ_Flat_Image 0x0dad0c1b
#define RES_Settings_EQ_HipHop_Image 0x0dad0c1c
#define RES_Settings_EQ_Item 0x0dad0caf
#define RES_Settings_EQ_Items 0x00000047
#define RES_Settings_EQ_Jazz_Image 0x0dad0c1d
#define RES_Settings_EQ_Latin_Image 0x0dad0c1e
#define RES_Settings_EQ_Layout 0x0dad0cb0
#define RES_Settings_EQ_Loudness_Image 0x0dad0c1f
#define RES_Settings_EQ_Lounge_Image 0x0dad0c20
#define RES_Settings_EQ_Piano_Image 0x0dad0c21
#define RES_Settings_EQ_Pop_Image 0x0dad0c22
#define RES_Settings_EQ_RandB_Image 0x0dad0c23
#define RES_Settings_EQ_Rock_Image 0x0dad0c24
#define RES_Settings_EQ_Screen 0x0dad0cae
#define RES_Settings_EQ_SmallSpeakers_Image 0x0dad0c25
#define RES_Settings_EQ_SpokenWord_Image 0x0dad0c26
#define RES_Settings_EQ_TrebleBooster_Image 0x0dad0c27
#define RES_Settings_EQ_TrebleReducer_Image 0x0dad0c28
#define RES_Settings_EQ_VocalBooster_Image 0x0dad0c29
#define RES_Settings_Headphones_String 0x0dad0bd4
#define RES_Settings_Icon_View 0x0dad0c30
#define RES_Settings_InfoDetail_View 0x0dad0c31
#define RES_Settings_Language_Image 0x0dad0c07
#define RES_Settings_LargeFont 0x0dad001e
#define RES_Settings_Legal_Image 0x0dad0c05
#define RES_Settings_Legal_Layout 0x0dad0cb4
#define RES_Settings_Legal_Screen 0x0dad0cb3
#define RES_Settings_Legal_Template 0x0dad0041
#define RES_Settings_MainMenu_Image 0x0dad0bfb
#define RES_Settings_MainMenu_Item 0x0dad0c91
#define RES_Settings_MainMenu_Items 0x00000042
#define RES_Settings_MainMenu_Layout 0x0dad0c92
#define RES_Settings_MainMenu_Screen 0x0dad0c90
#define RES_Settings_MusicMenu_Item 0x0dad0c94
#define RES_Settings_MusicMenu_Items 0x00000043
#define RES_Settings_MusicMenu_Layout 0x0dad0c95
#define RES_Settings_MusicMenu_Screen 0x0dad0c93
#define RES_Settings_Off_String 0x0dad0bda
#define RES_Settings_On_String 0x0dad0bdb
#define RES_Settings_Radio_Image 0x0dad0c12
#define RES_Settings_RepeatAll_Image 0x0dad0bfa
#define RES_Settings_RepeatAll_String 0x0dad0b9c
#define RES_Settings_RepeatOff_Image 0x0dad0bf8
#define RES_Settings_RepeatOff_String 0x0dad0b9a
#define RES_Settings_RepeatOne_Image 0x0dad0bf9
#define RES_Settings_RepeatOne_String 0x0dad0b9b
#define RES_Settings_Reset_Image 0x0dad0c06
#define RES_Settings_ShuffleOff_Image 0x0dad0bf6
#define RES_Settings_ShuffleSongs_Image 0x0dad0bf7
#define RES_Settings_SmallFontBold 0x0dad0021
#define RES_Settings_SortByFirstInfo_String 0x0dad0b98
#define RES_Settings_SortByLastInfo_String 0x0dad0b99
#define RES_Settings_SortBy_Image 0x0dad0bfc
#define RES_Settings_SoundCheckOffDetailed_String 0x0dad0bd1
#define RES_Settings_SoundCheckOff_Image 0x0dad0c01
#define RES_Settings_SoundCheckOnDetailed_String 0x0dad0bd2
#define RES_Settings_SoundCheckOn_Image 0x0dad0c02
#define RES_Settings_Speaker_String 0x0dad0bd3
#define RES_Settings_VolumeLimitArrow_Image 0x0dad0c0a
#define RES_Settings_VolumeLimitControl_Layout 0x0dad0c97
#define RES_Settings_VolumeLimit_Image 0x0dad0bfd
#define RES_Settings_VolumeLimit_Screen 0x0dad0c96
#define RES_ShuffleSlider_Icon_View 0x0dad0902
#define RES_ShuffleSlider_Option_View 0x0dad0901
#define RES_Slideshow_Screen 0x0dad0a5c
#define RES_Slideshow_Screen_TVOut_ConnectCable 0x0dad0a85
#define RES_SpeakersIcon_Template 0x0dad07a2
#define RES_Speakers_Icon_Image 0x0dad0de8
#define RES_Speakers_Main_Screen 0x0dad0deb
#define RES_Speakers_ToneControl_Screen 0x0dad0def
#define RES_StatusBarBlack_Background_Image 0x0dad012c
#define RES_StatusBarBlack_Battery_Image_0 0x0dad015c
#define RES_StatusBarBlack_Battery_Image_1 0x0dad015d
#define RES_StatusBarBlack_Battery_Image_10 0x0dad0166
#define RES_StatusBarBlack_Battery_Image_11 0x0dad0167
#define RES_StatusBarBlack_Battery_Image_12 0x0dad0168
#define RES_StatusBarBlack_Battery_Image_13 0x0dad0169
#define RES_StatusBarBlack_Battery_Image_14 0x0dad016a
#define RES_StatusBarBlack_Battery_Image_15 0x0dad016b
#define RES_StatusBarBlack_Battery_Image_16 0x0dad016c
#define RES_StatusBarBlack_Battery_Image_17 0x0dad016d
#define RES_StatusBarBlack_Battery_Image_18 0x0dad016e
#define RES_StatusBarBlack_Battery_Image_19 0x0dad016f
#define RES_StatusBarBlack_Battery_Image_2 0x0dad015e
#define RES_StatusBarBlack_Battery_Image_20 0x0dad0170
#define RES_StatusBarBlack_Battery_Image_21 0x0dad0171
#define RES_StatusBarBlack_Battery_Image_22 0x0dad0172
#define RES_StatusBarBlack_Battery_Image_3 0x0dad015f
#define RES_StatusBarBlack_Battery_Image_4 0x0dad0160
#define RES_StatusBarBlack_Battery_Image_5 0x0dad0161
#define RES_StatusBarBlack_Battery_Image_6 0x0dad0162
#define RES_StatusBarBlack_Battery_Image_7 0x0dad0163
#define RES_StatusBarBlack_Battery_Image_8 0x0dad0164
#define RES_StatusBarBlack_Battery_Image_9 0x0dad0165
#define RES_StatusBarBlack_Battery_Image_Charge 0x0dad0174
#define RES_StatusBarBlack_Battery_Image_Plug 0x0dad0173
#define RES_StatusBarBlack_Lock_Image 0x0dad0141
#define RES_StatusBarWhite_Background_Image 0x0dad012a
#define RES_StatusBarWhite_Background_View 0x0dad01a2
#define RES_StatusBarWhite_Battery 0x0dad01a3
#define RES_StatusBarWhite_Battery_Image_0 0x0dad0143
#define RES_StatusBarWhite_Battery_Image_1 0x0dad0144
#define RES_StatusBarWhite_Battery_Image_10 0x0dad014d
#define RES_StatusBarWhite_Battery_Image_11 0x0dad014e
#define RES_StatusBarWhite_Battery_Image_12 0x0dad014f
#define RES_StatusBarWhite_Battery_Image_13 0x0dad0150
#define RES_StatusBarWhite_Battery_Image_14 0x0dad0151
#define RES_StatusBarWhite_Battery_Image_15 0x0dad0152
#define RES_StatusBarWhite_Battery_Image_16 0x0dad0153
#define RES_StatusBarWhite_Battery_Image_17 0x0dad0154
#define RES_StatusBarWhite_Battery_Image_18 0x0dad0155
#define RES_StatusBarWhite_Battery_Image_19 0x0dad0156
#define RES_StatusBarWhite_Battery_Image_2 0x0dad0145
#define RES_StatusBarWhite_Battery_Image_20 0x0dad0157
#define RES_StatusBarWhite_Battery_Image_21 0x0dad0158
#define RES_StatusBarWhite_Battery_Image_22 0x0dad0159
#define RES_StatusBarWhite_Battery_Image_3 0x0dad0146
#define RES_StatusBarWhite_Battery_Image_4 0x0dad0147
#define RES_StatusBarWhite_Battery_Image_5 0x0dad0148
#define RES_StatusBarWhite_Battery_Image_6 0x0dad0149
#define RES_StatusBarWhite_Battery_Image_7 0x0dad014a
#define RES_StatusBarWhite_Battery_Image_8 0x0dad014b
#define RES_StatusBarWhite_Battery_Image_9 0x0dad014c
#define RES_StatusBarWhite_Battery_Image_Charge 0x0dad015b
#define RES_StatusBarWhite_Battery_Image_Plug 0x0dad015a
#define RES_StatusBarWhite_Lock_Image 0x0dad0142
#define RES_StatusBarWhite_Lock_View 0x0dad01a5
#define RES_StatusBarWhite_PlayState_View 0x0dad01a4
#define RES_StatusBarWhite_PlayStatus_Image 0x0dad012b
#define RES_StatusBarWhite_Template 0x0dad01a1
#define RES_StatusBarWhite_Template_FullWidth 0x0dad01a7
#define RES_StatusBarWhite_Template_HalfWidth 0x0dad01a8
#define RES_StatusBarWhite_Text 0x0dad01a6
#define RES_StatusBarWhite_Text_Color 0x0dad00ce
#define RES_StatusBar_Template 0x0dad020c
#define RES_StatusBar_Title_Text 0x0dad020e
#define RES_StatusBar_Title_Text_Color 0x0dad084c
#define RES_Stopwatch_Caps_Image 0x0dad0cdb
#define RES_Stopwatch_Clock_Image 0x0dad0cdc
#define RES_Stopwatch_List_ClearLogs_Item 0x0dad0d4c
#define RES_Stopwatch_List_CurrentLog_Item 0x0dad0d4d
#define RES_Stopwatch_List_NewTimer_Item 0x0dad0d4b
#define RES_Stopwatch_List_Sessions_Item 0x0dad0d4e
#define RES_Stopwatch_Menu_Screen 0x0dad0d49
#define RES_Stopwatch_Menu_Screen_Default 0x0dad0d4f
#define RES_Stopwatch_Mins_Image_0 0x0dad0cdd
#define RES_Stopwatch_Mins_Image_1 0x0dad0cde
#define RES_Stopwatch_Mins_Image_10 0x0dad0ce7
#define RES_Stopwatch_Mins_Image_11 0x0dad0ce8
#define RES_Stopwatch_Mins_Image_12 0x0dad0ce9
#define RES_Stopwatch_Mins_Image_13 0x0dad0cea
#define RES_Stopwatch_Mins_Image_14 0x0dad0ceb
#define RES_Stopwatch_Mins_Image_15 0x0dad0cec
#define RES_Stopwatch_Mins_Image_16 0x0dad0ced
#define RES_Stopwatch_Mins_Image_17 0x0dad0cee
#define RES_Stopwatch_Mins_Image_18 0x0dad0cef
#define RES_Stopwatch_Mins_Image_19 0x0dad0cf0
#define RES_Stopwatch_Mins_Image_2 0x0dad0cdf
#define RES_Stopwatch_Mins_Image_20 0x0dad0cf1
#define RES_Stopwatch_Mins_Image_21 0x0dad0cf2
#define RES_Stopwatch_Mins_Image_22 0x0dad0cf3
#define RES_Stopwatch_Mins_Image_23 0x0dad0cf4
#define RES_Stopwatch_Mins_Image_24 0x0dad0cf5
#define RES_Stopwatch_Mins_Image_25 0x0dad0cf6
#define RES_Stopwatch_Mins_Image_26 0x0dad0cf7
#define RES_Stopwatch_Mins_Image_27 0x0dad0cf8
#define RES_Stopwatch_Mins_Image_28 0x0dad0cf9
#define RES_Stopwatch_Mins_Image_29 0x0dad0cfa
#define RES_Stopwatch_Mins_Image_3 0x0dad0ce0
#define RES_Stopwatch_Mins_Image_4 0x0dad0ce1
#define RES_Stopwatch_Mins_Image_5 0x0dad0ce2
#define RES_Stopwatch_Mins_Image_6 0x0dad0ce3
#define RES_Stopwatch_Mins_Image_7 0x0dad0ce4
#define RES_Stopwatch_Mins_Image_8 0x0dad0ce5
#define RES_Stopwatch_Mins_Image_9 0x0dad0ce6
#define RES_Stopwatch_PlayPause_Image 0x0dad0cd8
#define RES_Stopwatch_Screen 0x0dad0d46
#define RES_Stopwatch_Screen_Stopped 0x0dad0d47
#define RES_Stopwatch_Secs_Image_0 0x0dad0cfb
#define RES_Stopwatch_Secs_Image_1 0x0dad0cfc
#define RES_Stopwatch_Secs_Image_10 0x0dad0d05
#define RES_Stopwatch_Secs_Image_11 0x0dad0d06
#define RES_Stopwatch_Secs_Image_12 0x0dad0d07
#define RES_Stopwatch_Secs_Image_13 0x0dad0d08
#define RES_Stopwatch_Secs_Image_14 0x0dad0d09
#define RES_Stopwatch_Secs_Image_15 0x0dad0d0a
#define RES_Stopwatch_Secs_Image_16 0x0dad0d0b
#define RES_Stopwatch_Secs_Image_17 0x0dad0d0c
#define RES_Stopwatch_Secs_Image_18 0x0dad0d0d
#define RES_Stopwatch_Secs_Image_19 0x0dad0d0e
#define RES_Stopwatch_Secs_Image_2 0x0dad0cfd
#define RES_Stopwatch_Secs_Image_20 0x0dad0d0f
#define RES_Stopwatch_Secs_Image_21 0x0dad0d10
#define RES_Stopwatch_Secs_Image_22 0x0dad0d11
#define RES_Stopwatch_Secs_Image_23 0x0dad0d12
#define RES_Stopwatch_Secs_Image_24 0x0dad0d13
#define RES_Stopwatch_Secs_Image_25 0x0dad0d14
#define RES_Stopwatch_Secs_Image_26 0x0dad0d15
#define RES_Stopwatch_Secs_Image_27 0x0dad0d16
#define RES_Stopwatch_Secs_Image_28 0x0dad0d17
#define RES_Stopwatch_Secs_Image_29 0x0dad0d18
#define RES_Stopwatch_Secs_Image_3 0x0dad0cfe
#define RES_Stopwatch_Secs_Image_4 0x0dad0cff
#define RES_Stopwatch_Secs_Image_5 0x0dad0d00
#define RES_Stopwatch_Secs_Image_6 0x0dad0d01
#define RES_Stopwatch_Secs_Image_7 0x0dad0d02
#define RES_Stopwatch_Secs_Image_8 0x0dad0d03
#define RES_Stopwatch_Secs_Image_9 0x0dad0d04
#define RES_Stopwatch_SessionSummary_Screen 0x0dad0d50
#define RES_Stopwatch_SessionSummary_Screen_Default 0x0dad0d51
#define RES_Stopwatch_SmallPause_Image 0x0dad0cd9
#define RES_Stopwatch_SmallPlay_Image 0x0dad0cda
#define RES_Stopwatch_Template 0x0dad0d1d
#define RES_System_ActiveButtonFill_Image 0x0dad017d
#define RES_System_ActiveButtonLeftCap_Image 0x0dad017b
#define RES_System_ActiveButtonRightCap_Image 0x0dad017c
#define RES_System_Input_Field_Left_Image 0x0dad0197
#define RES_System_Input_Field_Middle_Image 0x0dad0199
#define RES_System_Input_Field_Right_Image 0x0dad0198
#define RES_System_NormalButtonFill_Image 0x0dad0180
#define RES_System_NormalButtonLeftCap_Image 0x0dad017e
#define RES_System_NormalButtonRightCap_Image 0x0dad017f
#define RES_System_Overlay_BrightnessLess_Image 0x0dad0193
#define RES_System_Overlay_BrightnessMore_Image 0x0dad0194
#define RES_System_Overlay_Left_Image 0x0dad0175
#define RES_System_Overlay_Middle_Image 0x0dad0177
#define RES_System_Overlay_Right_Image 0x0dad0176
#define RES_System_Overlay_VolumeLeft_Image 0x0dad0195
#define RES_System_Overlay_VolumeRight_Image 0x0dad0196
#define RES_System_QuickScroll_123_Image 0x0dad0127
#define RES_System_QuickScroll_Image 0x0dad0126
#define RES_System_ScrollbarBottom_Image 0x0dad0124
#define RES_System_ScrollbarCenter_Image 0x0dad0123
#define RES_System_ScrollbarTop_Image 0x0dad0122
#define RES_TODOS_List_TODO 0x0dad039c
#define RES_TODOS_Menu_Screen 0x0dad039a
#define RES_TODOS_Menu_Screen_Default 0x0dad039b
#define RES_TVOutSlideshowAsk_Screen 0x0dad0a83
#define RES_TVOutSlideshow_Screen 0x0dad0a7d
#define RES_TVOut_30_Pin_Connector_Image 0x0dad08a9
#define RES_TVOut_Background_LeftCap_Image 0x0dad08b1
#define RES_TVOut_Background_Middle_Image 0x0dad08b3
#define RES_TVOut_Background_RightCap_Image 0x0dad08b2
#define RES_TVOut_Charge_Image_Clear_Middle 0x0dad08ac
#define RES_TVOut_Charge_Image_Left 0x0dad08aa
#define RES_TVOut_Charge_Image_Right 0x0dad08ab
#define RES_TVOut_Charge_Image_Set_Middle 0x0dad08ad
#define RES_TVOut_Duration_Center_Image 0x0dad08b4
#define RES_TVOut_Duration_RightCap_Image 0x0dad08b5
#define RES_TVOut_Duration_Scrub_Image 0x0dad08b6
#define RES_TVOut_Duration_White_Center_Image 0x0dad08b7
#define RES_TVOut_Duration_White_LeftCap_Image 0x0dad08b8
#define RES_TVOut_Duration_White_RightCap_Image 0x0dad08b9
#define RES_TVOut_FF_Image 0x0dad08af
#define RES_TVOut_Pause_Image 0x0dad08ae
#define RES_TVOut_Rew_Image 0x0dad08b0
#define RES_TVOut_Volume_Full_Image 0x0dad08bb
#define RES_TVOut_Volume_Off_Image 0x0dad08ba
#define RES_ToDo_Background 0x0dad0386
#define RES_ToDo_Due 0x0dad038e
#define RES_ToDo_Due_Header 0x0dad038d
#define RES_ToDo_Instructions_Screen 0x0dad039f
#define RES_ToDo_Instructions_Screen_Default 0x0dad03a0
#define RES_ToDo_Item_Screen 0x0dad039d
#define RES_ToDo_Item_Screen_Default 0x0dad039e
#define RES_ToDo_Priority 0x0dad038c
#define RES_ToDo_Priority_Header 0x0dad038b
#define RES_ToDo_Status 0x0dad038a
#define RES_ToDo_Status_Header 0x0dad0389
#define RES_ToDo_Summary 0x0dad0388
#define RES_ToDo_Summary_Header 0x0dad0387
#define RES_ToDo_Template 0x0dad0385
#define RES_ToDo_Template_Default 0x0dad038f
#define RES_Unsupported_Screen 0x0dad0ade
#define RES_Unsupported_Screen_Default 0x0dad0adf
#define RES_Video_Settings_Screen 0x0dad0825
#define RES_Video_Settings_Screen_Default 0x0dad0826
#define RES_VideosMenu_Items 0x00000033
#define RES_VideosMenu_Layout 0x0dad081d
#define RES_VideosMenu_Movies_Item 0x0dad0817
#define RES_VideosMenu_Movies_Layout 0x0dad0820
#define RES_VideosMenu_MusicVideos_Item 0x0dad081a
#define RES_VideosMenu_Rentals_Item 0x0dad0818
#define RES_VideosMenu_Screen 0x0dad0816
#define RES_VideosMenu_Settings_Item 0x0dad081c
#define RES_VideosMenu_TVShows_Item 0x0dad0819
#define RES_VideosMenu_VideoPlaylists_Item 0x0dad081b
#define RES_VoiceMemoIcon_Template 0x0dad01f6
#define RES_VoiceMemosImage_Colon 0x0dad0d8d
#define RES_VoiceMemosImage_Meter 0x0dad0d90
#define RES_VoiceMemosImage_Microphone 0x0dad0d8e
#define RES_VoiceMemosImage_Pause 0x0dad0d8f
#define RES_VoiceMemosImage_Reflect_0 0x0dad0d83
#define RES_VoiceMemosImage_Reflect_1 0x0dad0d84
#define RES_VoiceMemosImage_Reflect_2 0x0dad0d85
#define RES_VoiceMemosImage_Reflect_3 0x0dad0d86
#define RES_VoiceMemosImage_Reflect_4 0x0dad0d87
#define RES_VoiceMemosImage_Reflect_5 0x0dad0d88
#define RES_VoiceMemosImage_Reflect_6 0x0dad0d89
#define RES_VoiceMemosImage_Reflect_7 0x0dad0d8a
#define RES_VoiceMemosImage_Reflect_8 0x0dad0d8b
#define RES_VoiceMemosImage_Reflect_9 0x0dad0d8c
#define RES_VoiceMemos_Context_Menu_Screen 0x0dad0dbe
#define RES_VoiceMemos_Main_Menu_Screen 0x0dad0db8
#define RES_VoiceMemos_Menu_Screen_Paused_Layout 0x0dad0dbf
#define RES_VoiceMemos_Screen 0x0dad0dc7
#define RES_VoiceMemos_Screen_Recording_Layout 0x0dad0dc8
#define RES_VolumeLimitLockScreen_TumblerDigit0_View 0x0dad0698
#define RES_VolumeLimitLockScreen_TumblerDigit1_View 0x0dad0699
#define RES_VolumeLimitLockScreen_TumblerDigit2_View 0x0dad069a
#define RES_VolumeLimitLockScreen_TumblerDigit3_View 0x0dad069b
#define RES_VolumeLimitLock_Screen 0x0dad06b2
#define RES_VolumeLimitLock_Screen_Incorrect_Layout 0x0dad06b7
#define RES_VolumeLimitLock_Screen_Locked 0x0dad06b3
#define RES_VolumeLimitLock_Screen_Unlocked 0x0dad06b6
#define RES_VolumeLimit_ArrowView 0x0dad0c57
#define RES_VolumeLimit_Control 0x0dad0c56
#define RES_VolumeLimit_EU_Dialog_Caption_String 0x0dad0ba7
#define RES_VolumeLimit_EU_Dialog_Main_String 0x0dad0ba6
#define RES_VolumeLimit_PromptTextView 0x0dad0c58
#define RES_WorldClock_Graybar_Image 0x0dad0489
