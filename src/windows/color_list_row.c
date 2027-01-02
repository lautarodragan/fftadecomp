/* Imported from https://github.com/shubshub/fftadecomp; commit e1149cf7e771448e8d531abeded13923916237fc; src/0801799C.c; SHA256 0d2b34f68e576bcf2a468b147489624c50190bf7a0a66051182e2621c4df7c83; upstream contributors; original notices retained; no additional license grant inferred. Local adaptation: hex dump removed from a comment. */
/* 0x0801799C ColorListRow */
#include "windows/window.h"

void CpuSet(const void *source, void *destination, u32 control) __asm__("CpuSet");

/* palette 0xFF: the one of the list. */
void ColorListRow(List *list, s8 row, u8 palette, u8 width)
{
    u16 *row_tiles;
    u16 *copy;
    u8 stride;
    int start;
    int end;
    int size;
    int i;
    int j;

    stride = list->inner_width;
    row_tiles = list->tilemap
        + (u16)((u16)((list->top_row + row) << 1) % (list->stored_rows << 1)) * stride;
    copy = list->screen + (row << 1) * list->stride;

    if (palette == 0xFF)
        palette = list->palette;

    start = (list->flags & LIST_LEFT_ICON) ? 2 : 0;
    if (list->flags & LIST_RIGHT_ICON)
        end = width - 2;
    else
        end = width;

    /* The copy size in bytes, halved into the CpuSet halfword count as
     * src/0808AA18.c halves the same signed byte size.  Here the halving
     * folds: the ROM keeps end - start (0x08017A20, [sp, #8]) and masks it at
     * 0x08017A56.  The same-record sibling at 0x08017734 keeps the byte size
     * itself: (width - 2) << 1 before its loop (0x0801776E), asrs #1 at the
     * call (0x080177C4). */
    size = (end - start) * 2;
    for (i = 0; i < 2; i++) {
        for (j = start; j < end; j++)
            row_tiles[j] = (row_tiles[j] & 0xFFF) | (palette << 12);
        CpuSet(row_tiles + start, copy + start, (size / 2) & 0x1FFFFF);
        row_tiles += list->inner_width;
        copy += list->stride;
    }
}
