/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ece7856b4816550174d46a7e6e9b246a5a70a54c
 * Original file: src/0801E0DC.c
 * Original SHA-256: 0c98990311a641c10c13b06048e465b78f3b7335ed7ddf4ca7999abd3536fbbf
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred. Local verification recorded in data/upstream-imports.json.
 */
/* 0x0801E0DC PlaceCamera */
#include "map/map.h"

extern void SetBackgroundScrollX(s16 x, u8 background);
extern void SetBackgroundScrollY(s16 y, u8 background);

/* Draws the map again around the new place, unlike SetCamera. */
void PlaceCamera(u16 x, u16 y)
{
    gMapView.camera_x = x;
    gMapView.camera_y = y;
    gMapView.origin_x = (x - gMapView.margin_x) & ~7;
    gMapView.origin_y = (y - gMapView.margin_y) & ~7;
    x -= gMapView.origin_x;
    y -= gMapView.origin_y;
    SetBackgroundScrollX(x, gMapView.front_background);
    SetBackgroundScrollY(y, gMapView.front_background);
    SetBackgroundScrollX(x, gMapView.back_background);
    SetBackgroundScrollY(y, gMapView.back_background);
    RequestMapRedraw();
}
