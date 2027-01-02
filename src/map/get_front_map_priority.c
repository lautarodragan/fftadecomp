/* 0x0801E630 GetFrontMapPriority */
#include "map/map.h"

u8 GetFrontMapPriority(void)
{
    return gMapView.front_priority;
}
