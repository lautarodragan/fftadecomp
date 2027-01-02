/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ee15e50544c499f1d3c7656af3908184ba3c83e1
 * Original file: src/0801CA98.c
 * Original SHA-256: 5ad30e7664b90a01ba16b48505dce3dd03f94318207e61849cda8fb855ad8b55
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 * Adaptation: include paths pinned under include/abi/upstream/shubshub/pin-ee15e505.
 */
/* 0x0801CA98 CellPointToWorld */
#include "map/map.h"

typedef struct {
    s8 column;
    s8 height;
    s8 row;
} CellPoint;

typedef struct {
    s16 x;
    s16 y;
    s16 z;
} WorldPoint;

static inline void ToWorld(s16 column, s16 height, s16 row, s16 *x, s16 *y, s16 *z)
{
    *x = column * CELL_UNITS + CELL_UNITS / 2;
    *y = height * HEIGHT_UNITS;
    *z = row * CELL_UNITS + CELL_UNITS / 2;
}

void CellPointToWorld(const CellPoint *cell, WorldPoint *point)
{
    ToWorld(cell->column, cell->height, cell->row, &point->x, &point->y, &point->z);
}
