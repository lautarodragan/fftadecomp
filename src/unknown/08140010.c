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

extern Display08140010 data_03000E60;
extern Display08140010 data_03000E80;
extern BufferInitializer08140010 g_callbacks_0836D4B8[];

extern void func_0800323C(void);
extern void func_0814224C(void *destination, u32 size,
                          BufferInitializer08140010 callback);

void func_08140010(void)
{
    func_0800323C();
    g_control_flags_03000940.bg2cnt = 0;
    g_control_flags_03000940.bg3cnt = 0;
    g_control_flags_03000940.bg0cnt = 0x1082;
    g_control_flags_03000940.bg1cnt = 0x1283;
    g_control_flags_03000940.bldcnt_lo = 0;
    g_control_flags_03000940.bldcnt_hi = 0;
    g_control_flags_03000940.bldalpha_lo = 0;
    g_control_flags_03000940.bldalpha_hi = 0;
    g_control_flags_03000940.bldy_lo = 0;
    g_control_flags_03000940.winout_lo = 0;
    g_control_flags_03000940.winout_hi = 0;
    g_control_flags_03000940.winin_lo = 0;
    g_control_flags_03000940.winin_hi = 0;
    g_control_flags_03000940.win0h_hi = 0;
    g_control_flags_03000940.win0h_lo = 0;
    g_control_flags_03000940.win0v_hi = 0;
    g_control_flags_03000940.win0v_lo = 0;
    g_control_flags_03000940.win1h_lo = 0;
    g_control_flags_03000940.win1h_hi = 0;
    g_control_flags_03000940.win1v_lo = 0;
    g_control_flags_03000940.win1v_hi = 0;
    g_control_flags_03000940.display = 0x341;
    data_03000E60.tiles = (u8 *)0x06000000;
    data_03000E60.destination = (u16 *)0x06008000;
    data_03000E60.unknown_0d = 0x20;
    data_03000E60.unknown_0c = 0x20;
    data_03000E80.tiles = (u8 *)0x06000000;
    data_03000E80.destination = (u16 *)0x06009000;
    data_03000E80.unknown_0d = 0x20;
    data_03000E80.unknown_0c = 0x20;
    *data_03000E80.horizontal_offset = 0;
    *data_03000E80.vertical_offset = 0;
    *data_03000E60.horizontal_offset = 0;
    *data_03000E60.vertical_offset = 0;
    {
        BufferInitializer08140010 *callbacks = g_callbacks_0836D4B8;

        func_0814224C(data_03000E60.destination, 0x800, callbacks[0]);
        func_0814224C(data_03000E80.destination, 0x800, callbacks[0]);
    }
}
