/* 0x0801CAE0 GetMapPixelBounds */
#include "engine/tasks/task_tree.h"
struct BattleScreenGridBounds {
    u8 unknown_00[46];
    u8 minimum_x;
    u8 minimum_y;
    u8 maximum_x;
    u8 maximum_y;
};
extern struct BattleScreenGridBounds gMapView;

void GetMapPixelBounds(u16 *output)
{
    u32 left = gMapView.minimum_x << 3;
    u32 top;
    u32 right;
    u32 bottom;
    output[0] = left;
    top = gMapView.minimum_y << 3;
    output[1] = top;
    right = (gMapView.maximum_x << 3) + 8;
    output[2] = right;
    bottom = (gMapView.maximum_y << 3) + 8;
    output[3] = bottom;
    output[4] = right - left;
    output[5] = bottom - top;
}
