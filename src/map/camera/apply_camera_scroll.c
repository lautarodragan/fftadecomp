/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 1a8ef98ec0da7580594f2600c08727d82376610c
 * Original file: src/08019B48.c
 * Original SHA-256: ae0418189038a145ad2784ceec0c5ae80d35773366c54da48407c7e8db7fc926
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred.
 */
/* 0x08019B48 ApplyCameraScroll */
#include "map/map.h"

extern void SetBackgroundScrollX(s16 x, u8 background);
extern void SetBackgroundScrollY(s16 y, u8 background);

static inline s32 AddShake(const u16 *offset, s16 scroll)
{
    return scroll + *offset;
}

void ApplyCameraScroll(void)
{
    u16 x = gMapView.camera_x - gMapView.origin_x;
    u16 y = gMapView.camera_y - gMapView.origin_y;

    if (gMapView.flags & MAP_SHAKING) {
        if (gMapView.shake.x.pixels)
            x = AddShake((const u16 *)&gMapView.shake.offsets[0], x);
        if (gMapView.shake.y.pixels)
            y = AddShake((const u16 *)&gMapView.shake.offsets[1], y);
    }
    SetBackgroundScrollX(x, gMapView.front_background);
    SetBackgroundScrollY(y, gMapView.front_background);
    SetBackgroundScrollX(x, gMapView.back_background);
    SetBackgroundScrollY(y, gMapView.back_background);

    if (gMapView.flags & MAP_SHAKING) {
        MapChange *change = &gMapView.change;

        if (change->active) {
            if (gMapView.shake.x.pixels)
                x = change->scroll_x + gMapView.shake.offsets[0];
            if (gMapView.shake.y.pixels)
                y = change->scroll_y + gMapView.shake.offsets[1];
            SetBackgroundScrollX(x, 2);
            SetBackgroundScrollY(y, 2);
            SetBackgroundScrollX(x, 3);
            SetBackgroundScrollY(y, 3);
        }
    }
    gMapView.flags &= ~MAP_SCROLL;
}
