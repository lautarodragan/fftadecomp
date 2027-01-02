/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/08010E64.c
 * Original SHA-256: 21f9295c0b63c9fe2ee4e07369cc4476c928f71c8c16bc2881ad5abd05f27901
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
/* 0x08010E64 RemoveFinishedSprites */
#include "graphics/sprite_list.h"

static inline u8 HasFinished(Sprite *sprite)
{
    if (sprite->state == SPRITE_FINISHED)
        return 1;
    return 0;
}

s16 RemoveFinishedSprites(Sprite **sprites, u16 count)
{
    s16 i = 0;
    s16 free = 0;

    for (; i < count; i++) {
        if (sprites[i] == 0) {
            free++;
        } else if (HasFinished(sprites[i])) {
            FreeSpriteOfArray(sprites[i]);
            sprites[i] = 0;
            free++;
        }
    }
    return free;
}
