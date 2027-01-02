/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/08138D60.c
 * Original SHA-256: c3cbb99941fcde01d8726ffe248bc83a141278897f6136282b7f44da26f15d45
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
#include "abi/upstream/shubshub/ffta.h"

extern u8 data_02003CB0[];
extern u32 LoadGame(u32, const void *);

u8 FindReadableSaves(void)
{
    u8 mask = LoadGame(0, data_02003CB0) != 0;

    if (LoadGame(1, data_02003CB0))
        mask |= 2;
    if (LoadGame(2, data_02003CB0))
        mask |= 4;
    return mask;
}
