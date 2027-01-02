/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/0801CB20.c
 * Original SHA-256: 258406adacee43b02e5ac108ed450e3877239bdff81a7088063aaf381ffde51a
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
#include "abi/upstream/shubshub/ffta.h"

typedef struct {
    u8 unknown_00[0x0A];
    u8 x, y, z;
    u8 width, height, depth;
} MapBox0801CB20;

extern MapBox0801CB20 gMapGrid;
extern void WorldToMap(s16 first, s16 second, s16 third,
                         s16 *first_output, s16 *second_output, s16 *third_output);

/* Complete target [0x0801CB20, 0x0801CBE8): 200 bytes including its literal. */
void GetMapCenterOnMap(s16 *first_output, s16 *second_output, s16 *third_output)
{
    s16 position[3];
    s16 *first = &position[0];
    s16 *second = &position[1];
    s16 *third = &position[2];
    u8 box[6];
    u8 *width = &box[0];
    u8 *depth = &box[1];
    u8 *x = &box[2];
    u8 *z = &box[3];

    *width = gMapGrid.width;
    *depth = gMapGrid.depth;
    *x = gMapGrid.x;
    *z = gMapGrid.z;
    {
    u8 *height = &box[4];
    u8 *y = &box[5];
    *height = gMapGrid.height;
    *y = gMapGrid.y;
    *first = ((*width << 5) + 16) >> 1;
    *second = (*height - *y) << 3;
    *third = ((*depth << 5) + 16) >> 1;
    *first += 16 + (*x << 5);
    *second += *y << 4;
    *third += 16 + (*z << 5);
    WorldToMap(position[0], *second, *third,
                  first_output, second_output, third_output);
    }
}
