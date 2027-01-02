/* Target 0x0813FD78, complete [0x0813FD78, 0x0813FEC8), 336 bytes, 142 instructions. */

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

extern Display0813FD78 data_03000E60;
extern Display0813FD78 data_03000E80;
extern Display0813FD78 data_030008B0;
extern Display0813FD78 data_03000990;
extern BufferInitializer0813FD78 g_callbacks_0836D4B8[];

extern void func_0800323C(void);

void func_0813FD78(void)
{
    func_0800323C();
    g_control_flags_03000940.bg0cnt = 0x1003;
    g_control_flags_03000940.bg1cnt = 0x1003;
    g_control_flags_03000940.bg2cnt = 0x1201;
    g_control_flags_03000940.bg3cnt = 0x1000;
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
    g_control_flags_03000940.display = 0x1c40;
    data_03000E60.tiles = (u8 *)0x06000000;
    data_03000E60.destination = (u16 *)0x06008000;
    data_03000E60.unknown_0d = 0x20;
    data_03000E60.unknown_0c = 0x20;
    data_03000E80.tiles = (u8 *)0x06000000;
    data_03000E80.destination = (u16 *)0x06008000;
    data_03000E80.unknown_0d = 0x20;
    data_03000E80.unknown_0c = 0x20;
    data_030008B0.tiles = (u8 *)0x06000000;
    data_030008B0.destination = (u16 *)0x06009000;
    data_030008B0.unknown_0d = 0x20;
    data_030008B0.unknown_0c = 0x20;
    data_03000990.tiles = (u8 *)0x06000000;
    data_03000990.destination = (u16 *)0x06008000;
    data_03000990.unknown_0d = 0x20;
    data_03000990.unknown_0c = 0x20;
    *data_03000990.horizontal_offset = 0;
    *data_03000990.vertical_offset = 0;
    *data_030008B0.horizontal_offset = 0;
    *data_030008B0.vertical_offset = 0;
    g_callbacks_0836D4B8[0](data_03000E60.destination, 0x800);
    g_callbacks_0836D4B8[0](data_03000E80.destination, 0x800);
    g_callbacks_0836D4B8[0](data_030008B0.destination, 0x800);
    g_callbacks_0836D4B8[0](data_03000990.destination, 0x800);
}
