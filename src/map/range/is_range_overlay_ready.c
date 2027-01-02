/* 0x0801D8B8 IsRangeOverlayReady */
#include "map/map.h"

u32 IsRangeOverlayReady(void)
{
    if (gMapView.range.open == 0)
        return 0;
    if (gMapView.range.phase != 3)
        return 0;
    return 1;
}
