/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/0801CAB8.c
 * Original SHA-256: b3009cbf535da1ee3fb405fef3ab35415cf1fb206e752e93995cd9a23bc5bbfe
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
/* 0x0801CAB8 ColumnAndRowToWorld */
#include "map/map.h"

typedef struct {
    s8 column;
    s8 row;
} CellPoint;

typedef struct {
    s16 x;
    s16 z;
} WorldPoint;

static inline void ToWorld(s16 column, s16 height, s16 row, s16 *x, s16 *y, s16 *z)
{
    *x = column * CELL_UNITS + CELL_UNITS / 2;
    *y = height * HEIGHT_UNITS;
    *z = row * CELL_UNITS + CELL_UNITS / 2;
}

void ColumnAndRowToWorld(const CellPoint *cell, WorldPoint *point)
{
    s16 y;

    ToWorld(cell->column, 0, cell->row, &point->x, &y, &point->z);
}
