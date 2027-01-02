/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ece7856b4816550174d46a7e6e9b246a5a70a54c
 * Original file: src/0801BB94.c
 * Original SHA-256: bce757873f12ef469809e4ec352113d94b65107c39dbcc27ff6a40e6c7d3325f
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred. Local verification recorded in data/upstream-imports.json.
 */
/* 0x0801BB94 MoveCameraEased */
#include "map/map.h"

extern void InitializeLine(MapLine *line, s32 x, s32 y, s32 end_x, s32 end_y);
extern u16 Sqrt(u32 number);

/* The speed starts at minimum_speed, grows by step to the middle of the way and falls after
 * it. maximum_speed is stored and never read. */
u8 MoveCameraEased(u16 x, u16 y, u8 minimum_speed, u8 maximum_speed, u8 step)
{
    CameraMotion *motion = &gMapView.motion;
    MapView *view;
    s16 target_x;
    s16 target_y;
    s16 distance_x;
    s16 distance_y;
    u16 distance;
    u16 pixels;

    if ((s16)x == gMapView.camera_x && (s16)y == gMapView.camera_y)
        return 0;

    view = &gMapView;
    target_x = x;
    target_y = y;
    distance_x = target_x - view->camera_x;
    distance_y = target_y - view->camera_y;
    distance = Sqrt((distance_x * distance_x + distance_y * distance_y) << 8);
    pixels = distance >> 4;
    motion->target_x = x;
    motion->target_y = y;
    motion->minimum_speed = minimum_speed;
    motion->maximum_speed = maximum_speed;
    motion->speed_step = step;
    motion->current_speed = minimum_speed;
    motion->half_distance = distance >> 5;
    motion->slowing = 0;
    InitializeLine(&motion->line_x, view->camera_x, 0, target_x, pixels);
    InitializeLine(&motion->line_y, view->camera_y, 0, target_y, pixels);
    motion->active = 1;
    motion->eased = 1;
    return 1;
}
