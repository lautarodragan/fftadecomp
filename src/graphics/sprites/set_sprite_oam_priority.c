/* 0x08011138 SetSpriteOamPriority */
#include "graphics/sprite.h"

void SetSpriteOamPriority(Sprite *sprite, u32 priority)
{
    sprite->attributes.oam_priority = priority;
}
