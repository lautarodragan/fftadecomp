/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/0801539C.c
 * Original SHA-256: 67381b7fb039088197aa758622404150f7d7aac9caa1a4b8efa770f7397014b1
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
#include "ffta/types.h"

typedef struct TextState TextState;

extern void PlaceTextPen(TextState *state, const void *source);
extern u16 MeasureTextWidth(const u8 *text);
extern void MoveTextPen(TextState *state, s16 amount);
/* Keep this caller's original halfword result and byte argument views. */
extern u16 DrawTextLine(TextState *state, void *buffer, const u8 *text,
                                    u8 style, u8 mode);

static inline s16 centered_text_offset(const u8 *text, u8 width)
{
    u16 text_width = MeasureTextWidth(text);

    return (width * 8 - text_width) / 2;
}

/* Complete target: 0x0801539C..0x080153FC, 96 bytes. */
u16 DrawTextCentered(TextState *state, void *buffer, const u8 *text,
                                     u8 style, u8 width);

u16 DrawTextCentered(TextState *state, void *buffer, const u8 *text,
                                     u8 style, u8 width)
{
    s16 offset;

    PlaceTextPen(state, buffer);
    offset = centered_text_offset(text, width);
    MoveTextPen(state, offset);
    return DrawTextLine(state, buffer, text, style, 0);
}
