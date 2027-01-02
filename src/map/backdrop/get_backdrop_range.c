/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/0801DD00.c
 * Original SHA-256: b5f246d6a245c99fc0a619146ac05d979c58ea86b26848995eb9147c40010079
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
/* 0x0801DD00 GetBackdropRange */
#include "map/map.h"

void GetBackdropRange(u16 *color_count, u16 *top, u16 *bottom, u32 *colors)
{
    MapBackdrop *backdrop = &gMapBackdrop;

    *color_count = 0;
    *top = 0;
    *bottom = 0;
    *colors = 0;
    if (backdrop->number != 0xFF) {
        *color_count = backdrop->color_count;
        *top = backdrop->top;
        *bottom = backdrop->bottom;
        *colors = (u32)backdrop->first;
    }
}
