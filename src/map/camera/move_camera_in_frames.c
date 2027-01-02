/* 0x0801BB0C MoveCameraInFrames */
#include "engine/tasks/task_tree.h"
typedef signed short s16;
struct CoordinateCurve {
    int from_x,from_y,to_x,to_y,sign_x,sign_y;
    u32 delta_x,delta_y;
    int error,half_delta_y;
    u32 full_delta_y;
};
struct CoordinateTransitionPrefix {
    u8 unknown0[36];
    s16 current_x;
    s16 current_y;
    u8 unknown40[12];
    u8 active;
    u8 phase;
    u16 target_x;
    u16 target_y;
    struct CoordinateCurve curves[2];
};
typedef char CurveSize[sizeof(struct CoordinateCurve)==44?1:-1];
typedef char StatePrefixSize[sizeof(struct CoordinateTransitionPrefix)==148?1:-1];
extern struct CoordinateTransitionPrefix gMapView;
extern void InitializeCoordinateCurve(struct CoordinateCurve *,int,int,int,int);
u32 MoveCameraInFrames(u16 target_x,u16 target_y,u16 duration)
{
    if ((s16)target_x == gMapView.current_x &&
        (s16)target_y == gMapView.current_y)
        return 0;
    {
        u32 reset_phase = 0;
        int end_frame;
        gMapView.target_x = target_x;
        gMapView.target_y = target_y;
        InitializeCoordinateCurve(&gMapView.curves[0],
            gMapView.current_x,0,(s16)target_x,
            end_frame = (int)duration - 1);
        InitializeCoordinateCurve(&gMapView.curves[1],
            gMapView.current_y,0,(s16)target_y,end_frame);
        gMapView.active = 1;
        gMapView.phase = reset_phase;
    }
    return duration;
}
