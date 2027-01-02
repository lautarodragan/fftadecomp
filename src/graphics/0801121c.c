/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/0801121C.c
 * Original SHA-256: 2fc49305ba7c370ac1967b4af45863b3d429cb1143df9187cf9e1eba625b51cf
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 * Local adaptation: disassembly listing removed from a comment.
 */
/* func_0801121C - 0x0801121C, 44 bytes (0x0801121C .. 0x08011248)
 *
 * Bit 11 of the halfword at +0x14 follows the flag: clear when it is zero,
 * set otherwise; the flag itself lands in the halfword at +0x16.
 */

#include "graphics/animation.h"

typedef struct {
    u8 unknown_00[0x14];
    u16 flags;
    u16 repeat_count;
} ObjectAnimationRepeatView;

void SetObjectAnimationRepeatCount(ObjectAnimationRepeatView *arg, s16 count)
    __asm__("func_0801121C");

void SetObjectAnimationRepeatCount(ObjectAnimationRepeatView *arg, s16 count)
{
    ObjectAnimationRepeatView *item = arg;

    if (count == 0)
        item->flags &= 0xF7FF;
    else
        item->flags |= ANIMATION_REPEAT_COUNTDOWN;

    item->repeat_count = count;
}
