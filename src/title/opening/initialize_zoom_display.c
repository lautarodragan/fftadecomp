/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/0813FEC8.c
 * Original SHA-256: 6102d835934b1d684b970857a430ce610b9447e77d904ccf92e767a53bfe6dd3
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 * Local adaptation: hex dump removed from a comment.
 */
// Target 0x0813FEC8, complete [0x0813FEC8, 0x08140010), 328 bytes, 147 instructions.

#include "abi/upstream/shubshub/control_flags.h"

typedef struct {
    u16 *control;
    u16 *horizontal_offset;
    u16 *vertical_offset;
    u8 unknown_0c;
    u8 unknown_0d;
    u8 *tiles;
    u16 *destination;
} Display0813FEC8;

typedef void (*BufferInitializer0813FEC8)(void *destination, u32 size);

extern Display0813FEC8 gBackground2;
extern Display0813FEC8 gBackground3;
extern BufferInitializer0813FEC8 gClearBytes[];

extern void InitializeBackgrounds(void);
extern void func_0814224C(void *destination, u32 size,
                          BufferInitializer0813FEC8 callback);

void InitializeZoomDisplay(void)
{
    InitializeBackgrounds();
    gDisplayRegisters.bg1cnt = 0;
    gDisplayRegisters.bg0cnt = 0;
    gDisplayRegisters.bg3cnt = 0;
    gDisplayRegisters.bg2cnt = 0x5080;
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
    gDisplayRegisters.bg2pa = 0x100;
    gDisplayRegisters.bg2pb = 0;
    gDisplayRegisters.bg2pc = 0;
    gDisplayRegisters.bg2pd = 0x100;
    gDisplayRegisters.bg2x_l = 0;
    gDisplayRegisters.bg2x_h = 0;
    gDisplayRegisters.bg2y_l = 0;
    gDisplayRegisters.bg2y_h = 0;
    gDisplayRegisters.bg3pa = 0x100;
    gDisplayRegisters.bg3pb = 0;
    gDisplayRegisters.bg3pc = 0;
    gDisplayRegisters.bg3pd = 0x100;
    gDisplayRegisters.bg3x_l = 0;
    gDisplayRegisters.bg3x_h = 0;
    gDisplayRegisters.bg3y_l = 0;
    gDisplayRegisters.bg3y_h = 0;
    gDisplayRegisters.display = 0x1441;
    gBackground2.tiles = (u8 *)0x06000000;
    gBackground2.destination = (u16 *)0x06008000;
    gBackground2.unknown_0d = 0x20;
    gBackground2.unknown_0c = 0x20;
    gBackground3.tiles = (u8 *)0x06000000;
    gBackground3.destination = (u16 *)0x06008800;
    gBackground3.unknown_0d = 0x20;
    gBackground3.unknown_0c = 0x20;
    *gBackground3.horizontal_offset = 0;
    *gBackground3.vertical_offset = 0;
    *gBackground2.horizontal_offset = 0;
    *gBackground2.vertical_offset = 0;
    {
        BufferInitializer0813FEC8 *callbacks = gClearBytes;

        func_0814224C(gBackground2.destination, 0x800, callbacks[0]);
        func_0814224C(gBackground3.destination, 0x800, callbacks[0]);
    }
}
