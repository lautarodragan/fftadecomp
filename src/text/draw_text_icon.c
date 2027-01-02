/* Imported from https://github.com/shubshub/fftadecomp, commit ce9961e68f9b1895829cf0e982d911f5959c1cd2; src/08016070.c; SHA256 b5b3e4364b3b6621efc25fd4daac0bc743a2ec498c18a539ee047f7fd38f3aea; original notices retained. */
/* 0x08016070 DrawTextIcon */
#include "text/text.h"
#include "windows/window.h"

extern u8 gDecompressionBuffer[] __asm__("data_02003CB0");
extern u8 LoadTextIcon(void *destination, u8 icon, u8 *missing);
extern void CpuSet(const void *source, void *destination, u32 control);

enum {
    ICON_HALFWORDS = 0x40,
    ICON_WIDTH = 16
};

/* The place in the tilemap is computed from the place of the pen in the tiles. tile_base:
 * first tile of the text. */
void DrawTextIcon(u8 icon, TextPen *pen, void *layer_arg, u8 width,
                  u8 x, u8 y, u16 tile_base, u16 window_flags)
{
    u8 missing = 0;
    /* The ROM copies the incoming pointer from r2 to sb at 0x080160AA,
     * between the missing-flag store and row = 0. */
    TextLayer *layer = layer_arg;
    u8 row = 0;
    u32 cells;
    u8 column;
    u8 top;
    u8 left;
    u16 tile;
    u16 *map;
    u8 palette_index;

    /* The difference and the shift are two operations on one register:
     * subs r1, r1, r0 at 0x080160BA, then lsrs r1, r1, #6. */
    cells = pen->destination - (gBackground2.tiles + tile_base * 32);
    cells >>= 6;
    while (cells >= width) {
        cells -= width;
        row += 2;
    }
    column = cells;

    top = (window_flags & (WINDOW_LEFT_CORNERS | WINDOW_RIGHT_CORNERS)) ? 2 : 1;
    if (window_flags & WINDOW_BUBBLE)
        left = (window_flags & WINDOW_BUBBLE_LEFT) ? 3 : 8;
    else
        left = 1;
    if (icon >= 0x81 && icon <= 0x85)
        top++;

    tile = tile_base + row * width + column * 2;
    map = &layer->tilemap[(y + top + row) * 32 + (x + left + column)];
    palette_index = LoadTextIcon(gDecompressionBuffer, icon, &missing);
    if (!missing) {
        tile += palette_index << 12;
        map[0] = tile++;
        map[1] = tile++;
        map[32] = tile++;
        map[33] = tile;
        CpuSet(gDecompressionBuffer, pen->destination, ICON_HALFWORDS);
    }
    MoveTextPen(pen, ICON_WIDTH);
}
