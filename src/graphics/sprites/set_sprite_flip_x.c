/* 0x08011118 SetSpriteFlipX */
#include "graphics/sprite.h"

void SetSpriteFlipX(Sprite *sprite, u8 flip_x)
{
    sprite->attributes.flip_x = flip_x;
}
