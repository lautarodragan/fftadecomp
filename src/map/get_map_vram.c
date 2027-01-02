/* 0x0801E68C GetMapVram */
#include "map/map.h"

void GetMapVram(u32 *tiles, u32 *front, u32 *back)
{
    MapView *view = &gMapView;

    *tiles = (u32)view->tile_vram;
    *front = (u32)view->front_vram;
    *back = (u32)view->back_vram;
}
