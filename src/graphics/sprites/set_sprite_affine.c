/* Byte-identical upstream C import: c9e042201cbff2afeb0108cda849e8eb036ee382.
 * Linkage aliases only; no emitted instructions or helper implementations. */
/* 0x080110F8 SetSpriteAffine */
#include "graphics/sprite.h"

void SetSpriteAffine(Sprite *sprite, u8 affine)
{
    sprite->attributes.affine = affine;
}
