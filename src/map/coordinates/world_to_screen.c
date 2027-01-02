/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/0801C984.c
 * Original SHA-256: 1e2dfdae024d09bb0717cbfd8fc0d755dadc5ab38d19a253d3f30843c0fb5d0c
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
/* 0x0801C984 WorldToScreen */
#include "map/map.h"

void WorldToScreen(s16 x, s16 y, s16 z, s16 *screen_x, s16 *screen_y)
{
    s16 place[3];
    s16 *map_x = &place[0];
    s16 *map_y = &place[1];
    s16 *depth = &place[2];

    const s16 *result;
    s32 left;
    s32 top;
    u16 camera_x;

    *map_x = ((x - z) >> 1) + gMapView.scene_x;
    *map_y = ((x + z) >> 2) - (y >> 1) + gMapView.scene_y;
    *depth = x + z;
    result = place;
    top = *map_y;
    camera_x = gMapView.camera_x;
    left = *result;
    *screen_x = left - camera_x;
    *screen_y = top - (u16)gMapView.camera_y;
}
