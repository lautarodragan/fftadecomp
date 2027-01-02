/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/080DD52C.c
 * Original SHA-256: 0eca04ef180014f4bb2b6ad056718c1beb98ce5b1d218c201f6dff38a5680933
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 * Local adaptation: hex dump removed from a comment.
 */
#include "abi/upstream/shubshub/ffta.h"

typedef struct {
    u8 unknown_00[0xC];
    u16 flags;
    u8 unknown_0E[0x14];
    s16 value;
} State080DD52C;

/* Target [080DD52C, 080DD54C).
 */
s32 func_080DD52C(const State080DD52C *state)
{
    return state->flags & 4 ? state->value : 0x7FFF;
}
