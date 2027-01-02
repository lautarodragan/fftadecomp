/* Byte-identical upstream C import: c9e042201cbff2afeb0108cda849e8eb036ee382.
 * Linkage aliases only; no emitted instructions or helper implementations. */
/* 0x08010FEC GetSpriteAttributes */
#include "graphics/sprite.h"

SpriteAttributes *GetSpriteAttributes(Sprite *sprite)
{
    return &sprite->attributes;
}
