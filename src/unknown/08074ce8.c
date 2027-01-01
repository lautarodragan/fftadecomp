#include "ffta/unsigned_types.h"
typedef signed int s32;
extern u8 *NativeChoiceWindowContext;
struct ChoiceWindowWorkspace {
    u8 unknown_00[16];
    u8 *buffer;
};
extern struct ChoiceWindowWorkspace NativeChoiceWindowWorkspace;
struct ChoiceWindowLayouts {
    u8 unknown_000[305];
    u8 field_305;
    u8 unknown_306[12];
    u16 tile_base;
    u8 unknown_320[36];
    u8 mode;
    u8 row_count;
    u8 unknown_358[18];
    u8 field_376;
    u8 field_377;
    u8 field_378;
    u8 field_379;
};
extern struct ChoiceWindowLayouts NativeChoiceWindowLayouts;
extern void *ConfigureNativeChoiceWindow(u32,u8,u32,u32,u8 *,u8 *,u8 *,u8 *,u32,u32,u32,u32,u32,u32,u32,u32,u32,u32) asm("RetailCall_0808a268");
extern u16 *ResolveNativeChoiceWindowCell(u32,u32,u32,u32) asm("RetailCall_0808b8e4");
extern void WriteNativeChoiceWindowTilePairs(u32,u16 *,u16,u16,u16) asm("RetailCall_0808b7c0");
void InitializeNativeModeChoiceWindow(u32) asm("CoreScene34_00074CE8");
void InitializeNativeModeChoiceWindow(u32 mode)
{
    u32 context_24=*(u32 *)(NativeChoiceWindowContext+24);
    u32 context_20=*(u32 *)(NativeChoiceWindowContext+20);
    u8 *buffer=NativeChoiceWindowWorkspace.buffer;
    s32 row;

    ConfigureNativeChoiceWindow(4,12,context_24,context_20,
        buffer,buffer+364,0,0,16,6,14,13,16,6,14,13,14,13);
    NativeChoiceWindowLayouts.mode=mode;
    NativeChoiceWindowLayouts.row_count=6;
    NativeChoiceWindowLayouts.tile_base=423;
    NativeChoiceWindowLayouts.field_305=0;
    NativeChoiceWindowLayouts.field_376=1;
    NativeChoiceWindowLayouts.field_377=1;
    NativeChoiceWindowLayouts.field_378=13;
    NativeChoiceWindowLayouts.field_379=10;
    for (row=0; row<10; row+=2)
        WriteNativeChoiceWindowTilePairs(4,ResolveNativeChoiceWindowCell(4,1,1,row+2),13*row+423,13,0xc000);
}
