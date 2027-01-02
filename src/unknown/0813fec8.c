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

extern Display0813FEC8 data_030008B0;
extern Display0813FEC8 data_03000990;
extern BufferInitializer0813FEC8 g_callbacks_0836D4B8[];

extern void func_0800323C(void);
extern void func_0814224C(void *destination, u32 size,
                          BufferInitializer0813FEC8 callback);

void func_0813FEC8(void)
{
    func_0800323C();
    g_control_flags_03000940.bg1cnt = 0;
    g_control_flags_03000940.bg0cnt = 0;
    g_control_flags_03000940.bg3cnt = 0;
    g_control_flags_03000940.bg2cnt = 0x5080;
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
    g_control_flags_03000940.bg2pa = 0x100;
    g_control_flags_03000940.bg2pb = 0;
    g_control_flags_03000940.bg2pc = 0;
    g_control_flags_03000940.bg2pd = 0x100;
    g_control_flags_03000940.bg2x_l = 0;
    g_control_flags_03000940.bg2x_h = 0;
    g_control_flags_03000940.bg2y_l = 0;
    g_control_flags_03000940.bg2y_h = 0;
    g_control_flags_03000940.bg3pa = 0x100;
    g_control_flags_03000940.bg3pb = 0;
    g_control_flags_03000940.bg3pc = 0;
    g_control_flags_03000940.bg3pd = 0x100;
    g_control_flags_03000940.bg3x_l = 0;
    g_control_flags_03000940.bg3x_h = 0;
    g_control_flags_03000940.bg3y_l = 0;
    g_control_flags_03000940.bg3y_h = 0;
    g_control_flags_03000940.display = 0x1441;
    data_030008B0.tiles = (u8 *)0x06000000;
    data_030008B0.destination = (u16 *)0x06008000;
    data_030008B0.unknown_0d = 0x20;
    data_030008B0.unknown_0c = 0x20;
    data_03000990.tiles = (u8 *)0x06000000;
    data_03000990.destination = (u16 *)0x06008800;
    data_03000990.unknown_0d = 0x20;
    data_03000990.unknown_0c = 0x20;
    *data_03000990.horizontal_offset = 0;
    *data_03000990.vertical_offset = 0;
    *data_030008B0.horizontal_offset = 0;
    *data_030008B0.vertical_offset = 0;
    {
        BufferInitializer0813FEC8 *callbacks = g_callbacks_0836D4B8;

        func_0814224C(data_030008B0.destination, 0x800, callbacks[0]);
        func_0814224C(data_03000990.destination, 0x800, callbacks[0]);
    }
}
