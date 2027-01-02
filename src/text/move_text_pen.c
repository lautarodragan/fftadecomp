/* Byte-identical upstream C import: c9e042201cbff2afeb0108cda849e8eb036ee382.
 * Linkage aliases only; no emitted instructions or helper implementations.
 * Local adaptation: hex dump removed from a comment. */
/* 0x08013728 MoveTextPen */
#include "text/text.h"

extern void CopyGlyphColumn(TextPen *pen, u32 destination, u32 source);
extern void ClearGlyphColumns(TextPen *pen, s32 first, s32 count);

void MoveTextPen(TextPen *pen, s16 pixels)
{
    s32 x;
    int offset;

    if (pixels == 0)
        return;

    x = pen->x;
    offset = x & 7;
    offset += pixels;
    pen->x = x + pixels;

    if (offset > 7)
        ClearGlyphColumns(pen, 0, 0);

    if (offset >= 0) {
        offset &= 0xFFF8;
        pen->destination += offset << 3;
    } else {
        offset = -offset;
        offset += 8;
        offset &= 0xFFF8;
        pen->destination -= offset << 3;
        CopyGlyphColumn(pen, 1, 7);
        CopyGlyphColumn(pen, 0, 6);
    }
}
