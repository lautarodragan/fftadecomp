/* Imported from https://github.com/shubshub/fftadecomp, commit ce9961e68f9b1895829cf0e982d911f5959c1cd2; src/0801AF08.c; SHA256 f45ad6e89378db52e4134a4237ca5cfa675031bdb02bfb8528575cc2b94cb089; original notices retained. Local adaptation: hex dump removed from a comment. */
/* 0x0801AF08 DrawMapTilemap */
#include "map/map.h"

enum MapRedrawOutsideEdges {
    OUTSIDE_LEFT = 1,
    OUTSIDE_RIGHT = 2,
    OUTSIDE_TOP = 4,
    OUTSIDE_BOTTOM = 8,
};

typedef struct {
    const void *source;
    void *destination;
    u32 control;
} DmaRegisters;

extern DmaRegisters gDma0 __asm__("data_040000B0");
extern void CpuSet(const void *source, void *destination, u32 control);

#define DMA0_TRANSFER(source_address, dest, cnt)                                        \
    {                                                                        \
        /* plausible: DMA0 MMIO requires word writes and control readback. */ \
        volatile DmaRegisters *dma = &gDma0;                 \
        dma->source = (source_address);                                                 \
        dma->destination = (dest);                                           \
        dma->control = (cnt);                                                \
        (void)dma->control;                                                  \
    }                                                                        \
    {                                                                        \
        /* plausible: each test reads the current DMA0 enable bit. */        \
        volatile DmaRegisters *dma = &gDma0;                 \
        while (dma->control & 0x80000000)                                    \
            ;                                                                \
    }

static inline void dma_fill16(u16 value, void *destination, u16 size)
{
    u16 fill = value;

    DMA0_TRANSFER(&fill, destination, 0x81000000 | (size / 2));
}

static inline void cpu_fill16(u16 value, void *destination, u16 size)
{
    u16 fill = value;

    CpuSet(&fill, destination, 0x01000000 | (size / 2));
}

static inline void dma_copy_rows(const u16 *source, u8 *destination, u16 row_tile_count, u16 row_count)
{
    u16 i;

    for (i = 0; i < row_count; i++) {
        DMA0_TRANSFER(source, destination, 0x80000000 | row_tile_count);
        source += 64;
        destination += 64;
    }
}

static inline void cpu_copy_rows(const u16 *source, u8 *destination, u16 row_tile_count, u16 row_count)
{
    u16 i;

    for (i = 0; i < row_count; i++) {
        CpuSet(source, destination, row_tile_count);
        source += 64;
        destination += 64;
    }
}

#define COPY_ROWS(source, destination)                      \
    {                                                       \
        if (use_dma)                                        \
            dma_copy_rows(source, destination, columns, rows); \
        else                                                \
            cpu_copy_rows(source, destination, columns, rows); \
    }

#define FILL(destination)                                                       \
    {                                                                           \
        if (use_dma)                                                            \
            dma_fill16(layout->empty_tile, destination, layout->tilemap_bytes);     \
        else                                                                    \
            cpu_fill16(layout->empty_tile, destination, layout->tilemap_bytes);     \
    }

/* The tilemap in VRAM holds 32 or 64 by 32 or 64 tiles around the screen. front and back are
 * the ones of the whole map. */
void DrawMapTilemap(MapTilemapLayout *layout, u8 *front_vram, u8 *back_vram, u16 *front,
                    u16 *back, u8 use_dma)
{
    u16 from_x;
    u16 from_y;
    u8 outside_edges = 0;
    s16 outside_x;
    s16 outside_y;
    u16 columns;
    u16 rows;
    u16 to_x;
    u16 to_y;
    u16 from_index;
    u16 to_offset;

    outside_x = -layout->origin_x;
    if (outside_x > 0)
        outside_edges |= OUTSIDE_LEFT;
    else {
        outside_x = layout->origin_x + (layout->tilemap_width - 0x200);
        if (outside_x > 0)
            outside_edges |= OUTSIDE_RIGHT;
        else
            outside_x = 0;
    }
    outside_y = -layout->origin_y;
    if (outside_y > 0)
        outside_edges |= OUTSIDE_TOP;
    else {
        outside_y = layout->origin_y + (layout->tilemap_height - 0x200);
        if (outside_y > 0)
            outside_edges |= OUTSIDE_BOTTOM;
        else
            outside_y = 0;
    }

    if (outside_edges) {
        if (HasFrontMapLayer())
            FILL(front_vram);
        if (HasBackMapLayer())
            FILL(back_vram);
    }

    if (outside_x > layout->tilemap_width)
        return;
    if (outside_y > layout->tilemap_height)
        return;

    outside_x = outside_x >> 3;
    outside_y = outside_y >> 3;
    columns = 32;
    rows = layout->tilemap_height >> 3;
    from_x = layout->origin_x >> 3;
    from_y = layout->origin_y >> 3;
    to_x = 0;
    to_y = 0;

    if (layout->tilemap_width == 256) {
        if (outside_edges & (OUTSIDE_LEFT | OUTSIDE_RIGHT)) {
            columns -= outside_x;
            if (outside_edges & OUTSIDE_LEFT) {
                from_x = 0;
                to_x = outside_x * 2;
            }
        }
        if (outside_edges & (OUTSIDE_TOP | OUTSIDE_BOTTOM)) {
            rows -= outside_y;
            if (outside_edges & OUTSIDE_TOP) {
                from_y = 0;
                to_y = outside_y;
            }
        }
        from_index = from_x + from_y * 64;
        to_offset = to_x + to_y * 64;
        if (HasFrontMapLayer())
            COPY_ROWS(front + from_index, front_vram + to_offset);
        if (HasBackMapLayer())
            COPY_ROWS(back + from_index, back_vram + to_offset);
    } else {
        rows = 32;
        if (outside_edges & (OUTSIDE_TOP | OUTSIDE_BOTTOM)) {
            rows -= outside_y;
            if (outside_edges & OUTSIDE_TOP) {
                from_y = 0;
                to_y = outside_y;
            }
        }

        columns = 32;
        from_x = layout->origin_x >> 3;
        if (outside_x < 32 || (outside_edges & OUTSIDE_RIGHT)) {
            if (outside_edges & OUTSIDE_LEFT) {
                from_x = 0;
                columns -= outside_x;
                to_x = outside_x;
            } else if (outside_edges & OUTSIDE_RIGHT) {
                if (outside_x > 32)
                    columns -= outside_x - 32;
            }
            from_index = from_x + from_y * 64;
            to_offset = to_y * 64 + to_x * 2;
            if (HasFrontMapLayer())
                COPY_ROWS(front + from_index, front_vram + to_offset);
            if (HasBackMapLayer())
                COPY_ROWS(back + from_index, back_vram + to_offset);
        }

        columns = 32;
        from_x = (layout->origin_x >> 3) + 32;
        to_x = 0;
        if (outside_x < 32 || (outside_edges & OUTSIDE_LEFT)) {
            if (outside_edges & OUTSIDE_RIGHT) {
                columns -= outside_x;
            } else if (outside_edges & OUTSIDE_LEFT) {
                if (outside_x > 32) {
                    from_x = 0;
                    columns -= outside_x - 32;
                    to_x = outside_x - 32;
                } else {
                    from_x = 32 - outside_x;
                }
            }
            from_index = from_x + from_y * 64;
            to_offset = to_y * 64 + to_x * 2 + 0x800;
            if (HasFrontMapLayer())
                COPY_ROWS(front + from_index, front_vram + to_offset);
            if (HasBackMapLayer())
                COPY_ROWS(back + from_index, back_vram + to_offset);
        }
    }
    layout->flags &= ~MAP_REDRAW;
}
