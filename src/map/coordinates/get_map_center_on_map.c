/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/0801CB20.c
 * Original SHA-256: 258406adacee43b02e5ac108ed450e3877239bdff81a7088063aaf381ffde51a
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
/* 0x0801CB20 GetMapCenterOnMap */
#include "map/map.h"

void GetMapCenterOnMap(u16 *map_x, u16 *map_y, u16 *depth)
{
    s16 center[3];
    s16 *x = &center[0];
    s16 *y = &center[1];
    s16 *z = &center[2];
    u8 bounds[6];
    u8 *columns = &bounds[0];
    u8 *rows = &bounds[1];
    u8 *first_column = &bounds[2];
    u8 *first_row = &bounds[3];

    *columns = gMapGrid.columns;
    *rows = gMapGrid.rows;
    *first_column = gMapGrid.first_column;
    *first_row = gMapGrid.first_row;
    {
        u8 *highest = &bounds[4];
        u8 *lowest = &bounds[5];

        *highest = gMapGrid.highest;
        *lowest = gMapGrid.lowest;
        *x = ((*columns << 5) + 16) >> 1;
        *y = (*highest - *lowest) << 3;
        *z = ((*rows << 5) + 16) >> 1;
        *x += 16 + (*first_column << 5);
        *y += *lowest << 4;
        *z += 16 + (*first_row << 5);
        WorldToMap(center[0], *y, *z, map_x, map_y, depth);
    }
}
