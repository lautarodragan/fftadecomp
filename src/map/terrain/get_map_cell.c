/* Imported shubshub/fftadecomp f6df61ff17768901c47265fab4b261ca541e802c src/0801CBF8.c; original notices retained; no additional license grant. */
/* 0x0801CBF8 GetMapCell */
#include "map/map.h"

MapCell *GetMapCell(u8 column, u8 row)
{
    return &(gMapGrid.cells + row * gMapGrid.width)[column];
}
