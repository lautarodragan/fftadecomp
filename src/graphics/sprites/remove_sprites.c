/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/08010F30.c
 * Original SHA-256: f213dbfece7f0111c8bfd57cc52bced5ff2efcbbceb9cbaa68b1a71f04dc8049
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
/* 0x08010F30 RemoveSprites */
#include "graphics/sprite_list.h"

void RemoveSprites(Sprite **sprites, u16 count)
{
    s16 i = 0;

    for (; i < count; i++) {
        if (sprites[i]) {
            FreeSpriteOfArray(sprites[i]);
            sprites[i] = 0;
        }
    }
}
