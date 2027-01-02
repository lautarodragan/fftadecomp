/* Imported from https://github.com/shubshub/fftadecomp; commit e1149cf7e771448e8d531abeded13923916237fc; src/08011690.c; SHA256 9fce2acb001e3542c172c2e7121eeac3429799235cb5e62352f0550aa4c379cc; upstream contributors; original notices retained; no additional license grant inferred. Local adaptation: hex dump removed from a comment. */
/* 0x08011690 NextVisibleSprite */
#include "graphics/sprite.h"

static inline s32 IsBlinkedOn(Sprite *sprite)
{
    if ((sprite->flags & (SPRITE_FLICKER | SPRITE_BLINK)) && (sprite->flags & SPRITE_BLINKED_OFF))
        return 0;
    return 1;
}

Sprite *NextVisibleSprite(SpriteIterator *iterator)
{
    while (iterator->next) {
        Sprite *sprite = iterator->next;

        if (sprite->state && !(sprite->flags & SPRITE_HIDDEN) && IsBlinkedOn(sprite)) {
            iterator->next = sprite->next;
            return sprite;
        }
        iterator->next = sprite->next;
    }
    return 0;
}
