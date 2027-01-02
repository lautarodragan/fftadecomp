/* 0x080111A8 SetSpriteFlicker */
#include "graphics/sprite.h"

void SetSpriteFlicker(Sprite *sprite, u8 enabled)
{
    if (enabled)
        sprite->flags |= SPRITE_FLICKER;
    else
        sprite->flags &= ~SPRITE_FLICKER;
}
