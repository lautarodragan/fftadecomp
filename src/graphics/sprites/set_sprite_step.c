/* Byte-identical upstream C import: c9e042201cbff2afeb0108cda849e8eb036ee382.
 * Linkage aliases only; no emitted instructions or helper implementations. */
/* 0x08011034 SetSpriteStep */
#include "graphics/sprite.h"

void SetSpriteStep(Sprite *sprite, u16 step)
{
    sprite->step = step;
    sprite->elapsed = 0;
}
