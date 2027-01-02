/* Upstream reuse/adaptation: shubshub/fftadecomp contributors; commit aac1e1343862fc1cfc96148120ca2c6e1336334b; Parked/08030E50/08030E50.c.
 * Original C retained; only repository-local include binding adapted. */
#include "abi/upstream/shubshub/pin-f6df61ff/control_flags.h"

// Complete target [0x08030E50, 0x08031060): 528 bytes, 228 instructions.
// Clears the palette buffer, resets the LCD register shadows, and points the
// four background records at their VRAM tiles and maps.

typedef struct {
    u16 *control;
    u16 *horizontal_offset;
    u16 *vertical_offset;
    u8 unknown_0c;
    u8 unknown_0d;
    u8 *tiles;
    void *destination;
} Display08030E50;

typedef struct {
    u8 unknown_00[0x88];
    void *map_88;
    void *map_8c;
    void *map_90;
    void *map_94;
} State08030E50;

extern State08030E50 *g_state_03002810;
extern u16 gPaletteBuffer[];
extern Display08030E50 gBackground0;
extern Display08030E50 gBackground1;
extern Display08030E50 gBackground2;
extern Display08030E50 gBackground3;
extern u8 data_06005000[];
extern u8 data_06006000[];
extern u8 data_06007000[];
extern u8 data_06007800[];
extern u8 data_06008000[];

extern void CpuSet(const void *source, void *destination, u32 control);

void func_08030E50(void)
{
    u16 clear;
    u16 *source;
    u16 clear_upper[1];

    source = &clear;
    *source = 0;
    CpuSet(source, gPaletteBuffer, 0x01000100);
    clear_upper[0] = 0;
    CpuSet(clear_upper, gPaletteBuffer + 0x100, 0x01000100);

    gDisplayRegisters.bg0hofs = 0;
    gDisplayRegisters.bg0vofs = gDisplayRegisters.bg0hofs;
    gDisplayRegisters.bg1hofs = 0;
    gDisplayRegisters.bg1vofs = gDisplayRegisters.bg1hofs;
    gDisplayRegisters.bg2hofs = 0;
    gDisplayRegisters.bg2vofs = gDisplayRegisters.bg2hofs;
    gDisplayRegisters.bg3hofs = 0;
    gDisplayRegisters.bg3vofs = gDisplayRegisters.bg3hofs;
    gDisplayRegisters.bg0cnt = 0xAA03;
    gDisplayRegisters.bg1cnt = 0xAC02;
    gDisplayRegisters.bg2cnt = 0x2E09;
    gDisplayRegisters.bg3cnt = 0x2F08;

    gDisplayRegisters.winin_hi = 0;
    gDisplayRegisters.winin_lo = gDisplayRegisters.winin_hi;
    gDisplayRegisters.win0v_lo = 0;
    gDisplayRegisters.win0v_hi = gDisplayRegisters.win0v_lo;
    gDisplayRegisters.win0h_lo = gDisplayRegisters.win0v_hi;
    gDisplayRegisters.win0h_hi = gDisplayRegisters.win0h_lo;
    gDisplayRegisters.win1v_hi = 0;
    gDisplayRegisters.win1v_lo = gDisplayRegisters.win1v_hi;
    gDisplayRegisters.win1h_hi = gDisplayRegisters.win1v_lo;
    gDisplayRegisters.win1h_lo = gDisplayRegisters.win1h_hi;

    gDisplayRegisters.display = 0x1F40;
    gDisplayRegisters.bldcnt_lo = 0x46;
    gDisplayRegisters.bldcnt_hi = 0x13;
    gDisplayRegisters.bldy_lo = 0;
    gDisplayRegisters.bldalpha_lo = 13;
    gDisplayRegisters.bldalpha_hi = 8;

    gDisplayRegisters.winin_hi = 0;
    gDisplayRegisters.winin_lo = gDisplayRegisters.winin_hi;
    gDisplayRegisters.winout_lo = 0x3F;
    gDisplayRegisters.winout_hi = 0;
    gDisplayRegisters.win0v_lo = 0;
    gDisplayRegisters.win0h_lo = gDisplayRegisters.win0v_lo;
    gDisplayRegisters.win0v_hi = gDisplayRegisters.win0h_lo;
    gDisplayRegisters.win0h_hi = gDisplayRegisters.win0v_hi;

    gBackground0.tiles = (u8 *)0x06000000;
    gBackground0.destination = data_06005000;
    gBackground0.vertical_offset = 0;
    gBackground0.horizontal_offset = 0;
    gBackground0.unknown_0c = 0x40;
    gBackground0.unknown_0d = 0x20;

    gBackground1.tiles = (u8 *)0x06000000;
    gBackground1.destination = data_06006000;
    gBackground1.vertical_offset = 0;
    gBackground1.horizontal_offset = 0;
    gBackground1.unknown_0c = 0x40;
    gBackground1.unknown_0d = 0x20;

    gBackground2.tiles = data_06008000;
    gBackground2.destination = data_06007000;
    gBackground2.vertical_offset = 0;
    gBackground2.horizontal_offset = 0;
    gBackground2.unknown_0c = 0x20;
    gBackground2.unknown_0d = 0x20;

    gBackground3.tiles = data_06008000;
    gBackground3.destination = data_06007800;
    gBackground3.vertical_offset = 0;
    gBackground3.horizontal_offset = 0;
    gBackground3.unknown_0c = 0x20;
    gBackground3.unknown_0d = 0x20;

    g_state_03002810->map_8c = gBackground0.destination;
    g_state_03002810->map_88 = gBackground1.destination;
    g_state_03002810->map_94 = gBackground2.destination;
    g_state_03002810->map_90 = gBackground3.destination;
}
