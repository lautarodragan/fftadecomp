/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/0801ADA4.c
 * Original SHA-256: ce930e081cc1e7f024feab4c1e471d71b5830db6860c2c9210606acc40fe4ed9
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
/* 0x0801ADA4 RemoveMapAnimations */
#include "map/map.h"

extern void RemoveAnimation(void *animation) __asm__("func_08020F64");

void RemoveMapAnimations(void)
{
    MapView *view = &gMapView;
    void **animations;
    u8 i;

    if (view->first_animation != 0)
        RemoveAnimation(view->first_animation);
    i = 0;
    animations = view->animations;
    do {
        if (animations[i] != 0)
            RemoveAnimation(animations[i]);
        i++;
    } while (i < 4);
}
