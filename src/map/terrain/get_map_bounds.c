/* 0x0801CD4C GetMapBounds */
#include "map/map.h"

void GetMapBounds(u8 *columns, u8 *rows, u8 *first_column, u8 *first_row)
{
    volatile MapGrid *grid = &gMapGrid;

    *columns = grid->columns;
    *rows = grid->rows;
    *first_column = grid->first_column;
    *first_row = grid->first_row;
}
