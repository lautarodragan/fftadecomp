/* 0x08011058 SetSpriteOrder */
#include "graphics/sprite_list.h"

extern void InsertSprite(Sprite *sprite) __asm__("ReinsertDefinitionObject");

void SetSpriteOrder(Sprite *sprite_arg, s16 order)
{
    Sprite *sprite = sprite_arg;

    if (sprite->attributes.order != order) {
        sprite->attributes.order = order;
        UNLINK_SPRITE(sprite, gSpriteList0, gSpriteList1, gDrawnSprites, gSpriteList3)
        InsertSprite(sprite);
    }
}
