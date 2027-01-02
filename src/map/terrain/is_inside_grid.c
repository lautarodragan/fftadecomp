/* 0x0801CD7C IsInsideGrid */
#include "map/map.h"

/* The array, not the part with cells: for that IsMapCell. */
u32 IsInsideGrid(int column_arg, int row_arg)
{
    u16 row_halfword = row_arg;
    int column = (s16)column_arg;
    int row;

    if (column < 0)
        goto outside;
    if (column > MAP_CELLS - 1)
        goto outside;
    row = (s16)row_halfword;
    if (row < 0)
        goto outside;
    if (row > MAP_CELLS - 1)
        goto outside;
    return 1;
outside:
    return 0;
}
