/* 0x0801B878 RequestMapRedraw */
#include "map/map.h"

void RequestMapRedraw(void)
{
    gMapView.flags |= MAP_REDRAW;
}
