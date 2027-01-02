/* 0x0801C918 WorldToMap */
#include "map/map.h"

void WorldToMap(s16 x, s16 y, s16 z, u16 *map_x, u16 *map_y, u16 *depth)
{
    *map_x = (x - z) >> 1;
    *map_x += gMapView.scene_x;
    *map_y = ((x + z) >> 2) - (y >> 1);
    *map_y += gMapView.scene_y;
    *depth = x + z;
}
