/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/08001CF0.c
 * Original SHA-256: 1658a0702d1c282c68d5de80b88af8c4d6f0f0cee9ea13a9bd3d73b502fece2f
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
#include "abi/upstream/shubshub/ffta.h"

extern u8 gSpriteBuffer;
extern u8 gFrontSprites[][384];
extern void *gFrontSpriteCounts[];

extern void *AppendSpriteParts(const void *, s32, s32, u32, u32, u8, u32,
                          void *, u32, void *);

void DrawFrontSprite(const void *source, s32 first, s32 second, u8 mode,
                  u8 first_flag, u8 second_flag, u8 third_flag, u8 fourth_flag,
                  u32 value, u8 count, u32 extra)
{
    u8 *current = &gSpriteBuffer;
    void *buffer = gFrontSprites[*current];
    void **entries = gFrontSpriteCounts;
    void *previous = entries[*current];
    u32 flags = (u32)mode << 10;

    if (first_flag)
        flags |= 0x1000;
    if (second_flag)
        flags |= 0x2000;
    if (third_flag)
        flags |= 0x10000000;
    if (fourth_flag)
        flags |= 0x20000000;
    entries[*current] = AppendSpriteParts(source, first, second, flags, value,
        count, extra, buffer, 48, previous);
}
