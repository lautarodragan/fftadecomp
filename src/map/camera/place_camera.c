/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ece7856b4816550174d46a7e6e9b246a5a70a54c
 * Original file: src/0801E0DC.c
 * Original SHA-256: 0c98990311a641c10c13b06048e465b78f3b7335ed7ddf4ca7999abd3536fbbf
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred. Local verification recorded in data/upstream-imports.json.
 */
#include "abi/interfaces/08001fec_bindings.h"

typedef struct {
    u8 first_layer;
    u8 second_layer;
    u8 unknown_02[10];
    u16 origin_x;
    u16 origin_y;
    u8 unknown_10[0x14];
    u16 target_x;
    u16 target_y;
    u16 shift_x;
    u16 shift_y;
} ScrollState;

extern ScrollState gMapView;
extern void SetBackgroundScrollX(s16 coordinate, u8 layer);
extern void SetBackgroundScrollY(s16 coordinate, u8 layer);
extern void RequestMapRedraw(void);

/* 0801E0DC..0801E144: 104 bytes, 45 instructions. */
void PlaceCamera(u16 x, u16 y)
{
    gMapView.target_x = x;
    gMapView.target_y = y;
    gMapView.shift_x = (x - gMapView.origin_x) & ~7;
    gMapView.shift_y = (y - gMapView.origin_y) & ~7;
    x -= gMapView.shift_x;
    y -= gMapView.shift_y;

    SetBackgroundScrollX(x, gMapView.first_layer);
    SetBackgroundScrollY(y, gMapView.first_layer);
    SetBackgroundScrollX(x, gMapView.second_layer);
    SetBackgroundScrollY(y, gMapView.second_layer);
    RequestMapRedraw();
}
