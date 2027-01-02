/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/0801AD60.c
 * Original SHA-256: 3116b5fb08df1bae9d3eeae6bd5b3987086a8eec3099da34f8ba8f82196e151e
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
/* 0x0801AD60 PauseMapAnimations */
#include "map/map.h"

extern void SetAnimationPaused(void *animation, u8 paused) __asm__("func_08020F80");

void PauseMapAnimations(u8 paused)
{
    MapView *view = &gMapView;
    void **animations;
    u8 i;

    if (view->first_animation != 0)
        SetAnimationPaused(view->first_animation, paused);
    i = 0;
    animations = view->animations;
    do {
        if (animations[i] != 0)
            SetAnimationPaused(animations[i], paused);
        i++;
    } while (i < 4);
}
