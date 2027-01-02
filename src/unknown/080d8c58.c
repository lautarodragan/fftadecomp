/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/080D8C58.c
 * Original SHA-256: df0b8fde88cb6fb77be4353876a92544bc7d220ffbd02b71618731e5e49e63a6
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 * Local adaptation: hex dump removed from a comment.
 */
#include "abi/upstream/shubshub/ffta.h"

typedef struct {
    u8 unknown_00[0xA];
    s8 coordinate_A;
    s8 coordinate_B;
} Record080D8C58;

extern void *func_080A880C(void *record);
extern u8 func_0801CC18(u8 column, u8 row);
extern void func_0801CA78(s16 first, s16 second, s16 third,
                         s16 *firstOutput, s16 *secondOutput, s16 *thirdOutput);
extern void func_0801C984(s16 first, s16 second, s16 third,
                         s16 *firstOutput, s16 *secondOutput);

/* 0x080D8C58..0x080D8CD2. */
void func_080D8C58(void *input, s16 *firstOutput, s16 *secondOutput)
{
    s16 intermediate[3];
    s16 coordinates[2];
    s16 *middle = &intermediate[1];
    s16 *last = &intermediate[2];
    s16 *column = &coordinates[0];
    s16 *row = &coordinates[1];
    Record080D8C58 *record = func_080A880C(input);
    u8 value;

    *column = record->coordinate_A;
    *row = record->coordinate_B;
    value = func_0801CC18(*column, *row);
    func_0801CA78(*column, value, *row, &intermediate[0], middle, last);
    func_0801C984(intermediate[0], *middle, *last, firstOutput, secondOutput);
}
