/* Upstream reuse/adaptation: shubshub/fftadecomp contributors; commit aac1e1343862fc1cfc96148120ca2c6e1336334b; Parked/08014778/08014778.c.
 * Whole original582B; preserve existing exported entry by symbol-name adaptation only. */
/* 0x08014778 MeasureTextWidth */
#include "text/text.h"
#include "text/text_context.h"

extern s32 GetGlyphWidth(s32 index);

/* Up to the end of the line. An '@r' is not expected, and would never end. */
u16 MeasureTextWidth(const u8 *text)
{
    u8 variable_text[TEXT_VARIABLE_BYTES];
    s32 short_glyphs = 0;
    s16 width = 0;

    while (*text != 0) {
        if (*text == TEXT_SHORT_GLYPHS) {
            short_glyphs = 1;
        } else if (!short_glyphs) {
            if (*text & TEXT_GLYPH_FLAG) {
                width += GetGlyphWidth((u16)(text[0] << 8 | text[1]) & 0x7FFF);
                text += 2;
                continue;
            }
            if (*text != TEXT_CODE)
                continue;
            switch (text[1]) {
            case TEXT_SPACE:
                width += gTextContext.fixed_width != 0 ? TEXT_FIXED_WIDTH : TEXT_SPACE_WIDTH;
                text += 2;
                break;
            case TEXT_VARIABLE:
                WriteTextVariable(variable_text, text[2]);
                width += MeasureTextWidth(variable_text);
                text += 3;
                break;
            case TEXT_FORMAT_F:
                text += 4;
                break;
            case TEXT_ICON:
                width += 16;
                text += 3;
                break;
            case TEXT_MOVE_LEFT:
                width -= text[2];
                text += 3;
                break;
            case TEXT_MOVE_RIGHT:
                width += text[2];
                text += 3;
                break;
            case TEXT_SOUND:
            case TEXT_COLOR:
            case TEXT_PAUSE:
                text += 3;
                break;
            case TEXT_WAIT_LAST:
            case TEXT_UNUSED_B:
            case TEXT_AUTO:
            case TEXT_WAIT:
            case TEXT_SLOW:
            case TEXT_WAIT_FOR_CALLER:
            case TEXT_FAST:
            case TEXT_ALIGN_RIGHT:
                text += 2;
                break;
            case TEXT_CLEAR:
            case TEXT_NEW_LINE:
                return width;
            }
            continue;
        } else {
            width += GetGlyphWidth(*text - 1);
        }
        text++;
    }
    return width;
}
