/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/08001ED0.c
 * Original SHA-256: a9fd1de853da2d117b49c4991dcbed61ed009ab91f87d534ed80fb18282d34a6
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
#include "abi/upstream/shubshub/ffta.h"

extern u8 gLateSpriteBuffer;
extern u8 gUpperSprites[][256];
extern u32 *gUpperSpriteCounts[];
extern u32 *AppendSpritePartsPlain(const void *source, s32 x, s32 y, u32 flags,
                         u8 mode, const void *transform, u8 *entries,
                         u32 capacity, u32 *output);

/* 08001ED0..08001F34: 100 bytes, 43 instructions. */
void DrawUpperSpritePlain(const void *source, s32 x, s32 y, u32 flags,
                   u8 mode, const void *transform)
{
    u8 *current = &gLateSpriteBuffer;
    u8 *entries = gUpperSprites[*current];
    u32 **outputs = gUpperSpriteCounts;
    u32 *output = outputs[*current];

    outputs[*current] = AppendSpritePartsPlain(source, x, y, flags, mode, transform,
                                     entries, 32, output);
}
