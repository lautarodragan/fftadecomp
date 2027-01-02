/* 0x0801CD28 SetCellFlags */
#include "map/map.h"

void SetCellFlags(u8 column, u8 row, u8 flags)
{
    s32 row_start = gMapGrid.width;
    MapCell *cell;

    row_start *= row;
    cell = gMapGrid.cells + row_start;
    cell += column;
    cell->flags = flags;
}
