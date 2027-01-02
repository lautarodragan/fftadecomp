/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/080114FC.c
 * Original SHA-256: a2af1f0a1d0183f437c13f7c5437295096e98018e93ec678fed42e6e46b2264d
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
/* 0x080114FC RemoveSpritesOfList */
#include "graphics/sprite.h"

void RemoveSpritesOfList(u8 list)
{
    s32 i;

    for (i = 0; i < gSpritePool.count; i++) {
        u32 offset = i * sizeof(Sprite);
        Sprite *sprite = (Sprite *)((u8 *)gSpritePool.slots + offset);

        if (sprite->state && sprite->attributes.list == list)
            sprite->state = SPRITE_FREE;
    }

    switch (list) {
    case 0: gSpritePool.list0 = 0; break;
    case 1: gSpritePool.list1 = 0; break;
    case 2: gSpritePool.list2 = 0; break;
    case 3: gSpritePool.list3 = 0; break;
    }
}
