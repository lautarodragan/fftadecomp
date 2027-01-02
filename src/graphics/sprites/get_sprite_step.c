/* Byte-identical upstream C import: c9e042201cbff2afeb0108cda849e8eb036ee382.
 * Linkage aliases only; no emitted instructions or helper implementations. */
/* 0x08011030 GetSpriteStep */
#include "graphics/sprite.h"

u16 GetSpriteStep(const Sprite *sprite)
{
    return sprite->step;
}
