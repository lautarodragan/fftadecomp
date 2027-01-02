/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 11946243ba373da48154ed04cb3bb31e52dad97b
 * Original file: src/0801DE88.c
 * Original SHA-256: c9e8311f2c4c4e9a8173c819d00d2bae29b508f5910c7f355f85b5ab4517d28f
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred.
 */
/* 0x0801DE88 UpdateMapShake */
#include "map/map.h"

extern s16 NextRandom(void);

typedef struct {
    ShakeSetting setting;
    u8 unknown_04[6];
    s16 offset;
} ShakeY;

extern ShakeY gMapShakeWithY __asm__("gMapShakeY");

void UpdateMapShake(void)
{
    MapShake *shake = &gMapShake;
    ShakeSetting *x = &shake->x;
    ShakeY *y;

    if (x->pixels != 0 && --shake->timers[0] == 0) {
        if (shake->negative[0] == 0) {
            shake->negative[0] = 1;
            shake->offsets[0] = -x->pixels;
        } else {
            shake->negative[0] = 0;
            shake->offsets[0] = x->pixels;
        }
        if (x->jitter != 0) {
            int range = x->jitter * 2;
            u16 random = NextRandom() % (range + 1);
            s16 distance = random - x->jitter;

            gMapView.shake.offsets[0] += distance;
        }
        shake->timers[0] = x->interval;
        gMapView.flags |= MAP_SCROLL;
    }

    y = &gMapShakeWithY;
    if (y->setting.pixels != 0 && --shake->timers[1] == 0) {
        if (shake->negative[1] == 0) {
            shake->negative[1] = 1;
            y->offset = -y->setting.pixels;
        } else {
            shake->negative[1] = 0;
            y->offset = y->setting.pixels;
        }
        if (y->setting.jitter != 0) {
            int range = y->setting.jitter * 2;
            u16 random = NextRandom() % (range + 1);
            s16 distance = random - y->setting.jitter;

            gMapView.shake.offsets[1] += distance;
        }
        shake->timers[1] = y->setting.interval;
        gMapView.flags |= MAP_SCROLL;
    }
}
