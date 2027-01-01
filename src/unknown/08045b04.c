#include "ffta/unsigned_types.h"
extern u8 *gNativeDetailContext;
struct NativeMenuGraphics {
    u8 unknown_00[24];
    u8 *planes;
};
extern struct NativeMenuGraphics gNativeMenuGraphics;
struct NativeMenuDisplay {
    u8 unknown_000[480];
    u16 *frame;
    u8 unknown_484[12];
    u8 columns;
    u8 rows;
};
extern struct NativeMenuDisplay gNativeMenuDisplay;
struct NativeCaptionResources {
    const u8 *entries[43];
    const u8 *caption;
};
extern const struct NativeCaptionResources gNativeCaptionResources;
extern u8 *ConfigureNativeMenuWindow(u32,u32,void*,void*,void*,void*,void*,void*,u32,u32,u32,u32,u32,u32,u32,u32,u32,u32);
extern void SnapshotNativeWindowRectangle(u32);
extern void DrawNativeTextFrame(u16*,u32,u32,u32,u32,u32,u32,u32);
extern u16 *NativeLayerCell(u32,u32,u32,u32);
extern void WriteNativeTilePairs(u32,u16*,u16,u16,u16);
extern void CopyNativeHalfwords(const void*,void*,u32);
extern u32 ProcessNativeEncodedText(void*,u32,const u8*,u32,u32);

void InitializeNativeDetailCaptionPanel(void) __asm__("CoreRegion_00045B04");
static inline u32 FillControl(u32 halfwords)
{
    return halfwords | 0x01000000;
}

static inline void ClearNativeTiles(void *destination,u32 halfwords)
{
    u16 zero;
    void *target;
    u16 *source = &zero;

    *source = 0;
    target = destination;
    CopyNativeHalfwords(&zero, target, FillControl(halfwords));
}

void InitializeNativeDetailCaptionPanel(void)
{
    ConfigureNativeMenuWindow(6,12,*(void **)(gNativeDetailContext+148),*(void **)(gNativeDetailContext+144),
        gNativeMenuGraphics.planes,gNativeMenuGraphics.planes +120,gNativeMenuGraphics.planes+240,gNativeMenuGraphics.planes+360,
        7,7,15,4,7,7,15,4,15,4);
    SnapshotNativeWindowRectangle(6);
    DrawNativeTextFrame(gNativeMenuDisplay.frame,gNativeMenuDisplay.columns,gNativeMenuDisplay.rows,
        0x800,gNativeMenuDisplay.columns,13,3,11);
    WriteNativeTilePairs(6,NativeLayerCell(6,1,1,1),0x24f,13,0xb000);
    ClearNativeTiles((void *)0x0600c9e0,0x1e0);
    ProcessNativeEncodedText(gNativeDetailContext+0xc4c,0x0600ca20,
        gNativeCaptionResources.caption,5,1);
}
