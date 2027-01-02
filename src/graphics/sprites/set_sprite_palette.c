/* 0x08011140 SetSpritePalette */
#include "graphics/sprite.h"

void SetSpritePalette(Sprite *sprite, int palette)
{
    sprite->attributes.palette = palette;
}
