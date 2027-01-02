/* Imported from https://github.com/shubshub/fftadecomp; commit e1149cf7e771448e8d531abeded13923916237fc; src/0801CC7C.c; SHA256 f2aca5128b080d40e2f561709caa36de3e2f91b87c34d40928d1e21a75b4add9; upstream contributors; original notices retained; no additional license grant inferred. */
/* 0x0801CC7C IsMapCell */
#include "map/map.h"

u8 IsMapCell(u8 column, u8 row)
{
    u8 columns;
    u8 rows;
    u8 first_column;
    u8 first_row;
    const MapCell *cell;

    GetMapBounds(&columns, &rows, &first_column, &first_row);
    if (column < first_column)
        return 0;
    if (row < first_row)
        return 0;
    if (column >= first_column + columns)
        return 0;
    if (row >= first_row + rows)
        return 0;
    cell = gMapGrid.cells + row * gMapGrid.width;
    cell += column;
    return cell->height != 0;
}
