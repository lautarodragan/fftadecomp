/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 1a8ef98ec0da7580594f2600c08727d82376610c
 * Original file: src/08019C74.c
 * Original SHA-256: 625ddea768e0fc15992f1e4b9a792d752ebffd8d7d09d07f2e623a1a790aa37b
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred.
 */
#include "ffta.h"

typedef struct {
    u8 unknown_00[0x24];
    s16 x;
    s16 y;
    u8 unknown_28[4];
    u16 flags;
    u8 unknown_2e[0x1ea];
    u8 adjust_x_enabled;
    u8 unknown_219[3];
    u8 adjust_y_enabled;
    u8 unknown_21d[7];
    u16 adjust_x;
    u16 adjust_y;
    u8 unknown_228[10];
    s16 reference_x;
    s16 reference_y;
} ScrollState08019C74;

extern ScrollState08019C74 gMapView;
extern void SetBackgroundScrollX(s16 coordinate, u8 layer);
extern void SetBackgroundScrollY(s16 coordinate, u8 layer);

static inline s32 adjusted_coordinate(const u16 *adjustment, s16 coordinate)
{
    return coordinate + *adjustment;
}

/* Target: complete [0x08019C74, 0x08019D18), 164 bytes, 71 instructions. */
/* Complete [0x08019C74, 0x08019D18): 164 bytes, 71 instructions. */
void ApplyRangeScroll(void)
{
    u16 x = (u16)(gMapView.x - gMapView.reference_x);
    u16 y = (u16)(gMapView.y - gMapView.reference_y);

    if (gMapView.flags & 0x400) {
        if (gMapView.adjust_x_enabled)
            x = adjusted_coordinate(&gMapView.adjust_x, x);
        if (gMapView.adjust_y_enabled)
            y = adjusted_coordinate(&gMapView.adjust_y, y);
    }
    SetBackgroundScrollX(x, 1);
    SetBackgroundScrollY(y, 1);
    SetBackgroundScrollX(x, 0);
    SetBackgroundScrollY(y, 0);
}
