/* Source reuse: shubshub/fftadecomp aac1e1343862fc1cfc96148120ca2c6e1336334b, src/08017734.c.
 * No independent-authorship claim or additional license grant; original notices retained. */
/* Upstream reuse/adaptation: https://github.com/shubshub/fftadecomp
 * aac1e1343862fc1cfc96148120ca2c6e1336334b, src/08017734.c
 * Git blob e7cbf75793d114c1bd4b6e4b5644ca9c9bf1d183.
 * Original body unchanged; original export-name-only adaptation.
 */
/* 0x08017734 DrawList */
#include "windows/window.h"

void CpuSet(const void *source, void *destination, u32 control)
    __asm__("CpuSet");

/* line: two for each row. The list goes round in its own tilemap. */
void DrawList(List *list, u16 row)
{
    u16 *source;
    u32 stride;
    s32 width;
    u16 index = row;
    u16 count = CountVisibleListRows(list) * 2;
    s32 i;
    u16 *destination;

    stride = list->inner_width;
    width = list->width;
    destination = list->screen;
    for (i = count; i != 0; i--, row++) {
        row = row % (list->stored_rows * 2);
        source = list->tilemap + row * stride;
        if (list->get_row_palette) {
            u8 palette = list->get_row_palette(list->context, index++ >> 1);
            s32 size;

            destination[0] = (source[0] & 0xFFF) | (palette << 12);
            destination[1] = (source[1] & 0xFFF) | (palette << 12);
            /* The byte size of the copy: the ROM forms (width - 2) << 1
             * before the loop (0x0801776A-0x08017770) and halves it with
             * asrs #1 at the call (0x080177C4), as src/0801799C.c halves
             * its byte size for the same CpuSet call. */
            size = (width - 2) * 2;
            CpuSet(source + 2, destination + 2, (size / 2) & 0x1FFFFF);
        } else {
            /* The same byte size for the whole row; the halving folds here,
             * as in src/0801799C.c, and the ROM loads width into r2 ahead of
             * the source and destination moves (0x080177D8). */
            s32 size = width * 2;

            CpuSet(source, destination, (size / 2) & 0x1FFFFF);
        }
        if (list->flags & LIST_RIGHT_ICON) {
            destination[stride - 2] = (source[stride - 2] & 0xFFF) | 0xD000;
            destination[stride - 1] = (source[stride - 1] & 0xFFF) | 0xD000;
        }
        destination += list->stride;
    }
}
