/* 0x0801D624 MarkRangeCell */
#include "map/map.h"

typedef struct {
    s16 x;
    s16 y;
} CornerOffset;

typedef struct {
    CornerOffset corner[4];
} CornerOffsets;

/* In tiles and in pixels: left, top, bottom, right. */
#define gCornerTiles (*(const CornerOffsets *)0x081498F4)
#define gCornerPixels (*(const CornerOffsets *)0x08149904)

extern u8 GetCornerPriority(s16 x, s16 y, s16 depth, u8 height, u8 width_log2, u8 height_log2);
extern u8 GetBackMapPriority(void);
extern void MarkRangeCorners(u8 column, u8 row, u8 tile_x, u8 tile_y, const u8 *layers, u8 kind);

/* kind: 1 or 2, two looks; 0 removes the mark. Needs IsRangeOverlayReady. Each of the four
 * corners goes to the front layer, or to the back one if the map hides it there. */
void MarkRangeCell(u8 column, u8 row, u8 kind)
{
    u8 layers[4];
    CornerOffsets pixels;
    s16 x, y, z;
    s16 map_x, map_y, depth;
    u8 height;
    u8 cell_depth;
    u8 corner;

    pixels = gCornerPixels;
    height = GetCellHeight(column, row);
    CellToWorld(column, height, row, &x, &y, &z);
    WorldToMap(x, y, z, (u16 *)&map_x, (u16 *)&map_y, (u16 *)&depth);
    map_x = (s16)(map_x - 16);
    map_y = (s16)(map_y - 8);
    /* In cells, while GetMapPriorityAt compares it with world units: every cell that is seen
     * there and is higher counts as in front. */
    cell_depth = (u8)(column + row);

    for (corner = 0; corner < 4; corner++) {
        u8 priority;

        depth = cell_depth;
        if (corner == 2) {
            if (row <= 14 && height == GetCellHeight(column, (u8)(row + 1)))
                ++depth;
        } else if (corner == 3) {
            if (column <= 14 && height == GetCellHeight((u8)(column + 1), row))
                ++depth;
        }
        layers[corner] = 0;
        priority = GetCornerPriority((s16)(map_x + pixels.corner[corner].x),
                                     (s16)(map_y + pixels.corner[corner].y), depth, height, 1, 0);
        if (priority == GetBackMapPriority())
            layers[corner] = 1;
    }

    map_x = (s16)(map_x >> 3);
    map_y = (s16)(map_y >> 3);
    {
        CornerOffsets tiles;

        tiles = gCornerTiles;
        for (corner = 0; corner < 4; corner++) {
            if (!layers[corner]) {
                u16 *cells = GetFrontCells(0);

                cells += (map_y + tiles.corner[corner].y) * 32;
                cells += (map_x + tiles.corner[corner].x) >> 1;
                if (*cells == 0)
                    layers[corner] = 1;
            }
        }
    }
    MarkRangeCorners(column, row, (u8)map_x, (u8)map_y, layers, kind);
}
