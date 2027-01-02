#ifndef FFTA_MAP_FRONT_CELLS_H
#define FFTA_MAP_FRONT_CELLS_H

#include "map/map.h"

/* For every 16 by 8 pixels of the map, the cell that is seen there in front: column, height
 * and row with 5 bits each, or 0. Sprites behind such a cell get a lower priority. */
#define FRONT_CELL_COLUMNS 32
#define FRONT_CELL_ROWS 64
#define FRONT_CELL_COLUMN(cell) ((cell) & 31)
#define FRONT_CELL_HEIGHT(cell) (((cell) & 0x3E0) >> 5)
#define FRONT_CELL_ROW(cell) (((cell) & 0x7C00) >> 10)

/* A cell next to the sprite. */
typedef struct NearCell {
    s16 column;
    s16 height;
    s16 row;
    s16 unknown_06;
} NearCell;

/* The cell of the sprite in [2], and before it the ones towards the back: column - 1,
 * row - 1. */
extern NearCell gCellsBehind[3];
/* column + 1, row + 1, and both. */
extern NearCell gCellsInFront[3];
extern u8 gCornerQuery;         /* the caller is GetCornerPriority */

extern u8 GetMapPriorityAt(s16 x, s16 y, s16 depth, u8 height, u8 width_log2, u8 height_log2);

#endif
