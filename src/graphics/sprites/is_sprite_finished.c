/* 0x08010FF0 IsSpriteFinished */
#include "graphics/sprite.h"

u32 IsSpriteFinished(const Sprite *sprite)
{
    if (sprite->state == SPRITE_FINISHED)
        return 1;
    return 0;
}
