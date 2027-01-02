/* 0x08011014 SetSpriteAnimation */
#include "graphics/sprite.h"

void SetSpriteAnimation(Sprite *sprite, u16 animation)
{
    sprite->animation = animation;
    sprite->step = 0;
    sprite->elapsed = 0;
    if (sprite->state == SPRITE_FINISHED)
        sprite->state = SPRITE_PLAYING;
}
