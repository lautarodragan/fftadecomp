/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ece7856b4816550174d46a7e6e9b246a5a70a54c
 * Original file: src/0801E620.c
 * Original SHA-256: fed2ff0f805612d133815b82176d751d83c3df8075c003c6f7a252eb3ce74cd5
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred. Local verification recorded in data/upstream-imports.json.
 */
/* 0x0801E620 GetMapPriorities */
#include "map/map.h"

void GetMapPriorities(u8 *front, u8 *back)
{
    MapView *view = &gMapView;

    *front = view->front_priority;
    *back = view->back_priority;
}
