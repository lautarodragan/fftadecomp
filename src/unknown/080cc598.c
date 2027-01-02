/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/080CC598.c
 * Original SHA-256: 011f24fcfbeb713070d2041ba4d7a65f111d22614cd73004fbd35e4e480f3ecf
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 * Local adaptation: hex dump removed from a comment.
 */
/* Target [0x080CC598, 0x080CC65C), 196 bytes.
 */
#include "abi/upstream/shubshub/ffta.h"

struct StateByteAt1F68 {
    u8 unknown_0000[0x1F68];
    u8 value_1F68;
};

struct Unit080CC598 {
    u8 unknown_0000[4];
    u8 kind;
    u8 unknown_0005[4];
    u8 level;
    u8 unknown_000A[0xF8];
    u8 count;
    u8 base;
};

extern struct StateByteAt1F68 g_state_02000000;

/* ROM byte thresholds, each list terminated by 0 */
extern const u8 data_08394792[];
extern const u8 data_0839478C[];

void func_080CC598(struct Unit080CC598 *unit, u32 *out_value, u8 *out_rank)
{
    u8 i;
    u8 j;
    u8 rank;
    u32 value;

    i = 0;
    rank = 1;
    while (g_state_02000000.value_1F68 > data_08394792[i]
           && data_08394792[i] != 0) {
        i++;
        rank++;
    }

    value = (unit->base + unit->count * 2) * rank * 1000;
    *out_value = value;
    if (value > 99999)
        *out_value = 99999;

    j = 0;
    if (unit->kind == 2 || unit->kind == 15) {
        rank = unit->base * 7;
    } else {
        rank = 1;
        while (unit->level > data_0839478C[j] && data_0839478C[j] != 0) {
            j++;
            rank++;
        }
    }
    *out_rank = rank;
}
