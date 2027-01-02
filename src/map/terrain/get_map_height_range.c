/* 0x0801CD6C GetMapHeightRange */
#include "map/map.h"

void GetMapHeightRange(u8 *highest, u8 *lowest)
{
    MapGrid *grid = &gMapGrid;

    *highest = grid->highest;
    *lowest = grid->lowest;
}
