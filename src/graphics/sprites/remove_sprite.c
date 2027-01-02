/* 0x08011428 RemoveSprite */
#include "graphics/sprite_list.h"

void RemoveSprite(Sprite *sprite)
{
    FreeSprite(sprite);
}
