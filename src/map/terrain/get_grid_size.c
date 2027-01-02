/* 0x0801CBE8 GetGridSize */
#include "map/map.h"

void GetGridSize(u8 *width, u8 *depth)
{
    MapGrid *grid = &gMapGrid;

    *width = grid->width;
    *depth = grid->depth;
}
