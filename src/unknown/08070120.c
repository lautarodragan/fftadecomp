#include "ffta/unsigned_types.h"
struct NativeShopValuePanel {
    u8 *buffer;
    u8 unknown04[12];
    u8 origin;
    u8 row;
    u8 unknown18[4];
    u8 stride;
};
extern void FillNativeShopTiles(u16 *, u16, u8, u16);

void UpdateNativeShopValuePair(struct NativeShopValuePanel *, u16, u16)
    __asm__("SceneTaskDependency_00070120");
void UpdateNativeShopValuePair(struct NativeShopValuePanel *panel, u16 first, u16 second)
{
    FillNativeShopTiles((u16 *)(panel->buffer + (
        (panel->stride * (panel->row + 1) + panel->origin) * 2 + 26)), first, 12, 3);
    FillNativeShopTiles((u16 *)(panel->buffer + (
        (panel->stride * (panel->row + 1) + panel->origin) * 2 + 34)), second, 12, 3);
}
