/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ee15e50544c499f1d3c7656af3908184ba3c83e1
 * Original file: src/08011004.c
 * Original SHA-256: 8deb0783a27ae67bd805d554849f3e0366904ffd6364a3f936e4d5b8a37aedc4
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 * Adaptation: include paths pinned under include/abi/upstream/shubshub/pin-ee15e505.
 */
/* 0x08011004 RestartSprite */
#include "graphics/sprite.h"

void RestartSprite(Sprite *sprite)
{
    sprite->step = 0;
    sprite->elapsed = 0;
    sprite->state = SPRITE_PLAYING;
}
