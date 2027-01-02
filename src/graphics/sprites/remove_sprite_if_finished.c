/* 0x08011484 RemoveSpriteIfFinished */
#include "graphics/sprite_list.h"

static inline u8 HasFinished(Sprite *sprite)
{
    if (sprite->state == SPRITE_FINISHED)
        return 1;
    return 0;
}

Sprite *RemoveSpriteIfFinished(Sprite *sprite)
{
    if (sprite != 0 && HasFinished(sprite)) {
        FreeSprite(sprite);
        return 0;
    }
    return sprite;
}
