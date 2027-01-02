/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ece7856b4816550174d46a7e6e9b246a5a70a54c
 * Original file: src/0801DDB4.c
 * Original SHA-256: d1fecf3aedc72bc3a0c638044f90ef2406323d57b7ddad376913a854a71d2d16
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred. Local verification recorded in data/upstream-imports.json.
 */
/* 0x0801DDB4 StartMapShake */
#include "map/map.h"

/* jitter: every change also adds a random number from -jitter to jitter. */
void StartMapShake(u8 axes, u8 pixels, u8 interval, u8 jitter)
{
    int started = 0;
    MapShake *shake = &gMapShake;

    if (axes == MAP_AXIS_X || axes == MAP_AXIS_BOTH) {
        shake->x.pixels = pixels;
        shake->x.interval = interval;
        shake->x.jitter = jitter;
        shake->timers[0] = interval;
        shake->negative[0] = 0;
        shake->offsets[0] = 0;
        started = 1;
    }
    if (axes == MAP_AXIS_Y || axes == MAP_AXIS_BOTH) {
        ShakeSetting *y = &gMapShakeY;

        y->pixels = pixels;
        y->interval = interval;
        y->jitter = jitter;
        shake->timers[1] = interval;
        shake->negative[1] = 0;
        shake->offsets[1] = 0;
        started = 1;
    }
    if (started)
        gMapView.flags |= MAP_SHAKING;
}
