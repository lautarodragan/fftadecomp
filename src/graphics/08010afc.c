/* Imported from https://github.com/shubshub/fftadecomp; commit e1149cf7e771448e8d531abeded13923916237fc; src/08010AFC.c; SHA256 71b6a1790a941b56c2651b22bc52c1cc8a27710bb99a7b5177051705af034e1c; upstream contributors; original notices retained; no additional license grant inferred. */
/* 0x08010AFC func_08010AFC */
#include "graphics/sprite.h"

/* 0x08010AFC UpdateObjectAnimationState: counts the blinking and the time of the
 * current step. Returns 0 when UpdateSprites must remove the sprite. */
extern u16 CountObjectAnimationSteps(Sprite *sprite, s16 index, u16 format)
    __asm__("func_0801075C");

/* -1: the current animation or step. */
static inline s32 get_duration(Sprite *sprite, s16 animation, s16 index)
{
    if (animation == -1)
        animation = sprite->animation;
    if (index == -1)
        index = sprite->step;
    if (sprite->flags & SPRITE_SHORT_ANIMATIONS) {
        const ShortSpriteAnimation *short_form = (const ShortSpriteAnimation *)
            (sprite->animations + ((const u16 *)sprite->animations)[animation]);

        return short_form->steps[index].duration;
    } else {
        const SpriteAnimation *long_form = (const SpriteAnimation *)
            (sprite->animations + ((const u32 *)sprite->animations)[animation]);

        return long_form->steps[index].duration;
    }
}

u32 UpdateObjectAnimationState(Sprite *sprite) __asm__("func_08010AFC");

u32 UpdateObjectAnimationState(Sprite *sprite)
{
    u32 result = 1;
    u16 length;
    s16 count;
    s16 index;
    s32 duration;
    u32 stop;
    u32 restart;
    s16 previous;

    if (sprite->flags & SPRITE_FLICKER) {
        sprite->flags ^= SPRITE_BLINKED_OFF;
    } else if (sprite->flags & SPRITE_BLINK) {
        sprite->blink_elapsed++;
        if (sprite->blink_elapsed <= sprite->blink_on)
            sprite->flags &= ~SPRITE_BLINKED_OFF;
        else
            sprite->flags |= SPRITE_BLINKED_OFF;
        if (sprite->blink_elapsed == sprite->blink_on + sprite->blink_off)
            sprite->blink_elapsed = 0;
    }

    if (sprite->state == SPRITE_FINISHED)
        return result;
    if (sprite->flags & SPRITE_PAUSED)
        return result;
    if (sprite->flags & (SPRITE_SINGLE_IMAGE | SPRITE_SINGLE_FRAME))
        return result;

    length = CountObjectAnimationSteps(sprite, -1, 0);
    count = sprite->step_count;
    index = sprite->step;
    if (sprite->flags & SPRITE_BACKWARDS)
        index = count - index - 1;
    duration = get_duration(sprite, -1, index);
    sprite->elapsed++;
    if (sprite->elapsed < duration)
        return result;

    stop = 0;
    restart = 0;
    sprite->elapsed = 0;
    previous = sprite->step;
    sprite->step++;
    if (sprite->step == length) {
        if (sprite->flags & SPRITE_STOP_AT_END) {
            stop = 1;
        } else if (sprite->flags & SPRITE_REPEAT) {
            if (sprite->repeats > 0)
                sprite->repeats--;
            if (sprite->repeats == 0) {
                sprite->flags &= ~SPRITE_REPEAT;
                stop = 1;
            } else {
                restart = 1;
            }
        } else {
            stop = 1;
        }
    } else if (sprite->step == length - 1) {
        if (get_duration(sprite, -1, count - 1) == SPRITE_STEP_RESTART) {
            if (sprite->flags & SPRITE_STOP_AT_END)
                stop = 1;
            else
                restart = 1;
        }
    }

    if (restart) {
        sprite->step = 0;
    } else if (stop == 1) {
        sprite->step = previous;
        sprite->state = SPRITE_FINISHED;
        if (sprite->flags & SPRITE_HIDE_AT_END)
            sprite->flags |= SPRITE_HIDDEN;
        if (sprite->flags & SPRITE_REMOVE_AT_END)
            result = 0;
    }
    return result;
}
