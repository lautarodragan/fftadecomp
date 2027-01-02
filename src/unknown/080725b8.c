#include "ffta/unsigned_types.h"
typedef signed int s32;
typedef signed short s16;

struct RosterUnit {
    u8 unknown_00[9];
    u8 level;
    u8 unknown_0a[16];
    u16 hit_points;
    u8 unknown_1c[2];
    u16 magic_points;
    u8 unknown_20[182];
    u16 ability_points;
    u8 unknown_d8[48];
};
struct RosterGame {
    u8 unknown_00[0x80];
    struct RosterUnit units[24];
};
struct RosterCell {
    u8 unknown_00[3];
    u8 number;
    u16 unit;
    u8 unknown_06[4];
    s16 x;
    s16 y;
    u8 unknown_0e[6];
};
struct RosterMenu {
    u8 unknown_000[0x95C];
    u8 count;
    u8 unknown_95d[0x9BA - 0x95D];
    u8 order[50];
    struct RosterCell cells[24];
};
struct RosterOptions {
    u8 unknown_00[21];
    u8 column;
};
extern struct RosterMenu *data_03002818;
extern struct RosterGame g_state_02000000;
extern struct RosterOptions g_state_020020D0;
extern u16 *func_0808B8E4(u32 index, u32 plane, s32 x, s32 y);
extern void func_08035678(u16 value, u16 *destination, u32 count, u16 step);
extern void DrawRosterDecimal(u16 *destination, u32 digits, u32 value, u16 attributes);

static inline void DrawRosterLabels(u32 label)
{
    u16 tile = label;
    s32 i;

    for (i = 0; i < data_03002818->count; i++) {
        u16 x = data_03002818->cells[i].x >> 3;
        u16 y = (data_03002818->cells[i].y >> 3) + 5;
        u16 *cell = func_0808B8E4(0, 1, x, y);

        func_08035678(0, cell, 6, 0);
        func_08035678(tile, cell, 2, 1);
    }
}

void CoreScene34_000725B8(u32 clear)
{
    u16 palette;
    s32 x;
    s32 y;
    s32 i;

    if (clear == 1) {
        s32 i;

        for (i = 0; i < data_03002818->count; i++) {
            u16 x = data_03002818->cells[i].x >> 3;
            u16 y = (data_03002818->cells[i].y >> 3) + 5;

            func_08035678(0, func_0808B8E4(0, 1, x, y), 6, 0);
        }
        return;
    }
    palette = 15;
    switch (g_state_020020D0.column) {
    case 0:
        DrawRosterLabels(0xD0BF);
        for (i = 0; i < data_03002818->count; i++) {
            u8 row = data_03002818->order[i];

            x = (data_03002818->cells[i].x >> 3) + 2;
            y = (data_03002818->cells[i].y >> 3) + 5;
            DrawRosterDecimal(func_0808B8E4(0, 1, x, y), 2, data_03002818->cells[row].number, palette << 12);
        }
        break;
    case 1:
        DrawRosterLabels(0xF05E);
        for (i = 0; i < data_03002818->count; i++) {
            x = (data_03002818->cells[i].x >> 3) + 2;
            y = (data_03002818->cells[i].y >> 3) + 5;
            DrawRosterDecimal(func_0808B8E4(0, 1, x, y), 2, g_state_02000000.units[data_03002818->cells[i].unit].level, palette << 12);
        }
        break;
    case 2:
        DrawRosterLabels(0xD052);
        for (i = 0; i < data_03002818->count; i++) {
            s32 value = g_state_02000000.units[data_03002818->cells[i].unit].hit_points;
            u32 digits = 3;

            if (value <= 99)
                digits = 2;
            x = (data_03002818->cells[i].x >> 3) + 2;
            y = (data_03002818->cells[i].y >> 3) + 5;
            DrawRosterDecimal(func_0808B8E4(0, 1, x, y), digits, value, palette << 12);
        }
        break;
    case 3:
        DrawRosterLabels(0xE054);
        for (i = 0; i < data_03002818->count; i++) {
            s32 value = g_state_02000000.units[data_03002818->cells[i].unit].magic_points;
            u32 digits = 3;

            if (value <= 99)
                digits = 2;
            x = (data_03002818->cells[i].x >> 3) + 2;
            y = (data_03002818->cells[i].y >> 3) + 5;
            DrawRosterDecimal(func_0808B8E4(0, 1, x, y), digits, value, palette << 12);
        }
        break;
    case 4:
        DrawRosterLabels(0xD056);
        for (i = 0; i < data_03002818->count; i++) {
            x = (data_03002818->cells[i].x >> 3) + 2;
            y = (data_03002818->cells[i].y >> 3) + 5;
            DrawRosterDecimal(func_0808B8E4(0, 1, x, y), 2, g_state_02000000.units[data_03002818->cells[i].unit].ability_points, palette << 12);
        }
        break;
    }
}
