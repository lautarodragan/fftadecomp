/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 1a8ef98ec0da7580594f2600c08727d82376610c
 * Original file: src/08019B48.c
 * Original SHA-256: ae0418189038a145ad2784ceec0c5ae80d35773366c54da48407c7e8db7fc926
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred.
 */
#include "ffta.h"

typedef struct {
    u8 enabled;
    u8 unknown_01[0x1B];
    u16 x;
    u16 y;
} SecondaryLayer;

typedef struct {
    u8 enabled;
    u8 unknown_01[3];
} ScrollAxis;

typedef struct {
    u8 background0;
    u8 background1;
    u8 unknown_02[0x22];
    s16 focusX;
    s16 focusY;
    s16 originX;
    s16 originY;
    u16 flags;
    u8 unknown_2E[0x156];
    SecondaryLayer secondary;
    u8 unknown_1A4[0x74];
    ScrollAxis horizontal;
    ScrollAxis vertical;
    u8 unknown_220[4];
    u16 offsetX;
    u16 offsetY;
} ScrollState;

extern ScrollState gMapView;
extern void SetBackgroundScrollX(s16 offset, u8 background);
extern void SetBackgroundScrollY(s16 offset, u8 background);

static inline s32 adjusted_coordinate(const u16 *adjustment, s16 coordinate)
{
    return coordinate + *adjustment;
}

/* Complete target: [0x08019B48, 0x08019C74), 300 bytes, 135 instructions. */
void ApplyCameraScroll(void)
{
    u16 x = gMapView.focusX - gMapView.originX;
    u16 y = gMapView.focusY - gMapView.originY;

    if (gMapView.flags & 0x400)
    {
        if (gMapView.horizontal.enabled)
            x = adjusted_coordinate(&gMapView.offsetX, x);
        if (gMapView.vertical.enabled)
            y = adjusted_coordinate(&gMapView.offsetY, y);
    }
    SetBackgroundScrollX(x, gMapView.background0);
    SetBackgroundScrollY(y, gMapView.background0);
    SetBackgroundScrollX(x, gMapView.background1);
    SetBackgroundScrollY(y, gMapView.background1);

    if (gMapView.flags & 0x400)
    {
        SecondaryLayer *secondary = &gMapView.secondary;

        if (secondary->enabled)
        {
            if (gMapView.horizontal.enabled)
                x = secondary->x + gMapView.offsetX;
            if (gMapView.vertical.enabled)
                y = secondary->y + gMapView.offsetY;
            SetBackgroundScrollX(x, 2);
            SetBackgroundScrollY(y, 2);
            SetBackgroundScrollX(x, 3);
            SetBackgroundScrollY(y, 3);
        }
    }
    gMapView.flags &= ~0x200;
}
