/* Imported from https://github.com/shubshub/fftadecomp; commit e1149cf7e771448e8d531abeded13923916237fc; src/08010D2C.c; SHA256 200af7fa15e23fa9ba56966796a61cac2a555ba5bbc41185f9779e5b2ddbfb27; upstream contributors; original notices retained; no additional license grant inferred. */
/* 0x08010D2C SelectSpriteFrame */
#include "graphics/sprite.h"

/* -1: the current animation or step. */
static inline s32 GetFrame(Sprite *sprite, s16 animation, s16 index)
{
    if (animation == -1)
        animation = sprite->animation;
    if (index == -1)
        index = sprite->step;
    if (sprite->flags & SPRITE_SHORT_ANIMATIONS) {
        const ShortSpriteAnimation *short_form = (const ShortSpriteAnimation *)
            (sprite->animations + ((const u16 *)sprite->animations)[animation]);

        return short_form->steps[index].frame;
    } else {
        const SpriteAnimation *long_form = (const SpriteAnimation *)
            (sprite->animations + ((const u32 *)sprite->animations)[animation]);

        return long_form->steps[index].frame;
    }
}

void SelectSpriteFrame(Sprite *sprite)
{
    const void **current = &sprite->attributes.image;
    s16 count = sprite->step_count;
    s16 index = sprite->step;
    s16 frame;

    if (sprite->flags & SPRITE_BACKWARDS)
        index = count - index - 1;
    frame = GetFrame(sprite, -1, index);
    if (sprite->flags & SPRITE_SHORT_FRAME_OFFSETS)
        *current = sprite->frames + ((const u16 *)sprite->frames)[frame];
    else
        *current = sprite->frames + ((const u32 *)sprite->frames)[frame];
}
