/* 0x0801C960 MapToScreen */
#include "map/map.h"

void MapToScreen(s32 map_x, s32 map_y, u16 *screen_x, u16 *screen_y)
{
    u16 camera_x = gMapView.camera_x;
    s32 x = (s16)map_x;

    *screen_x = x - camera_x;
    {
        u16 camera_y = gMapView.camera_y;
        s32 y = (s16)map_y;

        *screen_y = y - camera_y;
    }
}
