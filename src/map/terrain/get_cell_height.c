/* Imported from https://github.com/shubshub/fftadecomp, commit f6df61ff17768901c47265fab4b261ca541e802c; src/0801CC18.c; original SHA256 189d1660d847bc89a8874ecc68ea562040b7803f34229832d88a9a27545e6ab3; original notices retained; no additional license grant. */
/* 0x0801CC18 GetCellHeight */
#include "map/map.h"

u8 GetCellHeight(u8 column, u8 row)
{
    s32 row_start = gMapGrid.width;
    MapCell *cell;

    row_start *= row;
    cell = gMapGrid.cells + row_start;
    cell += column;
    return cell->height;
}
