/* 0x08011150 SetSpriteTile */
#include "graphics/sprite.h"

void SetSpriteTile(Sprite *sprite, int tile)
{
    sprite->attributes.tile = tile;
}
