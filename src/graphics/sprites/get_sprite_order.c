/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/080110CC.c
 * Original SHA-256: 7236cf91a2086625b891e68a1c2c3ff85b4a0b4ff8f4c18fa458f14b3ad57080
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
/* 0x080110CC GetSpriteOrder */
#include "graphics/sprite.h"

s8 GetSpriteOrder(const Sprite *sprite)
{
    return sprite->attributes.order;
}
