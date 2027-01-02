/* 0x0801D8E8 CenterRangeOverlay */
#include "map/map.h"

extern void RequestRangeRedraw(void);

void CenterRangeOverlay(void)
{
    RangeOverlay *range = &gRangeOverlay;
    MapView *view = MAP_VIEW_OF(range);

    range->x = ((u16)view->camera_x - 8) & ~7;
    range->y = ((u16)view->camera_y - 48) & ~7;
    RequestRangeRedraw();
}
