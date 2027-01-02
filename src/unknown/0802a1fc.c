#include "ffta/unsigned_types.h"
struct NativeShopBufferContext { u8 unknown00[20]; u32 buffer; };
extern struct NativeShopBufferContext gBackground2;
extern struct NativeShopBufferContext gBackground3;

extern void InitializeWindow(void *,u32,u32,u8,u8,u8,u8,u16,u8,u16,u16,u8);
extern void OpenWindow(void *,u8);
extern void SetListCursorFlags(void *,u8);

void InitializeNativeShopWindow(void *,u8,u8,u8,u8,u16,u8)
    __asm__("SceneTaskDependency_0002A1FC");
void InitializeNativeShopWindow(void *window,u8 field16,u8 field17,u8 field18,
                                u8 field19,u16 field20,u8 transition_mode)
{
    InitializeWindow(window,
        gBackground2.buffer,
        gBackground3.buffer,
        field16,field17,field18,field19,field20,32,5,1,12);
    OpenWindow(window,transition_mode);
    SetListCursorFlags((u8 *)window + 76,0);
    SetListCursorFlags((u8 *)window + 96,0);
}
