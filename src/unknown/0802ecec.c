#include "abi/upstream/shubshub/headers-bad4d0d19d61/ffta.h" /* Imported from https://github.com/shubshub/fftadecomp; commit e1149cf7e771448e8d531abeded13923916237fc; src/0802ECEC.c; SHA256 df992b9acfa2d51c56e660952fecb92ff88eb8299e2b151941ef8adf835b2f61; upstream contributors; original notices retained; no additional license grant inferred. Local adaptation: hex dump removed from a comment. */

/* Complete [0x0802ECEC, 0x0802ED88): 156 bytes, 70 instructions, including
 * the literal pool.
 */

typedef struct {
    u8 x;
    u8 unknown_01;
    u8 y;
    u8 unknown_03[4];
    u8 count;
    u8 tile_offset;
    u8 selected;
} ListState;

typedef struct Root0802ECEC {
    u8 unknown_0000[0x3C34];
    u16 items[0];
} Root0802ECEC;

typedef struct {
    u8 value;
    u8 unknown_01[15];
} BaseEntry0802ECEC;

extern ListState *data_0200F444;
extern Root0802ECEC g_state_02000000;
extern const BaseEntry0802ECEC g_table_08528F34[];

void func_0802ECEC(u8 filter)
{
    s32 index;

    data_0200F444->selected = 0;
    for (index = 0; index < data_0200F444->count; index++) {
        if (g_state_02000000.items[index] != 0) {
            if (filter >= 0x56 && filter <= 0xAA) {
                if (g_state_02000000.items[index] == filter - 0x55)
                    data_0200F444->selected |= 1 << index;
            } else if (filter >= 0xAB && filter <= 0xB0) {
                if (g_table_08528F34[g_state_02000000.items[index]].value ==
                    filter - 0xAA)
                    data_0200F444->selected |= 1 << index;
            } else {
                data_0200F444->selected |= 1 << index;
            }
        }
    }
}
