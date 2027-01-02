/* 0x080154D8 DrawTextBlock */
#include "text/text.h"
#include "text/text_context.h"
#include "windows/window.h"

/* Draws all lines up to the end or to '@c'. tiles must be tiles of the layer; width, x and y
 * are the ones of the text in tiles, for the icons. */
void DrawTextBlock(TextPen *pen, u8 *tiles, const u8 *text, u8 width,
                   u8 x, u8 y, u8 fixed_width, TextLayer *layer, u16 window_flags)
{
    const u8 *cursor = text;
    const u8 *resume = 0;
    u8 *line = tiles;
    u8 variable_text[TEXT_VARIABLE_BYTES];
    u8 code;

    gTextContext.fixed_width = fixed_width;
    PlaceTextPen(pen, tiles);
    if ((s16)window_flags & (WINDOW_NOTICE | WINDOW_BUBBLE))
        SetTextPenColor(pen, TEXT_COLOR_ON_LIGHT);

    for (;;) {
        code = *cursor;
        if (code == 0) {
            if (resume) {
                cursor = resume;
                resume = 0;
                continue;
            }
            gTextContext.fixed_width = 0;
            return;
        }
        if (code & TEXT_GLYPH_FLAG) {
            DrawGlyph(pen, (u16)((code << 8) | cursor[1]) & 0x7FFF);
            cursor += 2;
        } else if (code == TEXT_CODE) {
            switch (cursor[1]) {
            case TEXT_WAIT_LAST:
            case TEXT_UNUSED_B:
            case TEXT_AUTO:
            case TEXT_WAIT:
            case TEXT_SLOW:
            case TEXT_WAIT_FOR_CALLER:
            case TEXT_FAST:
                cursor += 2;
                break;
            case TEXT_CLEAR:
                gTextContext.fixed_width = 0;
                return;
            case TEXT_NEW_LINE:
                line += width << 6;
                PlaceTextPen(pen, line);
                if ((s16)window_flags & (WINDOW_NOTICE | WINDOW_BUBBLE))
                    SetTextPenColor(pen, TEXT_COLOR_ON_LIGHT);
                cursor += 2;
                break;
            case TEXT_SPACE:
                MoveTextPen(pen, gTextContext.fixed_width ? TEXT_FIXED_WIDTH : TEXT_SPACE_WIDTH);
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
            case TEXT_CHARACTER_NAME:
                WriteCharacterName(variable_text, cursor[2]);
                cursor += 3;
                resume = cursor;
                cursor = variable_text;
                break;
            case TEXT_ICON:
                {
                    u16 tile = (tiles - layer->tiles) >> 5;

                    DrawTextIcon(cursor[2], pen, layer, width, x, y, tile, window_flags);
                }
                cursor += 3;
                break;
            }
        }
    }
}
