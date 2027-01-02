/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/0801539C.c
 * Original SHA-256: 67381b7fb039088197aa758622404150f7d7aac9caa1a4b8efa770f7397014b1
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
/* 0x0801539C DrawTextCentered */
#include "text/text.h"

static inline s16 GetCenteringOffset(const u8 *text, u8 width)
{
    u16 text_width = MeasureTextWidth(text);

    return (width * 8 - text_width) / 2;
}

u16 DrawTextCentered(TextPen *pen, void *tiles, const u8 *text, u8 color, u8 width)
{
    s16 offset;

    PlaceTextPen(pen, tiles);
    offset = GetCenteringOffset(text, width);
    MoveTextPen(pen, offset);
    return DrawTextLine(pen, tiles, text, color, 0);
}
