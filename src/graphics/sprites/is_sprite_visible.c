/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ee15e50544c499f1d3c7656af3908184ba3c83e1
 * Original file: src/08011180.c
 * Original SHA-256: 48305265035be54bda36a28ff384eccbe47089abdec7cb00d4138df78f4843d9
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 * Adaptation: include paths pinned under include/abi/upstream/shubshub/pin-ee15e505.
 */
/* 0x08011180 IsSpriteVisible */
#include "graphics/sprite.h"

u8 IsSpriteVisible(const Sprite *sprite)
{
    return !(sprite->flags & SPRITE_HIDDEN);
}
