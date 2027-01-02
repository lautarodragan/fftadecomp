/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/08001F34.c
 * Original SHA-256: d76a4353cbbd0971fd00b08c9eb0813e3537632a57856d3fa017aa6a060bbf4e
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
#include "abi/upstream/shubshub/ffta.h"

extern u8 gSpriteBuffer;
extern u8 gSprites[][1024];
extern u32 *gSpriteCounts[];

extern u32 *AppendSpriteParts(const void *source, s32 x, s32 y,
                         u32 flags, u32 value, u8 mode,
                         const void *transform, u8 *entries,
                         u32 capacity, u32 *output);

void DrawSprite(const void *source, s32 x, s32 y, u8 variant,
                   u8 flip_x, u8 flip_y, u8 flag_28, u8 flag_29,
                   u32 value, u8 mode, const void *transform)
{
    u8 *entries = gSprites[gSpriteBuffer];
    u32 *output = gSpriteCounts[gSpriteBuffer];
    u32 flags = variant << 10;

    if (flip_x)
        flags |= 0x1000;
    if (flip_y)
        flags |= 0x2000;
    if (flag_28)
        flags |= 0x10000000;
    if (flag_29)
        flags |= 0x20000000;

    gSpriteCounts[gSpriteBuffer] = AppendSpriteParts(source, x, y, flags,
        value, mode, transform, entries, 128, output);
}
