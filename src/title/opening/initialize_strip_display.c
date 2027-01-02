/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/08140010.c
 * Original SHA-256: ad5d78efc48ec8d97b7d0911c4f726352b360fc4bd378f4e036886bb656ec3f6
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 * Local adaptation: hex dump removed from a comment.
 */
// Target 0x08140010, complete [0x08140010, 0x0814011C), 268 bytes, 113 instructions.

#include "abi/upstream/shubshub/control_flags.h"

typedef struct {
    u16 *control;
    u16 *horizontal_offset;
    u16 *vertical_offset;
    u8 unknown_0c;
    u8 unknown_0d;
    u8 *tiles;
    u16 *destination;
} Display08140010;

typedef void (*BufferInitializer08140010)(void *destination, u32 size);

extern Display08140010 gBackground0;
extern Display08140010 gBackground1;
extern BufferInitializer08140010 gClearBytes[];

extern void InitializeBackgrounds(void);
extern void func_0814224C(void *destination, u32 size,
                          BufferInitializer08140010 callback);

void InitializeStripDisplay(void)
{
    InitializeBackgrounds();
    gDisplayRegisters.bg2cnt = 0;
    gDisplayRegisters.bg3cnt = 0;
    gDisplayRegisters.bg0cnt = 0x1082;
    gDisplayRegisters.bg1cnt = 0x1283;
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
    gDisplayRegisters.display = 0x341;
    gBackground0.tiles = (u8 *)0x06000000;
    gBackground0.destination = (u16 *)0x06008000;
    gBackground0.unknown_0d = 0x20;
    gBackground0.unknown_0c = 0x20;
    gBackground1.tiles = (u8 *)0x06000000;
    gBackground1.destination = (u16 *)0x06009000;
    gBackground1.unknown_0d = 0x20;
    gBackground1.unknown_0c = 0x20;
    *gBackground1.horizontal_offset = 0;
    *gBackground1.vertical_offset = 0;
    *gBackground0.horizontal_offset = 0;
    *gBackground0.vertical_offset = 0;
    {
        BufferInitializer08140010 *callbacks = gClearBytes;

        func_0814224C(gBackground0.destination, 0x800, callbacks[0]);
        func_0814224C(gBackground1.destination, 0x800, callbacks[0]);
    }
}
