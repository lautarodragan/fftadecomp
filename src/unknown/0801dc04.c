/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/0801DC04.c
 * Original SHA-256: 415e41f13536990c093774b3ecb79e568183731412ed97f2f9a24bebd8bb121e
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 * Local adaptation: hex dump removed from a comment.
 */
#include "abi/upstream/shubshub/ffta.h"

typedef struct {
    u8 unknown_00[0x12];
    u16 value;
} State0801DC04;

extern State0801DC04 data_02007F10;
extern void func_0801DC24(u16 index);

/* 0801DC04..0801DC18. */
void func_0801DC04(void)
{
    State0801DC04 *state = &data_02007F10;

    func_0801DC24(state->value);
}
