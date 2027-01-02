/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 43f7f78cfe893ab4d99d2004e0740459589bfb5c (PR #20)
 * Original file: src/080111CC.c
 * Original SHA-256: e8827f056e5762830a96d56f0aaa4a9a12f9b68c2f5b78765b2058f5399d4b71
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred. Validation: data/upstream-imports-20261030.json.
 */
/* 0x080111CC SetSpriteBlink */
#include "graphics/sprite.h"

void SetSpriteBlink(Sprite *sprite, u8 enabled, u8 frames_on, u8 frames_off)
{
    if (enabled) {
        sprite->flags |= SPRITE_BLINK;
        sprite->blink_on = frames_on;
        sprite->blink_off = frames_off;
        sprite->blink_elapsed = 0;
    } else {
        sprite->flags &= ~SPRITE_BLINK;
    }
}
