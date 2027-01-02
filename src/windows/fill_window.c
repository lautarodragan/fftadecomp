/* Imported from https://github.com/shubshub/fftadecomp; commit e1149cf7e771448e8d531abeded13923916237fc; src/08016560.c; SHA256 d0ea539ca135207478478ceb8ed532bbc78580de831a7ba3cd0e25324141d80c; upstream contributors; original notices retained; no additional license grant inferred. */
/* 0x08016560 FillWindow */
#include "windows/window.h"

/* The rows below the two of the upper border, without the lower one. */
void FillWindow(void *tilemap, u8 width, u8 height, u16 flags,
                u8 stride, u16 inner_tile, u8 palette)
{
    u16 *buffer;
    u16 tile;
    u16 rows;
    u16 columns;
    s32 row;
    s32 x;

    if (width < 2 || height < 4)
        return;

    buffer = tilemap;
    columns = width;
    buffer += stride * 2;
    rows = height - 3;
    tile = inner_tile + (palette << 12);
    for (row = rows; row != 0; row--) {
        for (x = 0; x < columns; x++)
            buffer[x] = tile;
        buffer += stride;
    }
}
