/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/08013570.c
 * Original SHA-256: 38324e37f5ccff392dfc62891c3ac052e90fd4679990bc09e2fe3bbea97cc3a8
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
/* 0x08013570 PlaceTextPenWithOffset */
#include "text/text.h"

extern void CpuSet(const void *source, void *destination, u32 control);

enum { CPU_SET_FILL = 0x01000000 };

void PlaceTextPenWithOffset(TextPen *pen, void *tiles, u8 line_width, u8 offset_y)
{
    u16 no_columns;
    u16 no_glyph;

    pen->tiles = tiles;
    pen->destination = tiles;
    pen->x = 0;
    pen->color = 0;
    pen->offset_y = offset_y;
    pen->line_width = line_width;
    pen->line = 0;
    no_columns = 0;
    CpuSet(&no_columns, pen->columns, CPU_SET_FILL | sizeof(pen->columns) / 2);
    no_glyph = 0;
    CpuSet(&no_glyph, pen->glyph, CPU_SET_FILL | sizeof(pen->glyph) / 2);
}
