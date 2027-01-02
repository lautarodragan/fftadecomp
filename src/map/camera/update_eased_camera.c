/* 0x0801B898 UpdateEasedCamera */
#include "map/map.h"

extern void AdvanceLine(MapLine *line, u8 steps);

void UpdateEasedCamera(void)
{
    CameraMotion *motion = &gMapView.motion;

    AdvanceLine(&motion->line_x, motion->current_speed);
    AdvanceLine(&motion->line_y, motion->current_speed);
    SetCamera((s16)motion->line_x.x, (s16)motion->line_y.x);
    if (motion->slowing == 0) {
        if (motion->line_x.remaining <= motion->half_distance)
            motion->slowing = 1;
        if (motion->slowing == 0) {
            motion->current_speed += motion->speed_step;
            goto check_end;
        }
    }
    motion->current_speed -= motion->speed_step;
    if (motion->current_speed < motion->minimum_speed)
        motion->current_speed = motion->minimum_speed;
check_end:
    if (motion->target_x == gMapView.camera_x && motion->target_y == gMapView.camera_y)
        motion->active = 0;
}
