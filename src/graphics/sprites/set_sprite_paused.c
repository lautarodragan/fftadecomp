/* 0x080112A4 SetSpritePaused */
#include "graphics/sprite.h"

void SetSpritePaused(Sprite *sprite, u8 enabled)
{
    if (enabled)
        sprite->flags |= SPRITE_PAUSED;
    else
        sprite->flags &= ~SPRITE_PAUSED;
}
