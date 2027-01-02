/* 0x0801CDA4 GetMapCenter */
#include "map/map.h"

static inline void ReadBounds(u8 *columns, u8 *rows, u8 *first_column, u8 *first_row)
{
    const MapGrid *grid = &gMapGrid;

    *columns = grid->columns;
    *rows = grid->rows;
    *first_column = grid->first_column;
    *first_row = grid->first_row;
}

static inline void ReadHeights(u8 *highest, u8 *lowest)
{
    const MapGrid *grid = &gMapGrid;

    *highest = grid->highest;
    *lowest = grid->lowest;
}

void GetMapCenter(s16 *x, s16 *y, s16 *z)
{
    u8 columns, rows, first_column, first_row, highest, lowest;
    int center_x;

    ReadBounds(&columns, &rows, &first_column, &first_row);
    ReadHeights(&highest, &lowest);
    center_x = (columns << 5) + 16;
    center_x >>= 1;
    *y = (highest - lowest) << 3;
    *z = ((rows << 5) + 16) >> 1;
    center_x += 16;
    center_x += first_column << 5;
    *x = center_x;
    *y = (u16)*y + (lowest << 4);
    *z = (u16)*z + 16 + (first_row << 5);
}
