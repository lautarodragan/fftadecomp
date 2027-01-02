/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/080112F0.c
 * Original SHA-256: 2e11844a07874609858854cebcc57044d3696c9991ccc2eacc775b0624f1d5de
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
/* 0x080112F0 SetSpriteTableFormat */
#include "graphics/sprite.h"

void SetSpriteTableFormat(Sprite *sprite_arg, u8 short_frame_offsets, u8 short_animations)
{
    Sprite *sprite = sprite_arg;

    if (short_frame_offsets)
        sprite->flags |= SPRITE_SHORT_FRAME_OFFSETS;
    else
        sprite->flags &= ~SPRITE_SHORT_FRAME_OFFSETS;
    if (short_animations)
        sprite->flags |= SPRITE_SHORT_ANIMATIONS;
    else
        sprite->flags &= ~SPRITE_SHORT_ANIMATIONS;
}
