/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ece7856b4816550174d46a7e6e9b246a5a70a54c
 * Original file: src/0801BA20.c
 * Original SHA-256: 8e1dbd4c90e9d21a8eacc7056ef8fd16d974d4403366dc670ba9bdc59bd02bc4
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred. Local verification recorded in data/upstream-imports.json.
 */
/* 0x0801BA20 MoveCameraAtSpeed */
#include "map/map.h"

extern void InitializeLine(MapLine *line, s32 x, s32 y, s32 end_x, s32 end_y);
extern u16 Sqrt(u32 number);
extern s32 Div(s32 number, s32 divisor);
extern s32 Mod(s32 number, s32 divisor);

/* x and y: the corner of the screen on the map. */
u16 MoveCameraAtSpeed(s16 x, s16 y, u16 speed)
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
    frames = Div(distance, speed);
    if (Mod(distance, speed) != 0)
        frames++;
    gMapView.motion.target_x = x;
    gMapView.motion.target_y = y;
    InitializeLine(&gMapView.motion.line_x, gMapView.camera_x, 0, x, frames - 1);
    InitializeLine(&gMapView.motion.line_y, gMapView.camera_y, 0, y, frames - 1);
    gMapView.motion.active = 1;
    gMapView.motion.eased = 0;
    return frames;
}
