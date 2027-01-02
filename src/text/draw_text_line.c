/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ee15e50544c499f1d3c7656af3908184ba3c83e1
 * Original file: Parked/08015110/08015110.c
 * Original SHA-256: 1aec48382dece730a2ef5b11bdd1c79c14ae34b7523304c1be934eb0b8816b8a
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 * Adaptation: include paths pinned under include/abi/upstream/shubshub/pin-ee15e505.
 */
/* 0x08015110 DrawTextLine */
#include "text/text.h"

extern u8 gDecompressionBuffer[] __asm__("data_02003CB0");

extern u8 LoadTextIcon(void *destination, u8 code, u8 *missing);
extern void CpuSet(const void *source, void *destination, u32 control);

/* Draws a line at once. tiles is used only with place_pen; otherwise the line goes on where
 * the pen is. Returns the bytes up to and with the 0, '@n' or '@c'. Codes without a case
 * are not skipped: the line would never end. */
u16 DrawTextLine(TextPen *pen, void *tiles, const u8 *text,
                 u8 color, u8 place_pen)
{
    const u8 *cursor = text;
    u8 short_glyphs = 0;
    const u8 *resume = 0;
    u8 done = 0;
    u8 variable_text[TEXT_VARIABLE_BYTES];
    u8 code;

    if (place_pen)
        PlaceTextPen(pen, tiles);
    SetTextPenColor(pen, color);

    for (;;) {
        code = *cursor;
        if (code == TEXT_SHORT_GLYPHS) {
            short_glyphs = 1;
            cursor++;
            continue;
        }
        if (code == 0) {
            if (resume) {
                cursor = resume;
                resume = 0;
                continue;
            }
            cursor++;
            break;
        }
        if (!short_glyphs) {
            if (code & TEXT_GLYPH_FLAG) {
                DrawGlyph(pen, (u16)((code << 8) | cursor[1]) & 0x7FFF);
                cursor += 2;
            } else if (code == TEXT_CODE) {
                switch (cursor[1]) {
                case TEXT_CLEAR:
                case TEXT_NEW_LINE:
                    cursor += 2;
                    done = 1;
                    break;
                case TEXT_SPACE:
                    MoveTextPen(pen, TEXT_SPACE_WIDTH);
                    cursor += 2;
                    break;
                case TEXT_MOVE_LEFT:
                    MoveTextPen(pen, -cursor[2]);
                    cursor += 3;
                    break;
                case TEXT_MOVE_RIGHT:
                    MoveTextPen(pen, cursor[2]);
                    cursor += 3;
                    break;
                case TEXT_SOUND:
                case TEXT_PAUSE:
                    cursor += 3;
                    break;
                case TEXT_VARIABLE:
                    WriteTextVariable(variable_text, cursor[2]);
                    cursor += 3;
                    resume = cursor;
                    cursor = variable_text;
                    break;
                case TEXT_ICON:
                    {
                        u8 missing = 0;

                        LoadTextIcon(gDecompressionBuffer, cursor[2], &missing);
                        if (!missing) {
                            CpuSet(gDecompressionBuffer, pen->destination,
                                          0x40);
                            MoveTextPen(pen, 16);
                        }
                        cursor += 3;
                    }
                    break;
                case TEXT_SLOW:
                case TEXT_FAST:
                    cursor += 2;
                    break;
                }
            }
        } else {
            DrawGlyph(pen, code - 1);
            cursor++;
        }
        if (done)
            break;
    }
    return cursor - text;
}
