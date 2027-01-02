/* 0x08011348 CreateAnimatedSprite */
#include "graphics/sprite.h"

extern Sprite *CreateSpriteFromPool(u8 list, const void *frames, const void *animations,
                                    u16 animation, u8 space, s16 x, s16 y, s16 z, s16 tile,
                                    s16 palette, u16 flags) __asm__("RetailCreateDefinitionObject");

Sprite *CreateAnimatedSprite(const void *frames, const void *animations, u16 animation,
                             u8 space, s16 x, s16 y, s16 z, s16 tile, s16 palette, u16 flags)
{
    return CreateSpriteFromPool(2, frames, animations, animation, space, x, y, z, tile, palette,
                                flags);
}
