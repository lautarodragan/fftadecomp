/* 0x0801E648 HasFrontMapLayer */
#include "map/map.h"

u8 HasFrontMapLayer(void)
{
    return (gMapView.front_background >> 7) ^ 1;
}
