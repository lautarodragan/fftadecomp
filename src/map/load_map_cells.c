/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ece7856b4816550174d46a7e6e9b246a5a70a54c
 * Original file: src/08019D18.c
 * Original SHA-256: e7c6235b074de9983b4ceded619e88f406eb38c1b898a5d55a6363b1a9b68305
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred. Local verification recorded in data/upstream-imports.json.
 */
/* 0x08019D18 LoadMapCells */
#include "map/map.h"

extern void ClearMapTilemap(void);
extern void StartLoadingTerrain(const void *source) __asm__("func_08020484");
extern void StartLoadingFrontCells(const void *source) __asm__("func_08020478");
extern void StartLoadingTilemap(const void *source) __asm__("func_0802046C");
extern MapCell gMapCells[];

/* x and y: place of the corner of cell 0, 0 on the map, in tiles. */
void LoadMapCells(const void *terrain, const void *tilemap, const void *front_cells, u8 x, u8 y)
{
    u8 last_column = 0;
    u8 highest = 0;
    u8 last_row = 0;
    u8 first_column = 32;
    u8 lowest = 32;
    u8 first_row = 32;
    s16 row;
    s16 column;
    u32 used;
    MapCell *cell;
    MapView *view;

    ClearMapTilemap();
    StartLoadingTerrain(terrain);
    StartLoadingFrontCells(front_cells);
    StartLoadingTilemap(tilemap);
    gMapGrid.cells = gMapCells;
    gMapGrid.width = MAP_CELLS;
    gMapGrid.depth = MAP_CELLS;

    for (row = 0; row < gMapGrid.depth; row++) {
        used = 0;
        for (column = 0; column < gMapGrid.width; column++) {
            cell = gMapGrid.cells + gMapGrid.width * row + column;
            if (cell->height != 0) {
                used = 1;
                if (column > last_column)
                    last_column = column;
                if (column < first_column)
                    first_column = column;
                if (cell->height > highest)
                    highest = cell->height;
                if (cell->height < lowest)
                    lowest = cell->height;
            }
        }
        if (used) {
            if (row > last_row)
                last_row = row;
            if (row < first_row)
                first_row = row;
        }
    }
    gMapGrid.columns = last_column - first_column + 1;
    gMapGrid.highest = highest;
    gMapGrid.rows = last_row - first_row + 1;
    gMapGrid.first_column = first_column;
    gMapGrid.lowest = lowest;
    gMapGrid.first_row = first_row;

    view = &gMapView;
    view->scene_x = x * 8;
    view->scene_y = y * 8;
    view->origin_x = (view->camera_x - view->margin_x) & ~7;
    view->origin_y = (view->camera_y - view->margin_y) & ~7;
}
