/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ece7856b4816550174d46a7e6e9b246a5a70a54c
 * Original file: src/0801A060.c
 * Original SHA-256: bf744045f342fae839028132c54a241b2728574d3991ff2fdfaa997d66f4f39f
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred. Local verification recorded in data/upstream-imports.json.
 */
/* 0x0801A060 ResetMapView */
#include "map/map.h"

extern void (*const gClearBytes[])(void *destination, u32 size);
extern void SetUpMapLayers(void);
extern void ClearAnimationSlots(void *slots) __asm__("func_08020F34");
extern u8 gMapVBlankBusy __asm__("data_02009198");

enum { DEFAULT_CAMERA_SPEED = 16 };

/* Keeps the camera and the place of the cells. */
void ResetMapView(void)
{
    MapView *view = &gMapView;
    u16 camera_x = view->camera_x;
    u16 camera_y = view->camera_y;
    u16 scene_x = view->scene_x;
    u16 scene_y = view->scene_y;

    gClearBytes[0](view, sizeof(*view));
    view->camera_x = camera_x;
    view->camera_y = camera_y;
    view->scene_x = scene_x;
    view->scene_y = scene_y;
    SetUpMapLayers();
    view->flags = 0;
    view->motion.active = 0;
    view->motion.speed = DEFAULT_CAMERA_SPEED;
    view->first_animation = 0;
    ClearAnimationSlots(view->animation_slots);
    view->tilemap_runs = 0;
    view->front_cell_runs = 0;
    view->unknown_178 = 0;
    view->unknown_17c = 0;
    view->change.active = 0;
    gMapGrid.unknown_28 = 0;
    gMapVBlankBusy = 0;
}
