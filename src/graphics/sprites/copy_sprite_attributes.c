/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/08010FD0.c
 * Original SHA-256: ac92c79097cafa3a8af52d8a8378bf36b60758a4289cd0043a50dd1e5a30a062
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
/* 0x08010FD0 CopySpriteAttributes */
#include "graphics/sprite.h"

/* The pointer may be any place with room for SpriteAttributes. */
extern void (*const gCopyBytes)(void *destination, const void *source, s32 size);

void CopySpriteAttributes(const Sprite *sprite, void *destination)
{
    gCopyBytes(destination, &sprite->attributes, sizeof(sprite->attributes));
}
