/* 0x08010DD0 UpdateSprites */
#include "graphics/sprite_list.h"

extern u32 AdvanceSpriteAnimation(Sprite *sprite) __asm__("RetailCall_08010afc");
extern void SelectSpriteFrame(Sprite *sprite);

void UpdateSprites(void)
{
    Sprite *sprite = gSpritePool.slots;
    int remaining = gSpritePool.count;

    do {
        do {
            if (sprite->state) {
                if (AdvanceSpriteAnimation(sprite) == 0)
                    FreeSprite(sprite);
                if ((sprite->flags & (SPRITE_SINGLE_IMAGE | SPRITE_SINGLE_FRAME)) == 0)
                    SelectSpriteFrame(sprite);
            }
            ++sprite;
        } while (0);
        --remaining;
    } while (remaining > 0);
}
