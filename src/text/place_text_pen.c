/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/08013528.c
 * Original SHA-256: 4cef428267aa7077a5a5f68764b19d6c889fffc00f88824773805d7067596dd1
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
/* 0x08013528 PlaceTextPen */
#include "text/text.h"

extern void CpuSet(const void *source, void *destination, u32 control);

enum { CPU_SET_FILL = 0x01000000 };

void PlaceTextPen(TextPen *pen, void *tiles)
{
    u16 no_columns;
    u16 no_glyph;

    pen->tiles = tiles;
    pen->destination = tiles;
    pen->x = 0;
    pen->color = 0;
    pen->offset_y = 0;
    pen->line_width = 0;
    pen->line = 0;
    no_columns = 0;
    CpuSet(&no_columns, pen->columns, CPU_SET_FILL | sizeof(pen->columns) / 2);
    no_glyph = 0;
    CpuSet(&no_glyph, pen->glyph, CPU_SET_FILL | sizeof(pen->glyph) / 2);
}
