/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ece7856b4816550174d46a7e6e9b246a5a70a54c
 * Original file: src/080110D8.c
 * Original SHA-256: 49d84d4f41926840de1e2657cc3fed935d3d93716180794e95f4fbe99afcfef9
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred. Local verification recorded in data/upstream-imports.json.
 */
/* 0x080110D8 HasSpriteFixedOrder */
#include "graphics/sprite.h"

u8 HasSpriteFixedOrder(const Sprite *sprite)
{
    if (sprite->attributes.space == SPRITE_SPACE_SCREEN)
        return 1;
    if (sprite->attributes.space == SPRITE_SPACE_MAP)
        return 1;
    if ((sprite->flags & SPRITE_FIXED_ORDER) == 0)
        return 0;
    return 1;
}
