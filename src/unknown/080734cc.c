#include "ffta/unsigned_types.h"
extern u8 *NativePanelSceneContext;
struct NativePanelBuffers {
    u8 unknown_00[12];
    u8 *buffer;
};
extern struct NativePanelBuffers NativePanelBufferState;
struct NativePanelLayouts {
    u8 unknown_000[229];
    u8 field_229;
    u8 unknown_230[12];
    u16 tile_base;
    u8 unknown_244[8];
    u16 *fill;
    u16 *frame;
    u8 unknown_260[8];
    u8 columns;
    u8 rows;
    u8 unknown_270[10];
    u8 mode;
    u8 row_count;
    u8 unknown_282[18];
    u8 field_300;
    u8 field_301;
    u8 field_302;
    u8 field_303;
};
extern struct NativePanelLayouts NativePanelLayouts;
extern u8 NativePanelResourceScratch[];
extern void *ConfigureNativePanelRecord(u32,u8,u32,u32,u8 *,u8 *,u8 *,u8 *,u32,u32,u32,u32,u32,u32,u32,u32,u32,u32) asm("RetailCall_0808a268");
extern void RenderNativePanelFrame(volatile u16 *,u32,u32,u32,u32,u32,u32) asm("RetailCall_08016344");
extern void FillNativePanelRows(volatile u16 *,u32,u32,u32,u32,u32,u32) asm("RetailCall_08016560");
extern u16 *ResolveNativePanelTilemap(u32,u32,u32,u32) asm("RetailCall_0808b8e4");
extern u32 LoadNativePanelResource(void *,u32,u32) asm("RetailCall_08018524");
extern void WriteNativePanelTileSequence(u32,u16 *,u32,u32) asm("RetailCall_08035678");
void InitializeNativeResourcePanel(void) asm("CoreScene34_000734CC");
static inline void DrawNativePanelResource(u32 flags,u16 *tiles,u8 *scratch)
{
    WriteNativePanelTileSequence(flags,tiles,LoadNativePanelResource(scratch,62,3),1);
    /* Dead store: makes flags a variable, so its constant is loaded before the calls. */
    flags = 0;
}

void InitializeNativeResourcePanel(void)
{
    u8 *scratch=NativePanelResourceScratch;
    u32 context_24=*(u32 *)(NativePanelSceneContext+24);
    u32 context_20=*(u32 *)(NativePanelSceneContext+20);
    u8 *buffer=NativePanelBufferState.buffer;

    ConfigureNativePanelRecord(3,12,context_24,context_20,
        buffer,buffer+144,0,0,11,3,8,9,11,3,8,9,8,9);
    NativePanelLayouts.mode=11;
    NativePanelLayouts.row_count=3;
    NativePanelLayouts.tile_base=375;
    NativePanelLayouts.field_229=0;
    NativePanelLayouts.field_300=1;
    NativePanelLayouts.field_301=1;
    NativePanelLayouts.field_302=6;
    NativePanelLayouts.field_303=6;
    RenderNativePanelFrame(NativePanelLayouts.frame,NativePanelLayouts.columns,NativePanelLayouts.rows,
        192,NativePanelLayouts.columns,5,12);
    FillNativePanelRows(NativePanelLayouts.fill,8,9,192,8,1,12);
    DrawNativePanelResource(0xc03e,ResolveNativePanelTilemap(3,1,1,1),scratch);
}
