/* 0x0801115C SetSpriteVisible */
#include "graphics/sprite.h"

void SetSpriteVisible(Sprite *sprite, u8 visible)
{
    if (visible)
        sprite->flags &= ~SPRITE_HIDDEN;
    else
        sprite->flags |= SPRITE_HIDDEN;
}
