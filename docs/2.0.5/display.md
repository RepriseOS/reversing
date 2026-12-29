# Display pipe

There is no single framebuffer. The display controller at `DISPLAY_PIPE_BASE` composites RGB layers and a scaled YUV video window. These register facts come from the emulator's display model. Blending on an iPod was compared for layer 4 only ([Layer 4](#layer-4)).

Each layer has a slot at `DisplayPipe_slot0 + layer × DisplayPipe_slot_step`:

- `DisplaySlot_stride`: bytes per line.
- `DisplaySlot_format`: format in bits 15 to 8. `DisplayFormat_ARGB8888` stores bytes B, G, R, A; `DisplayFormat_RGB565` is 16-bit.
- `DisplaySlot_source`: pixel address.
- `DisplaySlot_size`: width << 16 | height, signed.
- `DisplaySlot_line_words`: 32-bit words a line of the window covers, 320 for a full ARGB line.
- `DisplaySlot_position`: x << 16 | y, signed.

`DisplayPipe_control` enables the windows: `DisplayLayerEnable_Layer0` to `DisplayLayerEnable_Layer4` for the five RGB slots and `DisplayLayerEnable_Video` for the video window. `DisplayPipe_SetWindowEnable` sets one by window index 0 to 5, 5 being video. ARGB layers blend source-over in the emulator. The Settings screen uses only layer 0: 320 × 240 ARGB, stride 1280.

## Stacking and blending

Three blend registers, listed in `DisplayBlendRegisters`, hold a global alpha in the low byte (`DisplayPipe_SetWindowAlpha`) and a blend mode in bits 12 to 15 and 28 to 31 (`DisplayPipe_SetWindowBlendMode`, modes 0 to 4). Window 0 uses column 0, windows 1 to 3 share column 1, and video uses column 2. Window 4 has no blend register, so `DisplayLayer_SetAlpha` has no effect on LCD layer 4. `DisplayPipe_SetOrder` writes `DisplayPipe_order` and keeps the order index; that row of `DisplayLayerOrders` maps each column to a blend register. During main-menu preview changes the order is 1, giving video the first blend register, and layer 0 is transparent where the video picture belongs, so video lies behind layer 0. TODO: confirm which blend register is the back one in general.

During a transition with a shared background the window buffer was seen transparent where the shared background belongs, and at alpha 230 over the incoming status bar under `Transition_ScreenPush`. TODO: determine what the hardware shows behind a transparent pixel.

### Layer 4

On an iPod, layer 4 ignores the alpha of `DisplayLayerFormat_ARGB8888` pixels and leaves black pixels out:

| Pixel (ARGB) | On screen |
|---|---|
| `FF000000`, `B0000000`, `40000000`, `00000000` | the layers below |
| `FF202020`, `B0202020` | solid dark grey |
| `FFFFFFFF`, `B0FFFFFF` | solid white |

All rows are seen. The emulator blends these pixels by their alpha, so check a layer 4 picture on an iPod. For black that shows, use a dark grey such as `202020`. TODO: find the darkest colour that shows. TODO: test the other layers and `DisplayLayerFormat_RGB565`.

`DisplayPipe_Init` writes 0 to `DISPLAY_PIPE_BASE` + 0xdc, + 0xe4 and + 0xec, one register behind each blend register. No other write was found. They may hold the colour that is left out (unverified). TODO: write another colour there and look at layer 4.

## Window buffers

A window with a back bitmap (`Window_CreateBackBitmap`) has two surfaces. `Window_Present` hands the drawn one to the display layer on the LCD, `Window_Redraw` on TV-out. `Window_SwapBuffers` then switches to the other one and copies the shown picture into it. On the LCD it first waits until the display releases that surface (`DisplaySurface_WaitReleased`).

The LCD root window and the windows of TV-out views get a back bitmap. A window for a view on its own LCD layer does not, so it draws into the surface on display. TODO: measure the panel's refresh rate and transfer time.

`Window_Redraw` draws the views into `Window_draw_bitmap`. `Window_Present` copies child windows into it. Other code writes a window's bitmap directly:

- `WindowManager_DrawDebugText` draws a line of text into `ScreenBitmap`, the LCD root window's `Window_bitmap`. The line appears when `iPod_Control/Device` holds the file `_powerprints`.
- The closed caption view fills its caption rects with transparent black when an erase code arrives. It then invalidates its bounds.
- `UI_TransitionToLayout` copies compositor layer 0 into the transition window.
- The end of some `UI_SlideLayerFromPane` slides clears the right part of the LCD root window.
- `Window_CreateBitmap`, `UI_MoveViewToLayer`, Cover Flow and `BitmapShowcaseView_ShowNext` fill the bitmap of a window while they create it.

The OpenGL ES window surface draws into its own two buffers on display layer 1. `DisplayLayer_SetSurface` only stores the surface. `GraniteLayerManager_Update` commits it at the end of the UI tick, together with the windows of that tick. `DisplaySurface_released` is 0 while the display holds a surface.

## Own layers

1. `GraniteLayerManager_GetLayer` returns the layer. Its manager comes from `GraniteLayerManager_Get` with `DisplayOutput_LCD` or `DisplayOutput_TVOut`.
2. `DisplayLayerConfig_Init` fills a `DisplayLayerConfig`. Set the format (`DisplayLayerFormat_ARGB8888` or `DisplayLayerFormat_RGB565`), place, size and stride. Clear the bytes from `DisplayLayerConfig_has_aspect` on, which it leaves unset.
3. `DisplayLayer_Configure` copies it into the layer.
4. Create the surface and test its pixel address with `DisplaySurface_GetPlane`: `DisplaySurfacePlane_ARGB8888` for a 32-bit layer, `DisplaySurfacePlane_RGB565` for a 16-bit one. It is NULL when memory ran out. Stop there: such a surface has no working lock, and showing or freeing it uses that lock.
   - With `DisplayLayerBuffers_One`, `DisplayLayer_AllocateSurfaces` creates the surface and has to answer 0. Test the surface at `DisplayLayer_draw_surface`.
   - With `DisplayLayerBuffers_Caller`, create the surfaces with `DisplaySurface_Create`, two for double buffering. Test each one.
5. With `DisplayLayerBuffers_One`, `DisplayLayer_GetDrawSurface` then returns the surface with a reference. Call it once and keep the surface.
6. `DisplayLayer_SetSurface` enables the layer and shows the surface at the next `GraniteLayerManager_Update`.
7. `DisplayLayer_Disable` hides it at the next `GraniteLayerManager_Update`. Then give the surfaces back:
   - With `DisplayLayerBuffers_One`, call `DisplayLayer_ReleaseSurfaces` only. It drops two references: the one from the allocation and the one from `DisplayLayer_GetDrawSurface`. A release of your own is one too many and crashes the iPod (seen in the emulator).
   - With `DisplayLayerBuffers_Caller`, drop the reference from `DisplaySurface_Create` through surface vtable +4, then call `DisplayLayer_ReleaseSurfaces`.

The layer keeps the last surface it showed in `DisplayLayer_committed_surface` until its next change reaches the display.

On a layer that stock screens use, call `DisplayLayer_PushState` first and `DisplayLayer_PopState` last. Each function takes `DisplayLayer_lock` itself.

The stock main loop shows an 8-line bar on layer 4 this way (`UI_DrawStatsBar`).

The firmware has no function that reads the composed picture back. A screenshot takes `DisplayLayer_committed_surface` of each enabled layer and blends the surfaces with their place and alpha in the order of `DisplayPipe_order`. [Layer 4](#layer-4) has its own rule. When `DisplayLayer_committed_surface` is NULL, `DisplayLayer_planes` holds the addresses.

## Video window

The video window shows a planar YUV picture through a scaler, programmed by `DisplayPipe_ConfigureWindow` (window 5) and `DisplayPipe_SetWindowSource`:

| Register | Contents |
|---|---|
| `DisplayPipe_video_mode` | `DisplayVideoMode_YUV420` for `DisplayFormat_YUV420`, else 0 |
| `DisplayPipe_video_strides` | luma stride in bytes, chroma stride << 16 |
| `DisplayPipe_video_source_start`, `DisplayPipe_video_source_end` | source crop, x << 16 \| y |
| `DisplayPipe_video_plane0` to `DisplayPipe_video_plane3` | plane addresses; for `DisplayFormat_YUV420`: luma, chroma, 0, chroma |
| `DisplayPipe_video_scale` | horizontal << 16 \| vertical step, 0x1000 = 1:1 |
| `DisplayPipe_video_position`, `DisplayPipe_video_size` | on-screen x << 16 \| y and width << 16 \| height |

`DisplayLayer_SetRects` sets the place on screen and the shown part of the source of a layer. Only layer 5, the video window, can show the source at another size. `DisplayPipe_ConfigureWindow` uses the size on screen for both on the other windows.

The scaler filter tables at `DISPLAY_PIPE_BASE` + 0xf0, + 0x180, + 0x31c and + 0x364 are loaded with it. Each has 9 phases. The table at + 0xf0 has 8 taps per phase, the others have 4.

`DisplayFormat_YUV420Pairs` (9) and format 10 hold a luma plane and a plane of CbCr pairs, in two fields. `DisplayPipe_video_plane0` and `DisplayPipe_video_plane1` take the luma and the CbCr address of the even rows. `DisplayPipe_video_plane2` and `DisplayPipe_video_plane3` take those of the odd rows. Both strides are twice the stride of the picture. Format 10 passes all four addresses. Format 9 passes two, and `DisplayPipe_SetWindowSource` finds the odd rows one stride further. TODO: find out which of the two formats swaps Cb and Cr.

`DisplayLayer_Commit` applies a UI layer to its window: it releases the previous surface, takes the new one, splits a YUV surface into planes and calls the configure, source and enable methods. While the main-menu preview pane changes and while menus slide, the preview background goes to the video window. It was seen holding the Podcasts pane background as 320 × 240 YUV 4:2:0 (stride 320, chroma stride 160), and the control word went from 0x41118141 to 0x411181c1. Settled screens draw the background into layer 0 and turn video off.

## Video decoders

Two hardware blocks decode video. Both decoders take one frame at a time and wait for an interrupt.

| Video | Decoder | Registers | Interrupt | Picture |
|---|---|---|---|---|
| H.264 | `H264Decoder_DecodeFrame` | `H264_BASE` | 0x23 | `DisplayFormat_YUV420` |
| MPEG-4 | `Mpeg4Decoder_DecodeFrame` | `VIDEO_CODEC_BASE` | 0x2d | `DisplayFormat_YUV420Pairs` |

`H264Decoder_Open` accepts only the Baseline profile up to level 3.0. JPEG pictures use the MPEG-4 block too (`JpegDecoder_Run`).

Both interrupts are latched at `EDGE_INTERRUPT_BASE`. The handler has to acknowledge its bit there. The registers were confirmed by playing videos in the emulator. Many registers of both blocks have no known meaning yet.

### Decode a JPEG

1. Allocate a luma plane of width × height bytes and two chroma planes of a quarter each, all 4-byte aligned. Use a width and height that are multiples of 8. Add 32 rows to the luma plane and 16 to each chroma plane: at the original size the decoder writes whole blocks past the last row. A JPEG whose own size is not a multiple of 16 then also gets a damaged left edge. Another size avoids both.
2. Fill the chroma planes with 0x80. A grey JPEG leaves them unwritten.
3. Call `JpegDecoder_Decode` from a task. It returns 0 on success.
4. Call `Yuv420_ToRgb565` or `Yuv420_ToBgra8888` for pixels.

The decoder reads baseline JPEGs only. It scales the picture to the size asked for. Avoid exactly 1/8 of the original size: the brightness is expected to be wrong there.

Only one JPEG can be decoded at a time, and nothing guards it. Close any open video first. The decoder waits for interrupt 0x2d without a timeout.

TODO: find out whether interrupt 0x2d is enabled before the first MPEG-4 video.

### Decode a video frame

`H264Decoder_Get` and `Mpeg4Decoder_Get` return the one decoder object of each kind. The player uses the same objects, so stop playback first.

1. Open it (vtable + 0x10) with a `MediaTrackInfo` that has the codec header at + 0x34 and its length at + 0x38. The record has to be writable: `Mpeg4Decoder_Open` can move both fields past the header.
2. Read the size (vtable + 0x44).
3. Make pictures with `VideoHeap_Create` and `VideoPicturePool_Construct`.
4. Put one frame of at most 0x40000 bytes into uncached memory. Decode it (vtable + 0x40) into a picture from `VideoPicturePool_Take`.
5. Drop your reference to each picture with `VideoPicture_Release`. `VideoPicturePool_Take` waits forever when none is free.
6. Close the decoder (vtable + 0x14). It holds references to pictures until then.
7. Free the pool with `VideoPicturePool_Destruct` and the heap with `VideoHeap_Destruct`, each followed by `Runtime_OperatorDelete`. `VideoPicturePool_Destruct` waits forever for a picture that still has a reference.

Both decoders return 0 even after a timeout.

### Scale a picture

No hardware that scales, rotates or converts from memory to memory was found. Video window 5 scales a picture while showing it (`DisplayLayer_SetRects`), and the TV scaler does the same for TV out. Video playback, preview panes and menu slides use window 5 too.

`Yuv420_Scale` scales in software.

## TV out

`GraniteLayerManager_Get(1)` is the TV-out manager. `GraniteLayerManager_layers_in_use` holds one byte per layer. TV out starts with the first byte that becomes 1 and stops when all six are 0. A `GraniteLayerManager_driver_callback` keeps it running too.

`DisplayLayer_Commit` updates the byte of a layer that was enabled or disabled. `TVOutSlideshow_Enter` and `TVOutSlideshow_ShowPhoto` set the bytes of layers 0 and 5 directly. `DisplayLayer_Disable` does nothing on a layer that is off, so it leaves such a mark in place.

TV out can stay on after Menu is pressed while one photo fades into the next (seen in the emulator). Layer 0 is then marked and off, and the other marks are 0. TODO: find what marks layer 0 last.

`TVOut_Start` runs `TVOut_ResetWindows`, so all windows are off until the layers are committed. `TVOut_Stop` waits for three hardware blocks to report that they stopped (`TVOut_SetPower`). When one does not, the video encoder stays on and `GraniteLayerManager_running` still becomes 0.

A slideshow (`SlideshowModel_OpenScreen`) and a video both follow the TV Out setting (`SettingsModel_GetTVOut`):

| Setting | Accessory accepted | Screen |
|---|---|---|
| off | any | the player on the LCD |
| on | yes | the player on TV out |
| on | no | asks for the TV cable |
| ask | any | asks for TV on or off, then follows the answer |

The question screens bind one event, `button.select.up`. It runs `TVOutSlideshowAsk_HandleSelect` or `NowPlayingTVOutAsk_HandleSelect`. A held button sends no such event, so holding Select for half a second or longer does nothing there (seen with the slideshow question; a short press works on both).

## TV signal

| Connection | Scan | Copy level |
|---|---|---|
| `TVConnection_Composite`, `TVConnection_SVideo` | interlaced | 0 |
| `TVConnection_Component` | progressive | 3 |

Composite and S-video get the same encoder set-up. The accessory authentication picks the connection (`AccessoryStatus_SetTVConnection`). NTSC has 480 lines and PAL 576.

`GraniteLayerManager_SetTVStandard` and `GraniteLayerManager_SetTVConnection` take effect at the next start of TV out.

## Own picture on TV

1. `TVOut_ApplyPictureSettings` sets standard, fit and aspect.
2. `GraniteLayerManager_SetLayerInUse` for layer 5 and each RGB layer in use starts TV out. Showing a layer also does this.
3. Set the layers of `GraniteLayerManager_Get(1)` up as under "Own layers". The slideshow uses a YUV surface 720 pixels wide with 480 or 576 rows.
4. Commit layer 5 once, also for a picture made of RGB layers only. `TVOut_ConfigureWindow` turns the DACs on with that window. TODO: confirm in the emulator.
5. `GraniteLayerManager_Update` shows the layers.
6. `DisplayLayer_Disable` on every layer and one more `GraniteLayerManager_Update` stop TV out. Clear marks from step 2 with `GraniteLayerManager_SetLayerInUse(manager, layer, 0)`.

The windows 0 to 3 share one pixel format, one alpha and one enable bit, so hiding one hides all four. Their stride has to equal their width.

## Gamma

The pipe has three gamma tables, one per channel, at `DisplayPipe_gamma_red`, `DisplayPipe_gamma_green` and `DisplayPipe_gamma_blue`, each `DisplayGamma_Entries` words. `DisplayPipe_SetGammaTables` copies all three. `DisplayPipe_Init` loads the identity ramp (index × 4) at `DisplayPipe_Init_SetGammaTables_call`, at the display's first use and on every wake from a requested sleep. `Power_EnterLightSleep` saves the pipe registers and the gamma tables before that sleep (`DisplayPipe_SaveRegisters`) and writes them back after `DisplayPipe_Init` (`DisplayPipe_RestoreRegisters`). TODO: confirm on an iPod that own tables survive the sleep.
