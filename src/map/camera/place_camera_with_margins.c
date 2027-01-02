/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/0801E144.c
 * Original SHA-256: 088a8902eb9064f9c0a8478eedcb6fa20caa89b4ef84ab49b959ca4ab7f952f2
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
/* 0x0801E144 PlaceCameraWithMargins */
#include "map/map.h"

extern void SetBackgroundScrollX(s16 x, u8 background);
extern void SetBackgroundScrollY(s16 y, u8 background);

void PlaceCameraWithMargins(u16 x, u16 y, s16 margin_x, s16 margin_y)
{
    s32 left;
    s32 top;

    gMapView.camera_x = x;
    gMapView.camera_y = y;
    left = (s16)x - margin_x;
    gMapView.origin_x = left & ~7;
    top = (s16)y - margin_y;
    gMapView.origin_y = top & ~7;
    x -= gMapView.origin_x;
    y -= gMapView.origin_y;
    SetBackgroundScrollX(x, gMapView.front_background);
    SetBackgroundScrollY(y, gMapView.front_background);
    SetBackgroundScrollX(x, gMapView.back_background);
    SetBackgroundScrollY(y, gMapView.back_background);
    RequestMapRedraw();
}
