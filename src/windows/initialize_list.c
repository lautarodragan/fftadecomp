/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ece7856b4816550174d46a7e6e9b246a5a70a54c
 * Original file: src/08017528.c
 * Original SHA-256: 1abeb94a4cb0743c078a0601395429ddaa9d4f847c850634fa99242defc6ccbb
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred. Local verification recorded in data/upstream-imports.json.
 */
/* 0x08017528 InitializeList */
#include "windows/window.h"

extern void (*gClearBytes[])(void *destination, u32 size);

/* own_tilemap: inner_width columns and two rows for each of stored_rows. tile: first tile
 * of the texts. */
void InitializeList(List *list, u16 *tilemap, u16 *own_tilemap, u8 x, u8 y, u8 width,
                    u8 visible_rows, u8 stride, u16 tile, u8 palette, u16 row_count)
{
    gClearBytes[0](list, sizeof(*list));
    list->x = x;
    list->y = y;
    list->screen = tilemap + GetTilemapIndex(x, y, stride);
    list->tilemap = own_tilemap;
    list->inner_width = width;
    list->visible_rows = visible_rows;
    list->tile = tile;
    list->stride = stride;
    list->palette = palette;
    list->row_count = row_count;
    list->stored_rows = visible_rows + 1;
    list->width = width;
}
