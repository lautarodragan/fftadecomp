/* Source reuse: shubshub/fftadecomp aac1e1343862fc1cfc96148120ca2c6e1336334b, src/080178A4.c.
 * No independent-authorship claim or additional license grant; original notices retained. */
/* Upstream reuse/adaptation: https://github.com/shubshub/fftadecomp
 * aac1e1343862fc1cfc96148120ca2c6e1336334b, src/080178A4.c
 * Git blob 316f6301ebb961bf95f732072eb5817888131463.
 * Original body unchanged; original export-name-only adaptation.
 */
/* 0x080178A4 DrawListRow */
#include "windows/window.h"

void CpuSet(const void *source, void *destination, u32 control)
    __asm__("CpuSet");

void DrawListRow(List *list, s8 row)
{
    u8 stride = list->inner_width;
    u16 first = (u16)((list->top_row + row) << 1) % (list->stored_rows << 1);
    u16 *row_tiles = list->tilemap + stride * first;
    u16 *copy = list->screen + (row << 1) * list->stride;
    /* The ROM keeps the remainder twice: r0 scales the source row
     * (0x080178D0) and sl, set at 0x080178E4, is the callback's row counter,
     * advanced at 0x0801790E only when the callback is present. */
    u16 line = first;
    u16 i;

    for (i = 0; i < 2; i++) {
        CpuSet(row_tiles, copy, ((stride * sizeof(u16)) >> 1) & 0x1FFFFF);
        if (list->get_row_palette) {
            u8 palette = list->get_row_palette(list->context, line++ >> 1);
            copy[0] = (row_tiles[0] & 0xFFF) | (palette << 12);
            copy[1] = (row_tiles[1] & 0xFFF) | (palette << 12);
        }
        if (list->flags & LIST_RIGHT_ICON) {
            copy[stride - 2] = (row_tiles[stride - 2] & 0xFFF) | 0xD000;
            copy[stride - 1] = (row_tiles[stride - 1] & 0xFFF) | 0xD000;
        }
        row_tiles += list->inner_width;
        copy += list->stride;
    }
}
