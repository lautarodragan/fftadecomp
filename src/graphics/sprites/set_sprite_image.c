/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ece7856b4816550174d46a7e6e9b246a5a70a54c
 * Original file: src/0801133C.c
 * Original SHA-256: 117e4124f90b0b7201b0750053db21e80da96937c06002e5426c9bddf0addefd
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred. Local verification recorded in data/upstream-imports.json.
 */
/* 0x0801133C SetSpriteImage */
#include "graphics/sprite.h"

void SetSpriteImage(Sprite *sprite, const void *image)
{
    sprite->frames = image;
    sprite->flags |= SPRITE_SINGLE_IMAGE | SPRITE_SINGLE_FRAME;
}
