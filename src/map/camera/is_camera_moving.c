/* 0x0801BDB0 IsCameraMoving */
#include "map/map.h"

u8 IsCameraMoving(void)
{
    return gMapView.motion.active;
}
