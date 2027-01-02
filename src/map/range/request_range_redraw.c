/* 0x0801D918 RequestRangeRedraw */
#include "map/map.h"

void RequestRangeRedraw(void)
{
    gMapView.flags |= MAP_REDRAW_RANGE;
}
