/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ee15e50544c499f1d3c7656af3908184ba3c83e1
 * Original file: src/08011154.c
 * Original SHA-256: 823ba6c1c57e160c1df654485a7eaf1227ba90183201abfc8c6b3d2c2fa72c1e
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 * Adaptation: include paths pinned under include/abi/upstream/shubshub/pin-ee15e505.
 */
/* 0x08011154 GetSpriteTile */
#include "graphics/sprite.h"

s16 GetSpriteTile(const Sprite *sprite)
{
    return sprite->attributes.tile;
}
