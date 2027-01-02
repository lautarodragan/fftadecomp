/* Byte-identical upstream C import: c9e042201cbff2afeb0108cda849e8eb036ee382.
 * Linkage aliases only; no emitted instructions or helper implementations.
 * Local adaptation: hex dump removed from a comment. */
/* 0x080112CC SetSpriteScale */
#include "graphics/sprite.h"

/* 0x100 is the normal size, 0x10000 a full turn. Needs SetSpriteAffine. */
void SetSpriteScale(Sprite *sprite, s16 scale_x, s16 scale_y, s16 angle)
{
    sprite->attributes.scale_x = scale_x;
    sprite->attributes.scale_y = scale_y;
    sprite->attributes.angle = angle;
}
