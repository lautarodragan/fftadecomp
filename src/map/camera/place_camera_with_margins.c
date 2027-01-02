/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/0801E144.c
 * Original SHA-256: 088a8902eb9064f9c0a8478eedcb6fa20caa89b4ef84ab49b959ca4ab7f952f2
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
#include "abi/upstream/shubshub/ffta.h"

typedef struct {
    u8 first_layer;
    u8 second_layer;
    u8 unknown_02[0x22];
    s16 target_x;
    s16 target_y;
    s16 shift_x;
    s16 shift_y;
} ViewportState;

extern ViewportState gMapView;
extern void SetBackgroundScrollX(s16 offset, u8 layer);
extern void SetBackgroundScrollY(s16 offset, u8 layer);
extern void RequestMapRedraw(void);

// 0801E144..0801E1B8: 116 bytes, 51 instructions.
void PlaceCameraWithMargins(u16 x, u16 y, s16 inset_x, s16 inset_y)
{
    s32 span_x;
    s32 span_y;

    gMapView.target_x = x;
    gMapView.target_y = y;
    span_x = (s16)x - inset_x;
    gMapView.shift_x = span_x & ~7;
    span_y = (s16)y - inset_y;
    gMapView.shift_y = span_y & ~7;
    x -= gMapView.shift_x;
    y -= gMapView.shift_y;

    SetBackgroundScrollX(x, gMapView.first_layer);
    SetBackgroundScrollY(y, gMapView.first_layer);
    SetBackgroundScrollX(x, gMapView.second_layer);
    SetBackgroundScrollY(y, gMapView.second_layer);
    RequestMapRedraw();
}
