/* Imported from https://github.com/shubshub/fftadecomp, commit f6df61ff17768901c47265fab4b261ca541e802c; src/0801CA10.c; original SHA256 4db7a708f1a82bfb87da142016276ad62ad51dc726c01c24289f32404f0e3533; original notices retained; no additional license grant. */
/* 0x0801CA10 WorldPointToCell */
#include "map/map.h"

typedef struct {
    s16 x;
    s16 y;
    s16 z;
} WorldPoint;

typedef struct {
    u8 column;
    u8 height;
    u8 row;
} CellPoint;

static inline void ToCell(s16 x, s16 y, s16 z, s16 *column, s16 *height, s16 *row)
{
    *column = x >> 5;
    *height = y >> 4;
    *row = z >> 5;
}

void WorldPointToCell(const WorldPoint *point, CellPoint *cell)
{
    s16 column;
    s16 height;
    s16 row;

    ToCell(point->x, point->y, point->z, &column, &height, &row);
    cell->column = column;
    cell->height = height;
    cell->row = row;
}
