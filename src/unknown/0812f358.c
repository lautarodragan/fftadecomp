/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ee15e50544c499f1d3c7656af3908184ba3c83e1
 * Original file: src/0812F358.c
 * Original SHA-256: 22126365fd5c120cb45d655555d23ef4725dc06947502bde397e3215a023f262
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 * Adaptation: include paths pinned under include/abi/upstream/shubshub/pin-ee15e505.
 * It replaces a local reconstruction that needed register asm pins or empty
 * asm barriers.
 */
#include "abi/upstream/shubshub/pin-ee15e505/ffta.h"

struct Record0812F358 {
    u8 unknown_00;
    u8 kind;
    u8 unknown_02;
    u8 variant;
};

struct State0812F358 {
    u8 unknown_00[0x30];
    struct Record0812F358 *record;
};

extern struct State0812F358 data_0200F3F0;
extern u8 func_08133970(u8 kind);

/* Target: [0x0812F358, 0x0812F39A), 66 bytes, 30 instructions. */
u8 func_0812F358(void)
{
    struct State0812F358 *state = &data_0200F3F0;

    if (state->record->kind == 0x3b) {
        switch (state->record->variant) {
        case 9:
            return 6;
        case 17:
            return 7;
        case 6:
            return 4;
        }
    }
    return func_08133970(state->record->kind);
}
