/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/08001DAC.c
 * Original SHA-256: b20f88c0ce06cc1b12d4e1684662e68779abdcc596e317acfd5632fa8cba8a89
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
#include "abi/upstream/shubshub/ffta.h"

extern u8 gSpriteBuffer;
extern u8 gFrontSprites[][384];
extern s32 gFrontSpriteCounts[];

extern s32 AppendSpritePartsPlain(const void *source, s32 x, s32 y, s32 depth,
                        u8 mode, u32 extra, void *buffer,
                        s32 capacity, s32 count);

/* 08001DAC..08001E18: 108 bytes, 47 instructions. */
void DrawFrontSpritePlain(const void *source, s32 x, s32 y, s32 depth,
                   u8 mode, u32 extra)
{
    u8 *current = &gSpriteBuffer;
    void *buffer = gFrontSprites[*current];
    s32 *counts = gFrontSpriteCounts;
    s32 previous = counts[*current];

    counts[*current] = AppendSpritePartsPlain(source, x, y, depth, mode, extra,
                                    buffer, 48, previous);
}
