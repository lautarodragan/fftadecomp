/* Source reuse: shubshub/fftadecomp aac1e1343862fc1cfc96148120ca2c6e1336334b, Parked/080144F4/080144F4.c; original notices retained, no additional license grant. */
/* 0x080144F4 MeasureTextBlockWidth */
#include "text/text.h"
#include "text/text_context.h"

extern u16 MeasureChoiceText(const u8 *data, u16 *total);
extern u16 GetGlyphWidth(u16 index);
extern u16 RoundUpToMultiple(u16 value, u16 multiple);

/* The longest line of all pages. */
u16 MeasureTextBlockWidth(const u8 *text, u8 round_to_tiles)
{
    const u8 *cursor = text;
    u8 variable_text[TEXT_VARIABLE_BYTES];
    u8 character_name[TEXT_VARIABLE_BYTES];
    u16 width;
    u16 longest = 0;
    int finished;
    u8 code;

    do {
        width = 0;
        finished = 0;
        while (*cursor != 0) {
            if (*cursor == TEXT_CODE) {
                code = cursor[1];
                cursor += 2;
                switch (code) {
                case TEXT_SPACE:
                    width += gTextContext.fixed_width != 0 ? TEXT_FIXED_WIDTH : TEXT_SPACE_WIDTH;
                    break;
                case TEXT_CLEAR:
                case TEXT_NEW_LINE:
                    finished = 1;
                    break;
                case TEXT_VARIABLE:
                    WriteTextVariable(variable_text, *cursor);
                    width += MeasureTextBlockWidth(variable_text, 0);
                    cursor++;
                    break;
                case TEXT_FORMAT_F:
                    cursor += 2;
                    break;
                case TEXT_CHARACTER_NAME:
                    WriteCharacterName(character_name, *cursor);
                    width += MeasureTextBlockWidth(character_name, 0);
                    cursor++;
                    break;
                case TEXT_ICON:
                    width += 16;
                    cursor++;
                    break;
                case TEXT_MOVE_LEFT:
                    width -= *cursor;
                    cursor++;
                    break;
                case TEXT_MOVE_RIGHT:
                    width += *cursor;
                    cursor++;
                    break;
                case TEXT_SOUND:
                case TEXT_COLOR:
                case TEXT_PAUSE:
                    cursor++;
                    break;
                case TEXT_CHOICE:
                    cursor -= 2;
                    cursor += MeasureChoiceText(cursor, &width);
                    break;
                case TEXT_WAIT_LAST:
                case TEXT_UNUSED_B:
                case TEXT_AUTO:
                case TEXT_WAIT:
                case TEXT_SLOW:
                case TEXT_WAIT_FOR_CALLER:
                case TEXT_FAST:
                case TEXT_ALIGN_RIGHT:
                    break;
                }
                if (finished == 1)
                    break;
            } else {
                width += GetGlyphWidth(((cursor[0] << 8) | cursor[1]) & 0x7FFF);
                cursor += 2;
            }
        }
        if (longest < width)
            longest = width;
    } while (*cursor != 0);

    return round_to_tiles != 0 ? RoundUpToMultiple(longest, 8) : longest;
}
