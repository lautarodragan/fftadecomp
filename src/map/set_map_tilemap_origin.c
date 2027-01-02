/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/0801E58C.c
 * Original SHA-256: b83e71202ea73a8631fdeb75937f0d16ee32391d7e8419455aa3c79ce66e4865
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
/* 0x0801E58C SetMapTilemapOrigin */
#include "map/map.h"

extern void SetBackgroundScrollX(s16 x, u8 background);
extern void SetBackgroundScrollY(s16 y, u8 background);

/* x and y in tiles. */
void SetMapTilemapOrigin(s16 x, s16 y)
{
    u16 scroll_x;
    u16 scroll_y;

    gMapView.origin_x = x * 8;
    gMapView.origin_y = y * 8;
    scroll_x = gMapView.camera_x - gMapView.origin_x;
    scroll_y = gMapView.camera_y - gMapView.origin_y;
    SetBackgroundScrollX(scroll_x, gMapView.front_background);
    SetBackgroundScrollY(scroll_y, gMapView.front_background);
    SetBackgroundScrollX(scroll_x, gMapView.back_background);
    SetBackgroundScrollY(scroll_y, gMapView.back_background);
    RequestMapRedraw();
}
