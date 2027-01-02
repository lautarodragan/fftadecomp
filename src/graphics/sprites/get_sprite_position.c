/* 0x08011040 GetSpritePosition */
#include "graphics/sprite.h"

u32 GetSpritePosition(const Sprite *sprite, u16 *x, u16 *y, u16 *z)
{
    *x = sprite->attributes.x;
    *y = sprite->attributes.y;
    *z = sprite->attributes.z;
    return sprite->attributes.space;
}
