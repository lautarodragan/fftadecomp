#include "ffta/unsigned_types.h"
extern u8 *gNativeJobMenuOwner;
struct JobMenuBuffers {
    u8 unknown_00[16];
    u8 *window;
};
extern struct JobMenuBuffers gNativeJobMenuBuffers;
struct JobMenuDisplays {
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
extern struct JobMenuDisplays gNativeJobMenuDisplays;
extern void *ConfigureNativeJobMenuWindow(u32,u8,u32,u32,u8*,u8*,u8*,u8*,u32,u32,u32,u32,u32,u32,u32,u32,u32,u32) asm("RetailCall_0808a268");
extern u16 *ResolveNativeJobMenuTilemap(u32,u32,u32,u32) asm("RetailCall_0808b8e4");
extern void FillNativeJobMenuPairedRows(u32,u16*,u16,u16) asm("RetailCall_0808b858");
extern void CopyNativeJobMenuHalfwords(const void*,void*,u32) asm("RetailCall_0814186c");
extern void WriteNativeJobMenuTilePairs(u32,u16*,u16,u16,u16) asm("RetailCall_0808b7c0");
void InitializeNativeJobMenuWindow(u32) asm("CoreScene34_00085678");
void InitializeNativeJobMenuWindow(u32 configuration)
{
    u32 frame_resource=*(u32 *)(gNativeJobMenuOwner+12);
    u32 window_resource=*(u32 *)(gNativeJobMenuOwner+20);
    u8 *buffer=gNativeJobMenuBuffers.window;
    u16 zero;

    ConfigureNativeJobMenuWindow(4,12,frame_resource,window_resource,
        buffer,buffer+52,0,0,16,18,13,2,16,18,13,2,13,2);
    gNativeJobMenuDisplays.mode=configuration;
    gNativeJobMenuDisplays.row_count=18;
    gNativeJobMenuDisplays.tile_base=399;
    gNativeJobMenuDisplays.field_305=0;
    gNativeJobMenuDisplays.field_376=1;
    gNativeJobMenuDisplays.field_377=1;
    gNativeJobMenuDisplays.field_378=12;
    gNativeJobMenuDisplays.field_379=2;
    FillNativeJobMenuPairedRows(4,ResolveNativeJobMenuTilemap(4,1,0,0),0,12);
    zero=0;
    CopyNativeJobMenuHalfwords(&zero,(void *)0x0600B4E0,0x010002C0);
    WriteNativeJobMenuTilePairs(4,ResolveNativeJobMenuTilemap(4,1,0,0),423,12,0xC000);
}
