/* 0x0801E6F0 GetCamera */
#include "map/map.h"

void GetCamera(u16 *x, u16 *y)
{
    MapView *view = &gMapView;

    *x = view->camera_x;
    *y = view->camera_y;
}
