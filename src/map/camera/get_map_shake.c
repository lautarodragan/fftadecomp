/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/0801E038.c
 * Original SHA-256: 8b5af488f813a1dbfd23f1613e046648b965be3a6a31c2815a51fda2a6d99f92
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
/* 0x0801E038 GetMapShake */
#include "map/map.h"

void GetMapShake(u8 axes, u8 *pixels, u8 *interval, u8 *jitter)
{
    const ShakeSetting *setting;

    if (axes == MAP_AXIS_X || axes == MAP_AXIS_BOTH) {
        setting = &gMapShake.x;
        if (pixels)
            *pixels = setting->pixels;
        if (interval)
            *interval = setting->interval;
        if (jitter)
            *jitter = setting->jitter;
    }
    if (axes == MAP_AXIS_Y || axes == MAP_AXIS_BOTH) {
        setting = &gMapShakeY;
        if (pixels)
            *pixels = setting->pixels;
        if (interval)
            *interval = setting->interval;
        if (jitter)
            *jitter = setting->jitter;
    }
}
