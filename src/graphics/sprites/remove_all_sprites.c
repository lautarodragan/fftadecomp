/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/08011564.c
 * Original SHA-256: 55a4b76f9a9ad788b8a24ea219867e87d0b7478cca33b26a0701310480e855e5
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
/* 0x08011564 RemoveAllSprites */
#include "graphics/sprite.h"

void RemoveAllSprites(void)
{
    s32 i;

    for (i = 0; i < gSpritePool.count; i++)
        gSpritePool.slots[i].state = SPRITE_FREE;
    gSpritePool.list2 = 0;
    gSpritePool.list0 = 0;
    gSpritePool.list1 = 0;
    gSpritePool.list3 = 0;
}
