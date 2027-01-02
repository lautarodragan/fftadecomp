/* 0x0801BB0C MoveCameraInFrames */
#include "map/map.h"

extern void InitializeLine(MapLine *line, s32 x, s32 y, s32 end_x, s32 end_y);

u32 MoveCameraInFrames(s16 x, s16 y, u16 frames)
{
    if (x == gMapView.camera_x && y == gMapView.camera_y)
        return 0;
    gMapView.motion.target_x = x;
    gMapView.motion.target_y = y;
    InitializeLine(&gMapView.motion.line_x, gMapView.camera_x, 0, x, frames - 1);
    InitializeLine(&gMapView.motion.line_y, gMapView.camera_y, 0, y, frames - 1);
    gMapView.motion.active = 1;
    gMapView.motion.eased = 0;
    return frames;
}
