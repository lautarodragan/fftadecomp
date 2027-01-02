/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ee15e50544c499f1d3c7656af3908184ba3c83e1
 * Original file: Parked/080153FC/080153FC.c
 * Original SHA-256: d4e81523f1a5f944d0b71f4c56dfb7e20e6f3bb35b17ea8ce7085b2c4cab0da8
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 * Adaptation: include paths pinned under include/abi/upstream/shubshub/pin-ee15e505.
 */
/* 0x080153FC DrawChoiceText */
#include "text/text.h"

extern const u8 gChoiceMark[];
extern void *memcpy(void *destination, const void *source, u32 size);

/* text: '@S', a byte (0x10: side by side with room for the hand before both), two texts. */
u16 DrawChoiceText(TextPen *pen, void *unused_tiles, const u8 *text, u8 color, u8 unused_width)
{
    u8 mark[3];
    const u8 *cursor;
    u8 single = 1;
    u8 layout;

    memcpy(mark, gChoiceMark, sizeof(mark));
    layout = text[2] & 0xF0;
    if (layout != 0)
        single = layout != 0x10;
    cursor = text + 3;
    MoveTextPen(pen, 2);
    DrawTextLine(pen, 0, mark, color, 0);
    MoveTextPen(pen, -2);
    cursor += DrawTextLine(pen, 0, cursor, color, 0);
    if (single) {
        MoveTextPen(pen, 0x10);
    } else {
        MoveTextPen(pen, 2);
        DrawTextLine(pen, 0, mark, color, 0);
        MoveTextPen(pen, -2);
    }
    cursor += DrawTextLine(pen, 0, cursor, color, 0);
    return cursor - text;
}
