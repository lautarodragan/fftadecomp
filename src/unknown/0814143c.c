/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/0814143C.c
 * Original SHA-256: c4116c06f6022c2b3cd244a7a1135141b2e5e4abd7407c917d8887f877774256
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 * Local adaptation: hex dump removed from a comment.
 */
#include "abi/upstream/shubshub/ffta.h"

typedef struct {
    u8 unknown_000[0x6CA];
    u8 flags;
} State0814143C;

extern u8 data_0300280C;
extern u8 func_08141318(State0814143C *state);

/* 0x0814143C..0x08141474. */
u8 func_0814143C(State0814143C *state, u16 flags)
{
    if (flags & 8) {
        state->flags |= 1;
        data_0300280C = 1;
    }
    return func_08141318(state);
}
