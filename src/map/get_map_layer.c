/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/0801E1B8.c
 * Original SHA-256: 948075de6cde183c0b981de4b15f951d25a4149b18636f81d82c89658d53e1f1
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
#include "abi/upstream/shubshub/ffta.h"

typedef struct {
    u8 first_layer;
    u8 second_layer;
    u8 first_mode;
    u8 second_mode;
    u8 format;
    u8 unknown_05[0x0b];
    const void *resource;
    u16 *first_tilemap;
    u16 *second_tilemap;
    u8 unknown_1c[8];
    u16 target_x;
    u16 target_y;
    u16 shift_x;
    u16 shift_y;
} ScrollState0801E1B8;

typedef struct {
    u8 layer;
    u8 format;
    u8 mode;
    u8 unknown_03;
    u16 x;
    u16 y;
    const void *resource;
    u16 *tilemap;
} ScrollDescriptor0801E1B8;

extern ScrollState0801E1B8 gMapView;

void GetMapLayer(u8 layer, ScrollDescriptor0801E1B8 *output)
{
    if (layer == 0) {
        output->layer = gMapView.first_layer;
        output->mode = gMapView.first_mode;
        output->tilemap = gMapView.first_tilemap;
    } else {
        output->layer = gMapView.second_layer;
        output->mode = gMapView.second_mode;
        output->tilemap = gMapView.second_tilemap;
    }
    output->format = gMapView.format;
    output->resource = gMapView.resource;
    output->x = gMapView.target_x - gMapView.shift_x;
    output->y = gMapView.target_y - gMapView.shift_y;
}
