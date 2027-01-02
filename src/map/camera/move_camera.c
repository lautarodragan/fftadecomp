/* 0x0801B938 MoveCamera */
#include "map/map.h"

extern void InitializeLine(MapLine *line, s32 x, s32 y, s32 end_x, s32 end_y);
extern u16 Sqrt(u32 number);
extern s32 Div(s32 number, s32 divisor);
extern s32 Mod(s32 number, s32 divisor);

/* x and y: the corner of the screen on the map. */
u32 MoveCamera(s16 x, s16 y)
{
    s16 distance_x;
    s16 distance_y;
    u16 distance;
    u16 frames;

    if (x == gMapView.camera_x && y == gMapView.camera_y)
        return 0;

    distance_x = x - gMapView.camera_x;
    distance_y = y - gMapView.camera_y;
    /* four bits of fraction */
    distance = (u16)Sqrt((u32)(distance_x * distance_x + distance_y * distance_y) << 8) >> 4;
    frames = Div(distance, gMapView.motion.speed);
    if (Mod(distance, gMapView.motion.speed) != 0)
        frames++;
    gMapView.motion.target_x = x;
    gMapView.motion.target_y = y;
    InitializeLine(&gMapView.motion.line_x, gMapView.camera_x, 0, x, frames - 1);
    InitializeLine(&gMapView.motion.line_y, gMapView.camera_y, 0, y, frames - 1);
    gMapView.motion.active = 1;
    gMapView.motion.eased = 0;
    return frames;
}
