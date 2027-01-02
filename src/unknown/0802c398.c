#include "ffta/unsigned_types.h"
typedef signed short s16;

struct TaskView {
    u8 unknown_000[4];
    s16 x;
    s16 y;
    u8 unknown_008[4];
    void *unit;
    u16 flags;
};
struct UnitDrawing {
    u8 unknown_000[928];
    void *descriptor;
    void *list;
    u8 palette;
};
extern struct UnitDrawing *data_0200F440;
extern const u8 data_083916D0[];
extern const u8 data_083916E4[];
extern const u8 data_083916F2[];
extern const u8 data_083916FA[];
extern const u8 data_08391714[];
extern const u8 data_08391722[];
extern void SetDescriptorByte29(void *, u32);
extern void DrawOwnedList(void *, int, int, u32, u32, u32, u32, u32, u32, u32);
extern void DrawFrontSprite(const void *, int, int, u32, u32, u32, u32, u32, u32, u32, u32);
extern void DrawSprite(const void *, int, int, u32, u32, u32, u32, u32, u32, u32, u32);
extern u32 UnitBit14(const void *);

void TaskConstructor45_0002C398(struct TaskView *view)
{
    if ((u16)(view->flags & 16)) {
        SetDescriptorByte29(data_0200F440->descriptor, data_0200F440->palette);
        DrawOwnedList(data_0200F440->list, view->x + 44, view->y + 16, 0, 0, 0, 0, 0, 0, 0);
        DrawSprite(data_08391714, view->x + 28, view->y + 8, 0, 0, 0, 0, 0, 0, 0, 12);
        DrawSprite(data_08391722, view->x + 20, view->y, 1, 0, 0, 0, 0, 0, 1, 11);
    } else {
        u32 palette = 12;
        s16 x = view->x;
        u16 layer;

        if ((view->flags & 66) == 64)
            x -= 8;
        if (view->flags & 2)
            palette = 11;
        DrawFrontSprite(data_083916D0, x, view->y - 16, 0, 0, 0, 0, 0, 0, 0, palette);
        DrawFrontSprite(data_083916E4, view->x, view->y, 0, 0, 0, 0, 0, 0, 0, 12);
        if ((u8)UnitBit14(view->unit) != 0)
            DrawFrontSprite(data_083916F2, (view->flags & 64) ? view->x - 8 : view->x + 80, view->y, 0, 0, 0, 0, 0, 0, 0, 12);
        layer = 1;
        DrawFrontSprite(data_083916FA, (view->flags & 64) ? view->x : view->x + 80, view->y, layer, 0, 0,
                 1 & ~(view->flags >> 6), 0, 0, 0, 11);
    }
}
