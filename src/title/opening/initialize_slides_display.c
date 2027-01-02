
#include "abi/upstream/shubshub/headers-bad4d0d19d61/control_flags.h" /* Imported from https://github.com/shubshub/fftadecomp; commit e1149cf7e771448e8d531abeded13923916237fc; src/0813FD78.c; SHA256 b09be2a6b42bb33e1509bc47e6e948c2fcd4e276d17cd8d5b7e005d6a76137c9; upstream contributors; original notices retained; no additional license grant inferred. Local adaptation: hex dump removed from a comment. */

typedef struct {
    u16 *control;
    u16 *horizontal_offset;
    u16 *vertical_offset;
    u8 unknown_0c;
    u8 unknown_0d;
    u8 *tiles;
    u16 *destination;
} Display0813FD78;

typedef void (*BufferInitializer0813FD78)(void *destination, u32 size);

extern Display0813FD78 gBackground0;
extern Display0813FD78 gBackground1;
extern Display0813FD78 gBackground2;
extern Display0813FD78 gBackground3;
extern BufferInitializer0813FD78 gClearBytes[];

extern void InitializeBackgrounds(void);

void InitializeSlidesDisplay(void)
{
    InitializeBackgrounds();
    gDisplayRegisters.bg0cnt = 0x1003;
    gDisplayRegisters.bg1cnt = 0x1003;
    gDisplayRegisters.bg2cnt = 0x1201;
    gDisplayRegisters.bg3cnt = 0x1000;
    gDisplayRegisters.bldcnt_lo = 0;
    gDisplayRegisters.bldcnt_hi = 0;
    gDisplayRegisters.bldalpha_lo = 0;
    gDisplayRegisters.bldalpha_hi = 0;
    gDisplayRegisters.bldy_lo = 0;
    gDisplayRegisters.winout_lo = 0;
    gDisplayRegisters.winout_hi = 0;
    gDisplayRegisters.winin_lo = 0;
    gDisplayRegisters.winin_hi = 0;
    gDisplayRegisters.win0h_hi = 0;
    gDisplayRegisters.win0h_lo = 0;
    gDisplayRegisters.win0v_hi = 0;
    gDisplayRegisters.win0v_lo = 0;
    gDisplayRegisters.win1h_lo = 0;
    gDisplayRegisters.win1h_hi = 0;
    gDisplayRegisters.win1v_lo = 0;
    gDisplayRegisters.win1v_hi = 0;
    gDisplayRegisters.display = 0x1c40;
    gBackground0.tiles = (u8 *)0x06000000;
    gBackground0.destination = (u16 *)0x06008000;
    gBackground0.unknown_0d = 0x20;
    gBackground0.unknown_0c = 0x20;
    gBackground1.tiles = (u8 *)0x06000000;
    gBackground1.destination = (u16 *)0x06008000;
    gBackground1.unknown_0d = 0x20;
    gBackground1.unknown_0c = 0x20;
    gBackground2.tiles = (u8 *)0x06000000;
    gBackground2.destination = (u16 *)0x06009000;
    gBackground2.unknown_0d = 0x20;
    gBackground2.unknown_0c = 0x20;
    gBackground3.tiles = (u8 *)0x06000000;
    gBackground3.destination = (u16 *)0x06008000;
    gBackground3.unknown_0d = 0x20;
    gBackground3.unknown_0c = 0x20;
    *gBackground3.horizontal_offset = 0;
    *gBackground3.vertical_offset = 0;
    *gBackground2.horizontal_offset = 0;
    *gBackground2.vertical_offset = 0;
    gClearBytes[0](gBackground0.destination, 0x800);
    gClearBytes[0](gBackground1.destination, 0x800);
    gClearBytes[0](gBackground2.destination, 0x800);
    gClearBytes[0](gBackground3.destination, 0x800);
}
