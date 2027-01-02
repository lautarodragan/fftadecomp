/* 0x08011128 GetSpriteFlipX */
#include "graphics/sprite.h"

u32 GetSpriteFlipX(const Sprite *sprite)
{
    return sprite->attributes.flip_x;
}
