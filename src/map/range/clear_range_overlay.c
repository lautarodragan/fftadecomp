/* 0x0801D938 ClearRangeOverlay */
#include "map/map.h"

extern void (*gClearBytes[])(void *destination, u32 size);
extern void CpuFastSet(const void *source, void *destination, u32 control);

enum { CPU_SET_FILL = 0x01000000 };

void ClearRangeOverlay(void)
{
    RangeOverlay *range = &gRangeOverlay;
    u32 empty = range->empty_tile;

    CpuFastSet(&empty, range->tilemaps, CPU_SET_FILL | 0x1000);
    gClearBytes[0](range->corners, sizeof(range->corners));
    MAP_VIEW_OF(range)->flags |= MAP_REDRAW_RANGE;
}
