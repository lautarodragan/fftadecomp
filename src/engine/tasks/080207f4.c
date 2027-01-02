#include "ffta/types.h"

enum {
    MAP_TILEMAP_SOURCE_ROW_BYTES = 128,
    MAP_TILEMAP_SCREEN_ROW_BYTES = 64,
    MAP_TILEMAP_WIDE_SCREEN_COLUMNS = 64,
    MAP_TILEMAP_SCREEN_BLOCK_COLUMNS = 32,
    MAP_TILEMAP_SCREEN_BLOCK_LAST_COLUMN = 31,
    MAP_TILEMAP_SECOND_SCREEN_BLOCK_BYTES = 0x800,
    MAP_TILEMAP_DMA_ENABLE = 0x80000000u,
};

typedef struct MapTilemapCopyRequest {
    u8 map_bank;
    u8 tile_width;
    u8 tile_height;
    u8 source_tile_x;
    u8 source_tile_y;
} MapTilemapCopyRequest;

typedef struct MapTilemapRegion {
    u8 source_x;
    u8 source_y;
    u8 destination_x;
    u8 destination_y;
    u8 width;
    u8 height;
} MapTilemapRegion;

typedef struct MapTilemapDmaRegisterView {
    const void *source;
    void *destination;
    u32 control;
} MapTilemapDmaRegisterView;

extern void GetMapTilemapOrigin(s16 *x, s16 *y);
extern unsigned int GetMapTilemapWidth(void);
extern u16 GetMapTilemapHeight(void);
extern u16 *GetMapTilemap(u8 map_bank);
extern u16 *GetMapTilemapVram(u8 map_bank);

static inline void CopyRegionRows(const u16 *source, u16 *destination, u16 width, u16 height)
{
    u16 row;

    for (row = 0; row < height; row++) {
        volatile MapTilemapDmaRegisterView *dma = (volatile MapTilemapDmaRegisterView *)0x040000b0;
        dma->source = source;
        dma->destination = destination;
        dma->control = MAP_TILEMAP_DMA_ENABLE | width;
        (void)dma->control;
        while (dma->control & MAP_TILEMAP_DMA_ENABLE) {
        }
        source += 64;
        destination += 32;
    }
}

static inline void CopySecondRegionRows(const u16 *source, u16 *destination, u16 width, u16 height)
{
    u16 row = 0;
    volatile MapTilemapDmaRegisterView *dma;
    u32 enable, control;

    if (row >= height)
        return;
    dma = (volatile MapTilemapDmaRegisterView *)0x040000b0;
    enable = MAP_TILEMAP_DMA_ENABLE;
    control = enable | width;
next_row:
    dma->source = source;
    dma->destination = destination;
    dma->control = control;
    (void)dma->control;
    if (dma->control & enable) {
        u32 busy = MAP_TILEMAP_DMA_ENABLE;
wait:
        if (dma->control & busy)
            goto wait;
    }
    source += 64;
    destination += 32;
    {
        s16 next = row + 1;

        row = next;
    }
    if (row < height)
        goto next_row;
}

void CopyVisibleMapTilemapRectangleDma0(const MapTilemapCopyRequest *request) __asm__("TaskConstructor45_000207F4");

void CopyVisibleMapTilemapRectangleDma0(const MapTilemapCopyRequest *request)
{
    MapTilemapRegion regions[2];
    u8 enabled[2];
    s16 scroll_x;
    s16 scroll_y;
    u16 right, screen_width, screen_height, left, top, bottom;
    u32 edge;
    u16 *source;
    u16 *destination;

    regions[0].source_x = request->source_tile_x;
    regions[0].source_y = request->source_tile_y;
    regions[0].width = request->tile_width;
    regions[0].height = request->tile_height;
    enabled[0] = 0;
    enabled[1] = 0;
    GetMapTilemapOrigin(&scroll_x, &scroll_y);
    screen_width = GetMapTilemapWidth();
    screen_height = GetMapTilemapHeight();
    scroll_x >>= 3;
    scroll_y >>= 3;
    screen_width >>= 3;
    screen_height >>= 3;
    left = request->source_tile_x - scroll_x;
    edge = request->tile_width;
    edge += left;
    edge -= 1;
    right = edge;
    top = request->source_tile_y - scroll_y;
    edge = request->tile_height;
    edge += top;
    edge -= 1;
    bottom = edge;
    regions[0].destination_x = left;
    regions[0].destination_y = top;
    if ((s16)left < 0) {
        regions[0].destination_x = 0;
        regions[0].width += left;
        regions[0].source_x -= left;
    }
    if ((s16)right >= screen_width)
        regions[0].width = screen_width - regions[0].source_x;
    if ((s16)top < 0) {
        regions[0].destination_y = 0;
        regions[0].height += top;
        regions[0].source_y -= top;
    }
    if ((s16)bottom >= screen_height)
        regions[0].height = screen_height - regions[0].source_y;

    if (screen_width == MAP_TILEMAP_WIDE_SCREEN_COLUMNS) {
        regions[1].source_x = regions[0].source_x;
        regions[1].source_y = regions[0].source_y;
        regions[1].destination_x = regions[0].destination_x;
        if (regions[1].destination_x > MAP_TILEMAP_SCREEN_BLOCK_LAST_COLUMN)
            regions[1].destination_x -= MAP_TILEMAP_SCREEN_BLOCK_COLUMNS;
        regions[1].destination_y = regions[0].destination_y;
        regions[1].width = regions[0].width;
        regions[1].height = regions[0].height;
        if ((s16)left <= MAP_TILEMAP_SCREEN_BLOCK_LAST_COLUMN && (s16)right > MAP_TILEMAP_SCREEN_BLOCK_LAST_COLUMN) {
            regions[1].width = right - MAP_TILEMAP_SCREEN_BLOCK_LAST_COLUMN;
            regions[0].width -= regions[1].width;
            regions[1].source_x = regions[0].source_x + regions[0].width;
            regions[1].destination_x = regions[0].destination_x + regions[0].width;
            enabled[0] = 1;
            enabled[1] = 1;
        } else if ((s16)left > MAP_TILEMAP_SCREEN_BLOCK_LAST_COLUMN) {
            enabled[1] = 1;
        } else {
            enabled[0] = 1;
        }
    } else {
        enabled[0] = 1;
    }
    source = GetMapTilemap(request->map_bank);
    destination = GetMapTilemapVram(request->map_bank);
    if (enabled[0]) {
        const u16 *from = (const u16 *)(regions[0].source_y * 128 + (u32)source);
        u32 from_column = regions[0].source_x * 2;
        u16 *to = (u16 *)(regions[0].destination_y * 64 + (u32)destination);
        u32 to_column = regions[0].destination_x * 2;
        u16 width = regions[0].width;

        from = (const u16 *)((u32)from + from_column);
        to = (u16 *)((u32)to + to_column);
        CopyRegionRows(from, to, width, regions[0].height);
    }
    if (enabled[1]) {
        const u16 *from = (const u16 *)(regions[1].source_y * 128 + (u32)source);
        u32 from_column = regions[1].source_x * 2;
        u16 *to = (u16 *)(regions[1].destination_y * 64 + (u32)destination) + regions[1].destination_x;
        u16 width = regions[1].width;

        from = (const u16 *)((u32)from + from_column);
        to += 0x400;
        CopySecondRegionRows(from, to, width, regions[1].height);
    }
}
