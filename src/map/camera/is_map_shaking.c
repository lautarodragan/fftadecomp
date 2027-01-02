/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/0801DF8C.c
 * Original SHA-256: dfb6cb4d90824ba2ccbd8f5a7dbdcab157f9182857e09d477b214398ca1d607a
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
/* 0x0801DF8C IsMapShaking */
#include "map/map.h"

u8 IsMapShaking(u8 axes)
{
    if (!(gMapView.flags & MAP_SHAKING))
        return 0;
    if ((axes == MAP_AXIS_X || axes == MAP_AXIS_BOTH) && !gMapView.shake.x.pixels)
        return 0;
    if ((axes == MAP_AXIS_Y || axes == MAP_AXIS_BOTH) && !gMapView.shake.y.pixels)
        return 0;
    return 1;
}
