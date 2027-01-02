#include "abi/upstream/shubshub/control_flags.h"
struct BackgroundLayer {
 u32 unknown_00;
 u32 scroll_y;
 u32 scroll_x;
 u8 width, height;
 u16 unknown_0e;
 u32 tiles, map;
};
typedef char LayerSize24[(sizeof(struct BackgroundLayer) == 24) ? 1 : -1];
typedef char LayerTilesAt16[((u32)&((struct BackgroundLayer *)0)->tiles == 16) ? 1 : -1];
typedef char LayerMapAt20[((u32)&((struct BackgroundLayer *)0)->map == 20) ? 1 : -1];
extern void CpuSet(const void *source, void *destination, u32 control);
extern struct BackgroundLayer gBackground0, gBackground1, gBackground2, gBackground3;
extern u16 gPaletteBuffer[];
#define SHADOW gDisplayRegisters
#define INITIALIZE_LAYER(layer, map_address, width_value) \
 (layer)->tiles = 0x06008000; \
 (layer)->map = (map_address); \
 (layer)->scroll_x = 0; \
 (layer)->scroll_y = 0; \
 (layer)->width = (width_value); \
 (layer)->height = 32
void CoreScene34_00087160(void)
{
 volatile u16 first_zero;
 volatile u16 second_zero;
 first_zero = 0;
 CpuSet((const void *)&first_zero, gPaletteBuffer, 0x01000100);
 second_zero = 0;
 CpuSet((const void *)&second_zero, gPaletteBuffer + 256, 0x01000100);
 SHADOW.bg1vofs = 4;
 SHADOW.bg0vofs = SHADOW.bg1vofs;
 SHADOW.bg1hofs = 0;
 SHADOW.bg0hofs = SHADOW.bg1hofs;
 SHADOW.bg3hofs = 0;
 SHADOW.bg3vofs = SHADOW.bg3hofs;
 SHADOW.bg2hofs = SHADOW.bg3vofs;
 SHADOW.bg2vofs = SHADOW.bg2hofs;
 SHADOW.bg0cnt = 0xae0b;
 SHADOW.bg1cnt = 0xac0a;
 SHADOW.bg2cnt = 0x2b0a;
 SHADOW.bg3cnt = 0x2a08;
 SHADOW.bldcnt_lo = 0x44;
 SHADOW.bldcnt_hi = 0x11;
 *(volatile u16 *)0x030027f0 = 0x1144;
 *(volatile u16 *)0x03000eb0 = 0x1144;
 SHADOW.bldy_lo = 0;
 SHADOW.bldalpha_lo = 11;
 SHADOW.bldalpha_hi = 8;
 SHADOW.win0v_lo = 0;
 SHADOW.win0v_hi = SHADOW.win0v_lo;
 SHADOW.win0h_lo = SHADOW.win0v_hi;
 SHADOW.win0h_hi = SHADOW.win0h_lo;
 SHADOW.win1v_hi = 0;
 SHADOW.win1v_lo = SHADOW.win1v_hi;
 SHADOW.win1h_hi = SHADOW.win1v_lo;
 SHADOW.win1h_lo = SHADOW.win1h_hi;
 SHADOW.display = 0x1f40;
 SHADOW.winout_lo = 0x3f;
 SHADOW.winout_hi = 0;
 INITIALIZE_LAYER(&gBackground0, 0x06007000, 64);
 INITIALIZE_LAYER(&gBackground1, 0x06006000, 64);
 INITIALIZE_LAYER(&gBackground2, 0x06005800, 32);
 INITIALIZE_LAYER(&gBackground3, 0x06005000, 32);
}
