/* 0x0801AD1C GetMapTilemap */
/* 0x0801AD38 GetFrontCells */
#include "map/map.h"

/* Two buffers each: the tilemaps of the front and the back layer with 64 by 64 tiles, and the
 * front cells (see map/front_cells.h); the second one of these is only cleared. */
#define TILEMAPS 0x020091A0
#define FRONT_CELLS 0x0200D1A0
#define TILEMAP_BYTES 0x2000
#define FRONT_CELL_BYTES 0x1000

void *GetMapTilemap(u32 back)
{
    u8 second = (u8)back;
    u8 *buffer = (u8 *)TILEMAPS;

    if (second != 0)
        buffer += TILEMAP_BYTES;
    return buffer;
}

void *GetFrontCells(u32 back)
{
    u8 second = (u8)back;
    u8 *buffer = (u8 *)FRONT_CELLS;

    if (second != 0)
        buffer += FRONT_CELL_BYTES;
    return buffer;
}
