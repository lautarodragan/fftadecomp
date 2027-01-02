/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/0801E58C.c
 * Original SHA-256: b83e71202ea73a8631fdeb75937f0d16ee32391d7e8419455aa3c79ce66e4865
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
#include "abi/upstream/shubshub/ffta.h"

typedef struct LayerState {
    u8 first_layer;
    u8 second_layer;
    u8 unknown_02[0x22];
    u16 x;
    u16 y;
    u16 offset_x;
    u16 offset_y;
} LayerState;

extern LayerState gMapView;
extern void SetBackgroundScrollX(s16 coordinate, u8 layer);
extern void SetBackgroundScrollY(s16 coordinate, u8 layer);
extern void RequestMapRedraw(void);

/* 0801E58C..0801E5E0: 84 bytes, 34 instructions. */
void SetMapTilemapOrigin(s16 x, s16 y)
{
    u16 relative_x;
    u16 relative_y;

    gMapView.offset_x = x * 8;
    gMapView.offset_y = y * 8;
    relative_x = gMapView.x - gMapView.offset_x;
    relative_y = gMapView.y - gMapView.offset_y;
    SetBackgroundScrollX(relative_x, gMapView.first_layer);
    SetBackgroundScrollY(relative_y, gMapView.first_layer);
    SetBackgroundScrollX(relative_x, gMapView.second_layer);
    SetBackgroundScrollY(relative_y, gMapView.second_layer);
    RequestMapRedraw();
}
