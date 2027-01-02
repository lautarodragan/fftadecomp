/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/0801E710.c
 * Original SHA-256: 0625e3f2cbc1684601a4288eb8076c8eec3500688b7d2a585c7833041e663681
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
/* 0x0801E710 GetMapPriorityAt */
#include "map/front_cells.h"

extern u8 GetFrontMapPriority(void);

/* x, y: pixel of the map at the corner of a part of a sprite, with the size as a power of
 * two in tiles. depth and height: where the sprite stands. */
u8 GetMapPriorityAt(s16 x, s16 y, s16 depth, u8 height, u8 width_log2, u8 height_log2)
{
    u8 priority;
    s16 map_x, map_y, map_depth;
    s16 block_x, block_y;
    s16 first_x, first_y;
    s16 row, column;
    u8 columns, rows;
    u16 (*blocks)[FRONT_CELL_COLUMNS];
    u16 cell;
    u32 cell_column, cell_height, cell_row;
    int i;
    int columns_away, rows_away;
    int signed_x;

    blocks = (u16 (*)[FRONT_CELL_COLUMNS])GetFrontCells(0);
    signed_x = (s16)x;
    first_x = signed_x >> 4;
    first_y = (s16)y >> 3;
    columns = 1 << (width_log2 >> 1);
    if (width_log2 == 0) {
        if ((signed_x & 8) && (signed_x & 7))
            columns++;
    } else if (signed_x & 15) {
        columns++;
    }
    rows = 1 << height_log2;
    if (y & 7)
        rows++;
    priority = GetFrontMapPriority();
    if (!HasFrontMapLayer())
        return priority;

    for (row = 0; row < rows; row++) {
        block_y = first_y + row;
        for (column = 0; column < columns; column++) {
            block_x = first_x + column;
            if ((u16)block_x > FRONT_CELL_COLUMNS - 1 || block_y < 0
                || block_y > FRONT_CELL_ROWS - 1)
                continue;
            cell = blocks[block_y][block_x];
            if (!cell)
                continue;
            cell_column = FRONT_CELL_COLUMN(cell);
            cell_height = FRONT_CELL_HEIGHT(cell);
            cell_row = FRONT_CELL_ROW(cell);
            WorldToMap(cell_column * 32 + 16, cell_height * 16, cell_row * 32 + 16,
                       (u16 *)&map_x, (u16 *)&map_y, (u16 *)&map_depth);
            if (map_depth < (s16)depth || height >= cell_height)
                continue;
            if (gCornerQuery == 0) {
                if (map_depth == (s16)depth) {
                    if (gCellsBehind[2].column != cell_column || gCellsBehind[2].row != cell_row) {
                        for (i = 0; i <= 1; i++) {
                            columns_away = gCellsBehind[i].column - cell_column;
                            if (columns_away < 0)
                                columns_away = -columns_away;
                            rows_away = gCellsBehind[i].row - cell_row;
                            if (rows_away < 0)
                                rows_away = -rows_away;
                            if (columns_away + rows_away <= 1
                                && gCellsBehind[i].height >= gCellsBehind[2].height)
                                return priority;
                        }
                    }
                }
                for (i = 0; i <= 2; i++) {
                    if (gCellsInFront[i].height > gCellsBehind[2].height)
                        goto behind;
                }
                for (i = 0; i <= 1; i++) {
                    if (gCellsBehind[i].column == cell_column && gCellsBehind[i].row == cell_row
                        && gCellsBehind[i].height > gCellsBehind[2].height)
                        return priority;
                }
            }
behind:
            priority++;
            return priority;
        }
    }
    return priority;
}
