/* Byte-identical upstream C import: c9e042201cbff2afeb0108cda849e8eb036ee382.
 * Linkage aliases only; no emitted instructions or helper implementations.
 * Local adaptation: hex dump removed from a comment. */
/* 0x080112D4 GetSpriteScale */
#include "graphics/sprite.h"

void GetSpriteScale(const Sprite *sprite, s16 *scale_x, s16 *scale_y, s16 *angle)
{
    *scale_x = sprite->attributes.scale_x;
    *scale_y = sprite->attributes.scale_y;
    *angle = sprite->attributes.angle;
}
