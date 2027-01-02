/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/0801D890.c
 * Original SHA-256: c1e9a13811b0f98aebb0127025e49eceda1ed57d2be53cbf54ca55d04ec84d90
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
/* 0x0801D890 GetRangeBackgrounds */
#include "map/map.h"

void GetRangeBackgrounds(u8 *front, u8 *back)
{
    if (gMapView.range.open == 0) {
        *front = 0xFF;
        *back = 0xFF;
    } else {
        *front = 1;
        *back = 0;
    }
}
