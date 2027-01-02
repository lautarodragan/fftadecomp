/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/0801B6C8.c
 * Original SHA-256: 8b7132625ce7264d26d6dc8db90a40e83088b82fc01dd7e4c6115db9e18ca633
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
/* 0x0801B6C8 ClearMapTilemap */
#include "map/map.h"

extern void CpuSet(const void *source, void *destination, u32 control);

enum { CPU_SET_FILL = 0x01000000 };

static inline void Fill(const u16 *value, void *destination, u32 bytes)
{
    CpuSet(value, destination, CPU_SET_FILL | (bytes / 2));
}

void ClearMapTilemap(void)
{
    u16 fill[4];
    u16 *first;
    u16 *second;
    u16 *third;
    u16 *fourth;

    first = &fill[0];
    *first = gMapView.empty_tile;
    Fill(first, GetMapTilemap(0), 0x2000);
    second = &fill[1];
    *second = gMapView.empty_tile;
    Fill(second, GetMapTilemap(1), 0x2000);
    third = &fill[2];
    *third = 0;
    Fill(third, GetFrontCells(0), 0x1000);
    fourth = &fill[3];
    *fourth = 0;
    Fill(fourth, GetFrontCells(1), 0x1000);
}
