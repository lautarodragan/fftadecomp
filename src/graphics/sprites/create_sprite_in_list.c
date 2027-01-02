/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/080113B4.c
 * Original SHA-256: ca77dc772b34d2962d9cede6bf16ead9eb0044cd3570518efb426fef057ca71a
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
/* 0x080113B4 CreateSpriteInList */
#include "graphics/sprite.h"

extern Sprite *CreateSpriteFromPool(u8 list, const void *frames, const void *animations,
                                    u16 animation, u8 space, s16 x, s16 y, s16 z, s16 tile,
                                    s16 palette, u16 flags) __asm__("func_0801093C");

Sprite *CreateSpriteInList(u8 list, const void *frames, const void *animations, u16 animation,
                           u8 space, s16 x, s16 y, s16 z, s16 tile, s16 palette, u16 flags)
{
    return CreateSpriteFromPool(list, frames, animations, animation, space, x, y, z, tile,
                                palette, flags);
}
