#include "abi/upstream/shubshub/headers-abf21d825bd8/ffta.h" /* Imported from https://github.com/shubshub/fftadecomp, commit ce9961e68f9b1895829cf0e982d911f5959c1cd2; src/0813F22C.c; SHA256 88bdceca9ad8f897f842d2cc752a13128db417119adacdd87c58aff3bb375433; original notices retained. */
#include "abi/upstream/shubshub/headers-abf21d825bd8/control_flags.h"

// Complete target [0x0813F22C, 0x0813F438): 524 bytes, 213 instructions
// and 17 literal words.

typedef struct {
    u32 unknown_00;
    u32 unknown_04;
    u32 unknown_08;
    u8 unknown_0C;
    u8 unknown_0D;
    u8 unknown_0E[2];
    void *tiles;
    void *map;
} Layer0813F22C;

typedef void (*BufferInitializer0813F22C)(void *destination, u32 size);

extern u8 *gTitleWork;
extern u16 gPaletteBuffer[0x200];
extern Layer0813F22C gBackground0;
extern Layer0813F22C gBackground3;
extern Layer0813F22C gBackground2;
extern u8 data_06008000[];
extern u8 data_06007000[];
extern u8 data_06004C00[];
extern u8 data_06005800[];
extern u8 data_06005000[];
extern BufferInitializer0813F22C const gClearBytes[];

extern u8 func_080C9540(u16 flag);
extern void CpuSet(const void *source, void *destination, u32 control);
extern void CpuFastSet(const void *source, void *destination, u32 control);
extern void FillTile(void *destination, u8 color);
extern void func_0814224C(void *destination, u32 size,
                          BufferInitializer0813F22C callback);

void InitializeOpeningDisplay(void)
{
    u16 first;
    u16 second;
    u32 zero;
    BufferInitializer0813F22C const *callbacks;

    /* Both arms clear the two 0x100-entry halves of gPaletteBuffer to 0.  The
     * ROM keeps the flag test (0x0813F236-0x0813F240) and both arms, which
     * differ only in the halfword slot that feeds each fill: sp+0 then sp+2
     * when the flag is clear (0x0813F244, 0x0813F256), sp+2 then sp+0 when
     * it is set (0x0813F276, 0x0813F286). */
    if (func_080C9540(0x44) == 0) {
        first = 0;
        CpuSet(&first, &gPaletteBuffer[0], 0x01000100);
        second = 0;
        CpuSet(&second, &gPaletteBuffer[0x100], 0x01000100);
    } else {
        second = 0;
        CpuSet(&second, &gPaletteBuffer[0], 0x01000100);
        first = 0;
        CpuSet(&first, &gPaletteBuffer[0x100], 0x01000100);
    }
    zero = 0;
    CpuFastSet(&zero, (void *)0x06000000, 0x01006000);

    gDisplayRegisters.bg0hofs = 0;
    gDisplayRegisters.bg0vofs = gDisplayRegisters.bg0hofs;
    gDisplayRegisters.bg1hofs = 0;
    gDisplayRegisters.bg1vofs = gDisplayRegisters.bg1hofs;
    gDisplayRegisters.bg2hofs = 0;
    gDisplayRegisters.bg2vofs = gDisplayRegisters.bg2hofs;
    gDisplayRegisters.bg3hofs = 0;
    gDisplayRegisters.bg3vofs = gDisplayRegisters.bg3hofs;
    gDisplayRegisters.bg0cnt = 0x8E8A;
    gDisplayRegisters.bg3cnt = 0x0B01;
    gDisplayRegisters.bg2cnt = 0x0A00;
    gDisplayRegisters.bldcnt_lo = 0x40;
    gDisplayRegisters.bldcnt_hi = 0x29;
    gDisplayRegisters.bldalpha_lo = 0x10;
    gDisplayRegisters.bldalpha_hi = 0;
    gDisplayRegisters.bldy_lo = 0x10;
    gDisplayRegisters.winout_lo = 0x3C;
    gDisplayRegisters.winout_hi = 0;
    gDisplayRegisters.winin_lo = 0x37;
    gDisplayRegisters.winin_hi = 0;
    gDisplayRegisters.win0h_hi = 0;
    gDisplayRegisters.win0h_lo = 0;
    gDisplayRegisters.win0v_hi = 0;
    gDisplayRegisters.win0v_lo = 0;
    gDisplayRegisters.win1h_lo = 0;
    gDisplayRegisters.win1h_hi = 0;
    gDisplayRegisters.win1v_lo = 0;
    gDisplayRegisters.win1v_hi = 0;
    gDisplayRegisters.display = 0x1940;

    gBackground0.tiles = data_06008000;
    gBackground0.map = data_06007000;
    gBackground0.unknown_08 = 0;
    gBackground0.unknown_04 = 0;
    gBackground0.unknown_0C = 0x20;
    gBackground0.unknown_0D = 0x40;
    gBackground3.tiles = data_06004C00;
    gBackground3.map = data_06005800;
    gBackground3.unknown_08 = 0;
    gBackground3.unknown_04 = 0;
    gBackground3.unknown_0D = 0x20;
    gBackground3.unknown_0C = 0x20;
    gBackground2.tiles = (void *)0x06000000;
    gBackground2.map = data_06005000;
    gBackground2.unknown_08 = 0;
    gBackground2.unknown_04 = 0;
    gBackground2.unknown_0D = 0x20;
    gBackground2.unknown_0C = 0x20;
    *(u16 *)(gTitleWork + 0x8DD6) = 0;

    FillTile(data_06004C00, 1);
    callbacks = gClearBytes;
    func_0814224C(gBackground0.map, 0x800, callbacks[0]);
    func_0814224C(gBackground2.map, 0x800, callbacks[0]);
    func_0814224C(gBackground3.map, 0x800, callbacks[0]);
}
