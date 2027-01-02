/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ece7856b4816550174d46a7e6e9b246a5a70a54c
 * Original file: src/08011280.c
 * Original SHA-256: b1c20d9e6e55541c14c8330f26e60cb2a0f41010e36c8760289576e3e8897a8e
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred. Local verification recorded in data/upstream-imports.json.
 */
/* 0x08011280 SetSpriteBackwards */
#include "graphics/sprite.h"

void SetSpriteBackwards(Sprite *sprite, u8 enabled)
{
    if (enabled)
        sprite->flags |= SPRITE_BACKWARDS;
    else
        sprite->flags &= ~SPRITE_BACKWARDS;
}
