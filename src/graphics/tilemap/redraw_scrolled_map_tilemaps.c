#include "abi/upstream/shubshub/headers-abf21d825bd8/ffta.h" /* Imported from https://github.com/shubshub/fftadecomp, commit ce9961e68f9b1895829cf0e982d911f5959c1cd2; src/0801AF08.c; SHA256 f45ad6e89378db52e4134a4237ca5cfa675031bdb02bfb8528575cc2b94cb089; original notices retained. Local adaptation: hex dump removed from a comment. */

/* func_0801AF08 - complete [0x0801AF08, 0x0801B5D4): 1740 bytes, 826 instructions.
 *
 * Redraws the two BG tile maps for the scroll position in the state.  When
 * the view runs past an edge of the map (bit 0 left, 1 right, 2 top,
 * 3 bottom), both screen blocks are first filled with the fill tile.  The
 * visible window of each 64-tile-wide map buffer is then copied to its
 * screen block a row at a time, by DMA0 or by BIOS CpuSet as use_dma says,
 * for each layer that func_0801E648 / func_0801E658 report enabled.  A map
 * 256 pixels wide is one copy; a wider one is two, the columns from 32 on
 * going to the second screen block, 0x800 bytes further on.  Bit 0 of the
 * state flags is cleared at the end.
 */

enum MapRedrawOutsideEdges {
    MAP_REDRAW_OUTSIDE_LEFT = 1,
    MAP_REDRAW_OUTSIDE_RIGHT = 2,
    MAP_REDRAW_OUTSIDE_TOP = 4,
    MAP_REDRAW_OUTSIDE_BOTTOM = 8,
};

typedef struct {
    u8 unknown_00[6];
    u16 screen_block_byte_count;
    u16 map_width;
    u16 map_height;
    u8 unknown_0C[0x12];
    u16 fill_tile;
    u8 unknown_20[8];
    s16 scroll_x;
    s16 scroll_y;
    u16 flags;
} MapTilemapRedrawStateView;

typedef struct {
    const void *source;
    void *destination;
    u32 control;
} MapDma0RegisterView;

extern MapDma0RegisterView MapDma0Registers __asm__("data_040000B0");
extern u8 func_0801E648(void);
extern u8 func_0801E658(void);
extern void BiosCpuSet(const void *source, void *destination, u32 control) __asm__("func_0814186C");

/* One DMA0 transfer and its completion wait, the register sequence of
 * src/080012BC.c's DMA0_COPY32; the ROM has it eight times (0x0801AFCC,
 * 0x0801B02C and the six row loops). */
#define DMA0_TRANSFER(source_address, dest, cnt)                                        \
    {                                                                        \
        /* plausible: DMA0 MMIO requires word writes and control readback. */ \
        volatile MapDma0RegisterView *dma = &MapDma0Registers;                 \
        dma->source = (source_address);                                                 \
        dma->destination = (dest);                                           \
        dma->control = (cnt);                                                \
        (void)dma->control;                                                  \
    }                                                                        \
    {                                                                        \
        /* plausible: each test reads the current DMA0 enable bit. */        \
        volatile MapDma0RegisterView *dma = &MapDma0Registers;                 \
        while (dma->control & 0x80000000)                                    \
            ;                                                                \
    }

/* Fills size bytes with one tile number.  The fill helpers are inline
 * functions: each call loads both arguments, the tile and the size, before
 * the tile is stored to the stack (0x0801AFC4-0x0801AFCA, 0x0801AFFA-0x0801B000
 * and the two calls for the second layer). */
static inline void dma_fill16(u16 value, void *destination, u16 size)
{
    u16 fill = value;

    DMA0_TRANSFER(&fill, destination, 0x81000000 | (size / 2));
}

static inline void cpu_fill16(u16 value, void *destination, u16 size)
{
    u16 fill = value;

    BiosCpuSet(&fill, destination, 0x01000000 | (size / 2));
}

/* Copies height rows of width tiles from a 64-tile-wide map buffer to a
 * 32-tile-wide screen block, the row loop of src/08020BA0.c's copy_rows.
 * The ROM has six copies of each loop. */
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
        BiosCpuSet(source, destination, row_tile_count);
        source += 64;
        destination += 64;
    }
}

#define COPY_ROWS(source, destination)                      \
    {                                                       \
        if (use_dma)                                        \
            dma_copy_rows(source, destination, copy_columns, copy_rows); \
        else                                                \
            cpu_copy_rows(source, destination, copy_columns, copy_rows); \
    }

#define FILL(destination)                                                       \
    {                                                                           \
        if (use_dma)                                                            \
            dma_fill16(state->fill_tile, destination, state->screen_block_byte_count);     \
        else                                                                    \
            cpu_fill16(state->fill_tile, destination, state->screen_block_byte_count);     \
    }

void RedrawScrolledMapTilemaps(MapTilemapRedrawStateView *state, u8 *first_screen_blocks, u8 *second_screen_blocks, u16 *first_tilemap,
                   u16 *second_tilemap, u8 use_dma) __asm__("func_0801AF08");

void RedrawScrolledMapTilemaps(MapTilemapRedrawStateView *state, u8 *first_screen_blocks, u8 *second_screen_blocks, u16 *first_tilemap,
                   u16 *second_tilemap, u8 use_dma)
{
    u16 source_tile_x;
    u16 source_tile_y;
    u8 outside_edges = 0;
    s16 outside_x;
    s16 outside_y;
    u16 copy_columns;
    u16 copy_rows;
    u16 destination_tile_x;
    u16 destination_tile_y;
    u16 source_tile_offset;
    u16 destination_byte_offset;

    outside_x = -state->scroll_x;
    if (outside_x > 0)
        outside_edges |= MAP_REDRAW_OUTSIDE_LEFT;
    else {
        outside_x = state->scroll_x + (state->map_width - 0x200);
        if (outside_x > 0)
            outside_edges |= MAP_REDRAW_OUTSIDE_RIGHT;
        else
            outside_x = 0;
    }
    outside_y = -state->scroll_y;
    if (outside_y > 0)
        outside_edges |= MAP_REDRAW_OUTSIDE_TOP;
    else {
        outside_y = state->scroll_y + (state->map_height - 0x200);
        if (outside_y > 0)
            outside_edges |= MAP_REDRAW_OUTSIDE_BOTTOM;
        else
            outside_y = 0;
    }

    if (outside_edges) {
        if (func_0801E648())
            FILL(first_screen_blocks);
        if (func_0801E658())
            FILL(second_screen_blocks);
    }

    if (outside_x > state->map_width)
        return;
    if (outside_y > state->map_height)
        return;

    outside_x = outside_x >> 3;
    outside_y = outside_y >> 3;
    copy_columns = 32;
    copy_rows = state->map_height >> 3;
    source_tile_x = state->scroll_x >> 3;
    source_tile_y = state->scroll_y >> 3;
    destination_tile_x = 0;
    destination_tile_y = 0;

    if (state->map_width == 256) {
        if (outside_edges & (MAP_REDRAW_OUTSIDE_LEFT | MAP_REDRAW_OUTSIDE_RIGHT)) {
            copy_columns -= outside_x;
            if (outside_edges & MAP_REDRAW_OUTSIDE_LEFT) {
                source_tile_x = 0;
                destination_tile_x = outside_x * 2;
            }
        }
        if (outside_edges & (MAP_REDRAW_OUTSIDE_TOP | MAP_REDRAW_OUTSIDE_BOTTOM)) {
            copy_rows -= outside_y;
            if (outside_edges & MAP_REDRAW_OUTSIDE_TOP) {
                source_tile_y = 0;
                destination_tile_y = outside_y;
            }
        }
        source_tile_offset = source_tile_x + source_tile_y * 64;
        destination_byte_offset = destination_tile_x + destination_tile_y * 64;
        if (func_0801E648())
            COPY_ROWS(first_tilemap + source_tile_offset, first_screen_blocks + destination_byte_offset);
        if (func_0801E658())
            COPY_ROWS(second_tilemap + source_tile_offset, second_screen_blocks + destination_byte_offset);
    } else {
        copy_rows = 32;
        if (outside_edges & (MAP_REDRAW_OUTSIDE_TOP | MAP_REDRAW_OUTSIDE_BOTTOM)) {
            copy_rows -= outside_y;
            if (outside_edges & MAP_REDRAW_OUTSIDE_TOP) {
                source_tile_y = 0;
                destination_tile_y = outside_y;
            }
        }

        copy_columns = 32;
        source_tile_x = state->scroll_x >> 3;
        if (outside_x < 32 || (outside_edges & MAP_REDRAW_OUTSIDE_RIGHT)) {
            if (outside_edges & MAP_REDRAW_OUTSIDE_LEFT) {
                source_tile_x = 0;
                copy_columns -= outside_x;
                destination_tile_x = outside_x;
            } else if (outside_edges & MAP_REDRAW_OUTSIDE_RIGHT) {
                if (outside_x > 32)
                    copy_columns -= outside_x - 32;
            }
            source_tile_offset = source_tile_x + source_tile_y * 64;
            destination_byte_offset = destination_tile_y * 64 + destination_tile_x * 2;
            if (func_0801E648())
                COPY_ROWS(first_tilemap + source_tile_offset, first_screen_blocks + destination_byte_offset);
            if (func_0801E658())
                COPY_ROWS(second_tilemap + source_tile_offset, second_screen_blocks + destination_byte_offset);
        }

        copy_columns = 32;
        source_tile_x = (state->scroll_x >> 3) + 32;
        destination_tile_x = 0;
        if (outside_x < 32 || (outside_edges & MAP_REDRAW_OUTSIDE_LEFT)) {
            if (outside_edges & MAP_REDRAW_OUTSIDE_RIGHT) {
                copy_columns -= outside_x;
            } else if (outside_edges & MAP_REDRAW_OUTSIDE_LEFT) {
                if (outside_x > 32) {
                    source_tile_x = 0;
                    copy_columns -= outside_x - 32;
                    destination_tile_x = outside_x - 32;
                } else {
                    source_tile_x = 32 - outside_x;
                }
            }
            source_tile_offset = source_tile_x + source_tile_y * 64;
            destination_byte_offset = destination_tile_y * 64 + destination_tile_x * 2 + 0x800;
            if (func_0801E648())
                COPY_ROWS(first_tilemap + source_tile_offset, first_screen_blocks + destination_byte_offset);
            if (func_0801E658())
                COPY_ROWS(second_tilemap + source_tile_offset, second_screen_blocks + destination_byte_offset);
        }
    }
    state->flags &= ~1;
}
