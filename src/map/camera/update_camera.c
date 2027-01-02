/* 0x0801BC94 UpdateCamera */
#include "map/map.h"

extern void UpdateEasedCamera(void);
extern void StepLine(MapLine *line);
extern u32 IsLineDone(MapLine *line);

void UpdateCamera(void)
{
    if (!gMapView.motion.active)
        return;
    if (gMapView.motion.eased == 1) {
        UpdateEasedCamera();
    } else {
        MapLine *line_x = &gMapView.motion.line_x;
        MapLine *line_y;

        StepLine(line_x);
        line_y = &gMapView.motion.line_y;
        StepLine(line_y);
        SetCamera((s16)line_x->x, (s16)line_y->x);
        if (IsLineDone(line_x)) {
            if (IsLineDone(line_y))
                gMapView.motion.active = 0;
        }
    }
}
