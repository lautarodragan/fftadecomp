/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/0801CA48.c
 * Original SHA-256: 397a73f9353f0c4ce31c5d8e4b4e5bb1e208877a6e6897eb15629005d4342403
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
/* 0x0801CA48 WorldPointToColumnAndRow */
#include "map/map.h"

typedef struct {
    s16 x;
    s16 z;
} WorldPoint;

typedef struct {
    u8 column;
    u8 row;
} CellPoint;

static inline void ToCell(s16 x, s16 y, s16 z, s16 *column, s16 *height, s16 *row)
{
    *column = x >> 5;
    *height = y >> 4;
    *row = z >> 5;
}

void WorldPointToColumnAndRow(const WorldPoint *point, CellPoint *cell)
{
    s16 column;
    s16 height;
    s16 row;

    ToCell(point->x, 0, point->z, &column, &height, &row);
    cell->column = column;
    cell->row = row;
}
