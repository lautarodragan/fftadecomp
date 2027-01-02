/* Byte-identical upstream C import: c9e042201cbff2afeb0108cda849e8eb036ee382.
 * Linkage aliases only; no emitted instructions or helper implementations. */
/* 0x08011100 SetSpriteObjectMode */
#include "graphics/sprite.h"

void SetSpriteObjectMode(Sprite *sprite, u8 object_mode)
{
    sprite->attributes.object_mode = object_mode;
}
