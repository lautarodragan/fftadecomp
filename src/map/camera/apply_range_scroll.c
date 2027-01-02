/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 1a8ef98ec0da7580594f2600c08727d82376610c
 * Original file: src/08019C74.c
 * Original SHA-256: 625ddea768e0fc15992f1e4b9a792d752ebffd8d7d09d07f2e623a1a790aa37b
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred.
 */
/* 0x08019C74 ApplyRangeScroll */
#include "map/map.h"

extern void SetBackgroundScrollX(s16 x, u8 background);
extern void SetBackgroundScrollY(s16 y, u8 background);

static inline s32 AddShake(const u16 *offset, s16 scroll)
{
    return scroll + *offset;
}

void ApplyRangeScroll(void)
{
    u16 x = (u16)(gMapView.camera_x - gMapView.range.x);
    u16 y = (u16)(gMapView.camera_y - gMapView.range.y);

    if (gMapView.flags & MAP_SHAKING) {
        if (gMapView.shake.x.pixels)
            x = AddShake((const u16 *)&gMapView.shake.offsets[0], x);
        if (gMapView.shake.y.pixels)
            y = AddShake((const u16 *)&gMapView.shake.offsets[1], y);
    }
    SetBackgroundScrollX(x, 1);
    SetBackgroundScrollY(y, 1);
    SetBackgroundScrollX(x, 0);
    SetBackgroundScrollY(y, 0);
}
