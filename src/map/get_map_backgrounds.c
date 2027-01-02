/* 0x0801E610 GetMapBackgrounds */
#include "map/map.h"

void GetMapBackgrounds(u8 *front, u8 *back)
{
    MapView *view = &gMapView;

    *front = view->front_background;
    *back = view->back_background;
}
