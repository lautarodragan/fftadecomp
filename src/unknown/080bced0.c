/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/080BCED0.c
 * Original SHA-256: f321106a91f63e6bc5b29a555caa917f96d9f3e7b33eae29d7bb9954295703c9
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
#include "abi/upstream/shubshub/control_flags.h"

/* 080BCED0..080BD02C: 348 bytes. */
struct FadeState_080BCED0 {
    u8 unknown_000[0x1c9];
    u8 active;
    u8 unknown_1ca;
    u8 flags;
    u8 counter;
};

int func_080BCED0(struct FadeState_080BCED0 *state, u8 direction)
{
    if (direction) {
        if (!(state->flags & 2)) {
            state->flags = 2;
            gDisplayRegisters.bldcnt_lo = 0x40;
            gDisplayRegisters.bldcnt_hi = 0x3f;
            gDisplayRegisters.bldalpha_lo = 0;
            gDisplayRegisters.bldalpha_hi = 16;
            state->counter = 16;
            state->active = 1;
        } else {
            int count = state->counter - 1;
            state->counter = count;
            if ((u8)count) {
                gDisplayRegisters.bldcnt_lo = 0;
                gDisplayRegisters.bldcnt_hi = 0;
                state->flags = 0;
                state->active = 0;
                return 0;
            } else {
                gDisplayRegisters.bldalpha_lo = 16 - count;
                gDisplayRegisters.bldalpha_hi = count;
            }
        }
    } else {
        if (!(state->flags & 1)) {
            state->flags = 1;
            gDisplayRegisters.bldcnt_lo = 0x40;
            gDisplayRegisters.bldcnt_hi = 0x3f;
            gDisplayRegisters.bldalpha_lo = 16;
            gDisplayRegisters.bldalpha_hi = 0;
            state->counter = 16;
            state->active = 1;
        } else {
            int count = state->counter - 1;
            state->counter = count;
            if ((u8)count) {
                gDisplayRegisters.bldcnt_lo = 0;
                gDisplayRegisters.bldcnt_hi = 0;
                state->flags |= 4;
                state->active = 0;
                return 0;
            } else {
                gDisplayRegisters.bldalpha_lo = count;
                gDisplayRegisters.bldalpha_hi = 16 - count;
            }
        }
    }
    return 1;
}
