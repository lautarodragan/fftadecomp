/* 0x08011120 SetSpriteFlipY */
#include "graphics/sprite.h"

void SetSpriteFlipY(Sprite *sprite, u8 flip_y)
{
    sprite->attributes.flip_y = flip_y;
}
