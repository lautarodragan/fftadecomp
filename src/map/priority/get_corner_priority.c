/* 0x0801EC28 GetCornerPriority */
#include "map/front_cells.h"

u8 GetCornerPriority(s16 x, s16 y, s16 depth, u8 height, u8 width_log2, u8 height_log2)
{
    u8 priority;

    gCornerQuery = 1;
    priority = GetMapPriorityAt(x, y, depth, height, width_log2, height_log2);
    gCornerQuery = 0;
    return priority;
}
