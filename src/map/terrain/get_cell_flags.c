/* 0x0801CD08 GetCellFlags */
#include "map/map.h"

/* enum MapCellFlag */
u8 GetCellFlags(u8 column, u8 row)
{
    s32 row_start = gMapGrid.width;
    MapCell *cell;

    row_start *= row;
    cell = gMapGrid.cells + row_start;
    cell += column;
    return cell->flags;
}
