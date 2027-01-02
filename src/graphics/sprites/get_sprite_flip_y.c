/* 0x08011130 GetSpriteFlipY */
#include "graphics/sprite.h"

u32 GetSpriteFlipY(const Sprite *sprite)
{
    return sprite->attributes.flip_y;
}
