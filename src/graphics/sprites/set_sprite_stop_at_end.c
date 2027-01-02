/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 43f7f78cfe893ab4d99d2004e0740459589bfb5c (PR #20)
 * Original file: src/08011248.c
 * Original SHA-256: 51fcc603f886b9e58b9bbd7fa94d2d55b9f9f936325cfeb3304c3e16b695d31e
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred. Validation: data/upstream-imports-20261030.json.
 */
/* 0x08011248 SetSpriteStopAtEnd */
#include "graphics/sprite.h"

void SetSpriteStopAtEnd(Sprite *sprite, u8 enabled)
{
    if (enabled) {
        sprite->flags |= SPRITE_STOP_AT_END;
        sprite->flags &= ~SPRITE_REPEAT;
    } else {
        sprite->flags &= ~SPRITE_STOP_AT_END;
        sprite->flags |= SPRITE_REPEAT;
    }
}
