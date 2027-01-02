/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ee15e50544c499f1d3c7656af3908184ba3c83e1
 * Original file: src/08011148.c
 * Original SHA-256: 74010367d437f0cccfce2dece75fbb069af51ffece0844b889390cfbeda2830d
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 * Adaptation: include paths pinned under include/abi/upstream/shubshub/pin-ee15e505.
 */
/* 0x08011148 GetSpritePalette */
#include "graphics/sprite.h"

u8 GetSpritePalette(const Sprite *sprite)
{
    return sprite->attributes.palette;
}
