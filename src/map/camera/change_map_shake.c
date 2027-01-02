/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/0801DFDC.c
 * Original SHA-256: 5886b455b902c12e38ed53ff4798924fe3a075ef206aab88dcbb150f0895b496
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
/* 0x0801DFDC ChangeMapShake */
#include "map/map.h"

/* 0 leaves a value as it is. */
void ChangeMapShake(u8 axes, u8 pixels, u8 interval, u8 jitter)
{
    ShakeSetting *setting;

    if (axes == MAP_AXIS_X || axes == MAP_AXIS_BOTH) {
        setting = &gMapShake.x;
        if (pixels)
            setting->pixels = pixels;
        if (interval)
            setting->interval = interval;
        if (jitter)
            setting->jitter = jitter;
    }
    if (axes == MAP_AXIS_Y || axes == MAP_AXIS_BOTH) {
        setting = &gMapShakeY;
        if (pixels)
            setting->pixels = pixels;
        if (interval)
            setting->interval = interval;
        if (jitter)
            setting->jitter = jitter;
    }
}
