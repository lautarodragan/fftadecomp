/* 0x0801CA78 CellToWorld */
#include "map/map.h"

/* The centre of the cell. */
void CellToWorld(s16 column, s16 height, s16 row, s16 *x, s16 *y, s16 *z)
{
    *x = column * CELL_UNITS + CELL_UNITS / 2;
    *y = height * HEIGHT_UNITS;
    *z = row * CELL_UNITS + CELL_UNITS / 2;
}
