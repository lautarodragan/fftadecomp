/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/080116DC.c
 * Original SHA-256: d5cd592c9faae6c4de5b6a8fbba955bea4d67641ae5188e9e4ef3c19daf2e981
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 * Local adaptation: hex dump removed from a comment.
 */
/* 0x080116DC SkipFixedOrderSprites */
#include "graphics/sprite.h"

static inline u8 HasFixedOrder(Sprite *sprite)
{
    if (sprite->attributes.space == SPRITE_SPACE_SCREEN)
        return 1;
    if (sprite->attributes.space == SPRITE_SPACE_MAP)
        return 1;
    if (sprite->flags & SPRITE_FIXED_ORDER)
        return 1;
    return 0;
}

void SkipFixedOrderSprites(SpriteIterator *iterator)
{
    Sprite *sprite = *iterator->head;

    while (HasFixedOrder(sprite)) {
        sprite = sprite->next;
        if (sprite == 0)
            break;
    }
    iterator->next = sprite;
}
