/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/080135B8.c
 * Original SHA-256: 9fd544999a7408ba3caaae9ef73e6603a8444d12ad93b541d0e3ca0848ba590f
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
/* 0x080135B8 MoveTextPenToNextLine */
#include "text/text.h"

extern void CpuSet(const void *source, void *destination, u32 control);

enum { CPU_SET_FILL = 0x01000000 };

/* For pens placed with PlaceTextPenWithOffset. */
void MoveTextPenToNextLine(TextPen *pen, s8 offset_y)
{
    u16 zero[2];
    u16 *fill;
    u8 line_width = pen->line_width;

    pen->destination = pen->tiles + (++pen->line << 6) * line_width;
    pen->x = 0;
    pen->color = 0;
    pen->offset_y = offset_y;
    fill = &zero[0];
    *fill = 0;
    CpuSet(fill, pen->columns, CPU_SET_FILL | sizeof(pen->columns) / 2);
    fill = &zero[1];
    *fill = 0;
    CpuSet(fill, pen->glyph, CPU_SET_FILL | sizeof(pen->glyph) / 2);
}
