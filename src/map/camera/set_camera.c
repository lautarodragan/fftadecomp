/* 0x0801E5E0 SetCamera */
#include "map/map.h"

extern void UpdateMapScroll(void);
extern void ScrollBackdrop(void);

void SetCamera(int x, s16 y)
{
    unsigned int height_changed = 0;
    MapView *view = &gMapView;

    view->camera_x = x;
    if (view->camera_y != y) {
        view->camera_y = y;
        height_changed = 1;
    }
    UpdateMapScroll();
    if (height_changed)
        ScrollBackdrop();
}
