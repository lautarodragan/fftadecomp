/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/0801121C.c
 * Original SHA-256: 2fc49305ba7c370ac1967b4af45863b3d429cb1143df9187cf9e1eba625b51cf
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 * Local adaptation: disassembly listing removed from a comment.
 */
/* 0x0801121C SetSpriteRepeatCount */
#include "graphics/sprite.h"

/* 0 turns the repetition off, -1 repeats for ever. */
void SetSpriteRepeatCount(Sprite *sprite_arg, s16 count)
{
    Sprite *sprite = sprite_arg;

    if (count == 0)
        sprite->flags &= 0xFFFF & ~SPRITE_REPEAT;
    else
        sprite->flags |= SPRITE_REPEAT;
    sprite->repeats = count;
}
