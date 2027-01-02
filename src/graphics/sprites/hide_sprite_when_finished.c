/* 0x08011198 HideSpriteWhenFinished */
#include "graphics/sprite.h"

void HideSpriteWhenFinished(Sprite *sprite)
{
    sprite->flags |= SPRITE_HIDE_AT_END;
}
