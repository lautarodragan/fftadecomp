/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ece7856b4816550174d46a7e6e9b246a5a70a54c
 * Original file: src/08011204.c
 * Original SHA-256: 1ce605c0b53fc4fb3a3783f0d48a85ff50b097f2496e5bf3189fa0a15072bfb7
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred. Local verification recorded in data/upstream-imports.json.
 */
/* 0x08011204 ToggleSpriteBlinkPhase */
#include "graphics/sprite.h"

void ToggleSpriteBlinkPhase(Sprite *sprite)
{
    if (sprite->flags & (SPRITE_FLICKER | SPRITE_BLINK))
        sprite->flags ^= SPRITE_BLINKED_OFF;
}
