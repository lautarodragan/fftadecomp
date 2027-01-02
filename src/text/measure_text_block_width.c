#include "ffta/types.h"
#include "text/content_text.h" /* Source reuse: shubshub/fftadecomp aac1e1343862fc1cfc96148120ca2c6e1336334b, Parked/080144F4/080144F4.c; original notices retained, no additional license grant. */

// Complete [0x080144F4, 0x08014778): 644 bytes, 131 instructions,
// including the 89-entry inline jump table for the '@' control codes.

enum {
    TEXT_CONTROL_MARKER = 0x40,
    TEXT_CONTROL_SPACE = 0x73,
    TEXT_CONTROL_SEGMENT_END_C = 0x63,
    TEXT_CONTROL_SEGMENT_END_N = 0x6E,
    TEXT_CONTROL_CALLBACK = 0x25,
    TEXT_CONTROL_REFERENCE = 0x72,
    TEXT_CONTROL_SUBTRACT_WIDTH = 0x3C,
    TEXT_CONTROL_ADD_WIDTH = 0x3E,
    TEXT_CONTROL_INLINE_PAYLOAD = 0x53,
};

typedef struct {
    u8 unknown_00[0x13];
    u8 mode;
} TextSegmentMeasureControlView;

extern TextSegmentMeasureControlView gTextContext;

extern u16 WriteCharacterName(u8 *destination, u8 index);
extern u16 MeasureChoiceText(const u8 *data, u16 *total);
extern u16 GetGlyphWidth(u16 index);
extern u16 RoundUpToMultiple(u16 value, u16 multiple);

u16 MeasureTextBlockWidth(const u8 *encoded_text, u8 align_to_tile);

u16 MeasureTextBlockWidth(const u8 *encoded_text, u8 align_to_tile)
{
    const u8 *cursor = encoded_text;
    u8 callback_text[0x2C];
    u8 reference_text[0x2C];
    u16 segment_width;
    u16 maximum_width = 0;
    int segment_finished;
    u8 control_code;

    do {
        segment_width = 0;
        segment_finished = 0;
        while (*cursor != 0) {
            if (*cursor == TEXT_CONTROL_MARKER) {
                control_code = cursor[1];
                cursor += 2;
                switch (control_code) {
                case TEXT_CONTROL_SPACE:
                    segment_width += gTextContext.mode != 0 ? 0x10 : 6;
                    break;
                case TEXT_CONTROL_SEGMENT_END_C:
                case TEXT_CONTROL_SEGMENT_END_N:
                    segment_finished = 1;
                    break;
                case TEXT_CONTROL_CALLBACK:
                    WriteTextVariable(callback_text, *cursor);
                    segment_width += MeasureTextBlockWidth(callback_text, 0);
                    cursor++;
                    break;
                case 0x66:
                    cursor += 2;
                    break;
                case TEXT_CONTROL_REFERENCE:
                    WriteCharacterName(reference_text, *cursor);
                    segment_width += MeasureTextBlockWidth(reference_text, 0);
                    cursor++;
                    break;
                case 0x67:
                    segment_width += 0x10;
                    cursor++;
                    break;
                case TEXT_CONTROL_SUBTRACT_WIDTH:
                    segment_width -= *cursor;
                    cursor++;
                    break;
                case TEXT_CONTROL_ADD_WIDTH:
                    segment_width += *cursor;
                    cursor++;
                    break;
                case 0x21:
                case 0x6C:
                case 0x74:
                    cursor++;
                    break;
                case TEXT_CONTROL_INLINE_PAYLOAD:
                    cursor -= 2;
                    cursor += MeasureChoiceText(cursor, &segment_width);
                    break;
                case 0x61:
                case 0x62:
                case 0x6B:
                case 0x70:
                case 0x75:
                case 0x77:
                case 0x78:
                case 0x79:
                    break;
                }
                if (segment_finished == 1)
                    break;
            } else {
                segment_width += GetGlyphWidth(((cursor[0] << 8) | cursor[1]) & 0x7FFF);
                cursor += 2;
            }
        }
        if (maximum_width < segment_width)
            maximum_width = segment_width;
    } while (*cursor != 0);

    return align_to_tile != 0 ? RoundUpToMultiple(maximum_width, 8) : maximum_width;
}
