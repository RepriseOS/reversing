# Text: characters, fonts, line breaks and right-to-left

Stock text is drawn from left to right in the order it is stored. No code for right-to-left text was found: no direction detection, no reordering, no Arabic letter shaping, no mirrored brackets and no mirrored screens. The fonts have no Hebrew or Arabic glyphs. An extension has to bring all of this.

The firmware holds data for it that no code was found to read:

- Both Helvetica files have a `prop` and a `morx` table. In Apple's published TrueType format, `prop` gives each glyph a direction class and names the mirrored partner of a bracket. `morx` holds rules that replace glyphs by others.
- A table of decomposed characters includes the Hebrew presentation forms and eight Arabic letters. No address in the firmware points to it.

## From UTF-8 to the screen

| Step | Function |
|---|---|
| Read one character | `Text_ReadCharacter` |
| Count characters | `Text_CountCharacters` |
| Break wrapped text into lines | `GraphicsContext_DrawWrappedCharacters`, with the rule of `LineBreak_GetPairAction` |
| Find how much fits a width | `Text_FitWidth`, `Text_FitTruncated` |
| Measure | `Text_MeasureCharacters`, `GraphicsContext_MeasureUtf8`, `GraphicsContext_MeasureWrappedUtf8` |
| Place a line by its alignment | `Text_DrawLine` |
| Draw the characters of a line | `Surface_DrawCharacters` |
| Find the glyph of a character | `Font_LookupGlyph` |
| Draw a glyph and move the pen | `Surface_DrawGlyph` |

Each character gets its glyph on its own. Neighbouring characters, the language and the direction are no input of `Font_LookupGlyph`. The pen moves by the advance of the glyph and by nothing else. The width of a text is the sum of these advances, so it does not depend on the order of the characters.

`Text_ReadCharacter` reads UTF-8 of up to three bytes. A 4-byte character breaks the text. `GraphicsContext_DrawUtf8` stops there. The calls that take a count lose the two bytes behind it and characters at the end. The bytes behind a 4-byte character at the end of a text are read past its NUL. Remove 4-byte characters from your own text first.

## What the fonts contain

Helvetica, its bold face, both CJK fallback fonts and the built-in bitmap fonts have no glyph for Hebrew, Arabic or the Arabic presentation forms. A character without a glyph in any font is not drawn and takes no width. There is no replacement box. The other characters close the gap.

| Text | On screen |
|---|---|
| Hebrew and Arabic letters, points and vowel signs | nothing (seen) |
| A title of Hebrew or Arabic letters only | an empty line in Songs, an empty title in Now Playing (seen) |
| Digits, brackets and Latin letters in such a title | drawn, in stored order (seen) |
| Direction marks, embeddings and overrides (U+200E, U+200F, U+202A to U+202E) | nothing (seen) |
| A combining accent behind a Latin letter | the accent beside the letter (seen) |
| Emoji in library titles, stored as two surrogates of three bytes | nothing (seen) |
| Greek, Cyrillic, Chinese, Japanese and Korean | drawn (seen) |

A row with an empty title can still be selected and played (seen). In the song list these titles follow the Latin ones (seen). Quick scroll shows the digits picture for them, as for a title that starts with a digit (seen with Arabic titles).

Accents are not placed over a letter. Compose the text with `NativeString_Compose` before drawing it. The import composes a string only when its string header in the iTunesDB has 0 in byte `+0x8`. `Unicode_ComposePair` has no pair with a Hebrew point. Of Arabic it has the letters with madda and hamza.

## Alignment

Text is left, centred or right (`TextAlign_*`). A text view gets it from `TextViewDescriptor_align`, which has other numbers: 1 left, 2 right, 3 centred. No value follows the direction of the text, and every View resource has one of the three.

`TextAlign_Right` moves a line and leaves its characters in stored order (seen). With `GraphicsContext_DrawUtf8InWidth` a right-aligned text that does not fit starts at the left edge and runs past the width (seen). Set the clip, or use `GraphicsContext_DrawUtf8Truncated`.

There is one set of View and layout resources for all 21 languages. The language resources hold strings and the date and time formats (`Resource_LDTm`). No view or layout has a flag that mirrors it.

## Text that does not fit

- `TextTruncation_End` keeps the head and draws the ellipsis at the right. `TextTruncation_Start` draws the ellipsis at the left and keeps the tail. The tail is the end of the stored text.
- A text view takes the mode from `TextViewDescriptor_truncation`.
- A wrapped view with a truncation mode breaks lines only at spaces and newlines.
- A selected row and a long title scroll in a `MarqueeTextView`. The text moves to the left and has no setting for the direction. `MarqueeTextView_UpdateText` draws the lines into `MarqueeLine_cache` when it finds another text or another view width. Every draw calls it. `MarqueeTextView_SetText` alone does not draw them.

## Line breaks

`LineBreak_GetPairAction` knows Hebrew and Arabic. Their letters follow the rules of Latin letters: a break is allowed after a space and not inside a word. Points, vowel signs and the direction marks up to U+202E stay with the character before them. Such a mark behind a space also blocks the break there. The Hebrew maqaf allows no break behind it. The function reads constant tables, so your own layout code can call it for each pair of characters.

## Draw right-to-left text

Work on lines, after the line breaks. Text that is reordered as a whole and wrapped afterwards shows its lines in the wrong order.

1. Add the missing glyphs. See `ScalableFont_GetGlyphIndex_slot`, `ScalableFont_GetGlyphMetrics_slot` and `ScalableFont_RenderGlyph_slot`. Every character you draw must be in the glyph set of the font before the glyphs are built.
2. Shape Arabic text before anything measures it. Shaped letters have other widths. Give the view or the call the shaped text, so that measuring and drawing see the same characters.
3. Hook `Text_DrawLine_entry`. It gets each line of a text view, a wrapped text and a marquee once per drawing pass. The line can be wider than `width`. Call `GraphicsContext_FitWidth` on the stored text first and keep that many characters. Reorder them, mirror their brackets and pass the copy on with its own `count`. The copy may live on the stack, since `Text_DrawLine` keeps no pointer.
4. Hook `GraphicsContext_DrawUtf8Truncated_entry` for text with an ellipsis. Pass on text that fits unchanged: it goes to `Text_DrawLine` and step 3 reorders it. For text that does not fit, call `GraphicsContext_FitWidth` with the width less the ellipsis, reorder the part to keep and add the ellipsis. It goes to the left with `TextTruncation_End` and to the right with `TextTruncation_Start`. Pass the result on with `TextTruncation_None`, and tell the hook of step 3 to leave it alone.
5. Change `align` to `TextAlign_Right` for a line of a right-to-left paragraph, and leave `TextAlign_Center` alone. The line alone does not tell the direction of its paragraph, since a later line can start with a Latin word. Take the direction from the start of the whole text, for example in a hook on `TextView_DrawString_entry`.

Test hooks for steps 3 and 4 reversed lines with Hebrew letters (seen):

- Wrapped, right-aligned text and the titles and artists in Songs came out reversed line by line.
- A line that did not fit showed the end of the text with `TextAlign_Left` and ran past the width with `TextAlign_Right`. With the `GraphicsContext_FitWidth` call it showed the start of the text inside the width with both.
- A row in Songs with an ellipsis stayed in stored order without step 4. With step 4 it showed the ellipsis at the left and the start of the title at the right.

These points need care:

- Reordering keeps the width of a line. Shaping, and dropping or adding a character, changes it.
- The last line of a wrapped view with a truncation mode arrives with all the text that is left. That text can hold newlines.
- A note passes `layout` with its links. They count characters in stored order, so a reordered line with a link underlines the wrong characters. Leave lines with `layout` alone or move the links too.
- `TextView_wrapped_lines` keeps pointers into the text of the last layout. A hook on `TextView_DrawString_entry` that passes a temporary copy of a wrapped text must set `TextView_text_changed` before every draw.
- `MarqueeTextView_UpdateText` compares the new text with `MarqueeTextView_text`. Keep the stored order there. Text in another order would restart the scroll on every draw.
- Text drawn with `GraphicsContext_DrawUtf8` passes neither hook. The calendar and the debug texts use it. The closed captions use `GraphicsContext_DrawUtf16`.
- A mirrored marquee needs its own copy of the cached line. The sites are `MarqueeTextView_Draw_CopyVisibleRect_call` and `MarqueeTextView_Draw_CopyWrappedRect_call`.

## Text outside `TextView_DrawString`

A hook on `TextView_DrawString_entry` misses these texts:

| Text | Drawn with |
|---|---|
| Scrolling rows and titles | `MarqueeTextView_Draw`, from cached lines |
| Option bar labels, Genius slider labels | `GraphicsContext_DrawWrappedUtf8` |
| Search keyboard | `GraphicsContext_DrawUtf8InWidth` |
| Calendar weekdays and day numbers | `GraphicsContext_DrawUtf8` |
| The text view class of `FadingTextView_vtable`, which nothing was found to use | `GraphicsContext_DrawUtf8Truncated` |
| Debug texts (`WindowManager_DrawDebugText`, `GameGraphics_DrawDebugTextOverlay`) | `GraphicsContext_DrawUtf8` |
| Subtitles of a video | `GraphicsContext_DrawWrappedCharacters` |
| Closed captions | `GraphicsContext_DrawUtf16`, one character for each cell |
