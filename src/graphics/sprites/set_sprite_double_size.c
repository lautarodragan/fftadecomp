/* Byte-identical upstream C import: c9e042201cbff2afeb0108cda849e8eb036ee382.
 * Linkage aliases only; no emitted instructions or helper implementations. */
/* 0x080112E8 SetSpriteDoubleSize */
#include "graphics/sprite.h"

void SetSpriteDoubleSize(Sprite *sprite, u8 double_size)
{
    sprite->attributes.double_size = double_size;
}
