/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 43f7f78cfe893ab4d99d2004e0740459589bfb5c (PR #20)
 * Original file: src/0801DE20.c
 * Original SHA-256: a581998c7bcbcae85e9e30c726a7e3f89a46be3ef9690268ba69b3873123e80e
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred. Validation: data/upstream-imports-20261030.json.
 */
/* 0x0801DE20 StopMapShake */
#include "map/map.h"

void StopMapShake(u8 axes)
{
    if (axes == MAP_AXIS_X || axes == MAP_AXIS_BOTH)
        gMapView.shake.x.pixels = 0;
    if (axes == MAP_AXIS_Y || axes == MAP_AXIS_BOTH)
        gMapView.shake.y.pixels = 0;
    if (gMapView.shake.x.pixels == 0 && gMapView.shake.y.pixels == 0)
        gMapView.flags &= ~MAP_SHAKING;
    gMapView.flags |= MAP_SCROLL;
}
