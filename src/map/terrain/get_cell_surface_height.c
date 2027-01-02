/* Imported from https://github.com/shubshub/fftadecomp, commit f6df61ff17768901c47265fab4b261ca541e802c; src/0801CC38.c; original SHA256 d8a94fb37a61366a3818846c7313c8e99e0f1f44809944aecdd1f96760837e95; original notices retained; no additional license grant. */
/* 0x0801CC38 GetCellSurfaceHeight */
#include "map/map.h"

/* Units stand one step lower in water. above_water 1: the height of the surface. */
s16 GetCellSurfaceHeight(u8 column, u8 row, u8 above_water)
{
    const MapCell *cell = &(gMapGrid.cells + row * gMapGrid.width)[column];
    s16 height = cell->height;

    if (!(above_water & 1) && (cell->flags & CELL_WATER))
        height--;
    return height;
}
