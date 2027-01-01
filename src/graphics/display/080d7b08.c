/* RemainingBand43_000D7B08, 0x080D7B08 (2,008 bytes). Plain C.
 *
 * Background task that composes two map layers into 8x8 tiles: phase 0 reads
 * the tile event, 0x100 loads the source tiles in 2 KiB steps, 0x101 clears
 * the destination, 0x102 renders up to eight tiles per call and queues them
 * (RenderMapTile is the 8x8 compositor), 0x103 sends the finished map and
 * 0x104 frees the two banks.
 *
 * Choices the output depends on: `index` is one variable for the map cell and
 * the two scans after the tile (two variables swap r3, r4, r6, r7 and r8 in
 * the whole pixel loop); `bank_tiles` and `low` are variables so that the
 * tile compare stays against 512 and the AND goes into the constant's
 * register; the `+ 0` terms keep three sums in 32 bits, with the running
 * value as the first operand. */
#include "ffta/types.h"
#ifndef NULL
#define NULL ((void *)0)
#endif
struct TaskNode;
typedef struct { u8 flip_x,flip_y,format,transparent; u16 fill_tile,tile_base,tile_limit,pad0A; u8 *tile_dest,*map_dest; u8 x,y,width,height; } TileDescriptor;
typedef struct { u16 phase,unknown; const TileDescriptor *parameters; } TileEvent;
typedef struct { u8 *tile_dest,*map_dest; u16 tile_progress,tile_base,tile_limit,x,y,map_x,map_y; u8 flip_x,flip_y,format,transparent,x_begin,x_end,y_begin,y_end; u16 fill_tile; u16 *progress; u8 tile_scratch[0x800]; u16 map_scratch[0x400]; u8 ring; u8 pad1025[3]; const u8 *tile_source; u16 load_progress; u16 pad102E; u8 *bank0,*bank1; u16 delay; u16 pad103A; } TilePayload;
struct TransferContext;
extern struct TransferContext *RetailCall_080d3af8(void);
extern void RetailCall_08000a98(struct TransferContext*,const void*,void*,u32);
extern void RetailCall_08000adc(struct TransferContext*,const void*,void*,u32);
extern void RetailCall_08000b68(struct TransferContext*,u32,void*,u32);
extern u8 *RetailCall_0800a654(u32);
extern void RetailCall_0800a668(u8*);
extern u8 *RetailCall_08005b28(u32);
extern void RetailCall_08005b40(u8*);
extern const u8 *RetailCall_0801e6a8(void);
extern const u16 *RetailCall_0801ad1c(u32);
extern u32 RetailCall_0801e648(void);
extern u32 RetailCall_0801e658(void);
extern u32 RetailCall_0801e6e4(void);
extern void RetailCall_08141868(const void*,void*,u32);
extern void RetailCall_0814186c(const void*,void*,u32);
extern void RetailCall_0814224c(void*,u32,u32);
typedef void (*TileClearCallback)(void *,u32);
extern TileClearCallback const data_0836D4B8;
extern const u8 data_083954D8[]; extern const u8 data_08395500[];
extern const u8 data_08395528[]; extern const u8 data_0839552A[]; extern const u8 data_0839552C[];
u32 RemainingBand43_000D7B08(struct TaskNode*,TileEvent*,TilePayload*);

typedef char TilePayloadSizeCheck[(sizeof(TilePayload)==0x103C)?1:-1];

static inline void FillHalfwords(u16 value, void *destination, u32 control)
{
    volatile u16 source = value;
    RetailCall_0814186c((const void *)&source, destination, control);
}

/* bank1 holds the source tiles from 0x4000 on. */
static inline u8 *Bank1Window(u8 *bank)
{
    return bank - 0x4000;
}

/* One 4-bit pixel of a map entry. A macro, not an inline: loop.c then hoists
 * the row table's address out of the column loop, as in the original. */
#define READ_TILE_PIXEL(pixel, palette, entry)                          \
    {                                                                   \
        u16 tile = (entry) & 0x3FF;                                     \
        u32 bank_tiles = 0x200;                                         \
        u8 *source;                                                     \
        u32 low;                                                        \
        u8 position;                                                    \
        palette = (entry) >> 12;                                        \
        if (tile >= bank_tiles)                                         \
            source = bank1 + (tile - 0x200) * 32;                       \
        else                                                            \
            source = bank0 + tile * 32;                                 \
        source += data_08395500[row + flip_y * 8] * 4;                  \
        position = data_08395500[flip_x * 8 + column];                  \
        source += position >> 1;                                        \
        pixel = *source;                                                \
        low = 1;                                                        \
        low &= position;                                                \
        if (low)                                                        \
            pixel >>= 4;                                                \
        else                                                            \
            pixel &= 15;                                                \
    }

/* Draws one 8x8 map tile (both layers) into out and returns its palette:
 * the most used one for 4bpp output (255 when the tile is empty), 254 for an
 * 8bpp tile that is entirely transparent. */
static inline u32 RenderMapTile(u16 x, u32 y, u32 format, u32 flip_x, u32 flip_y, u8 *out, u8 *bank0, u8 *bank1, u32 transparent)
{
    u8 palette_counts[17];
    u32 palette_a = 0;
    u32 palette_b = 0;
    u8 *start = out;
    u32 empty;
    const u16 *map_a;
    const u16 *map_b;
    u16 row;
    u16 column;
    u32 palette;
    u16 index;

    data_0836D4B8(palette_counts, sizeof(palette_counts));
    if (format == 0)
        FillHalfwords(0, out, 0x01000010U);
    else
        FillHalfwords((transparent << 8) | transparent, out, 0x01000020U);
    empty = (u16)RetailCall_0801e6e4();
    map_a = RetailCall_0801ad1c(0);
    map_b = RetailCall_0801ad1c(1);
    for (row = 0; row < 8; row++) {
        u32 row_offset = data_083954D8[row + flip_y * 8];
        if ((s32)(y + row_offset) > 63)
            break;
        for (column = 0; column < 8; column++) {
            s32 cell_x = x + data_083954D8[flip_x * 8 + column];
            u32 pixel_a;
            u32 pixel_b;
            u32 color;
            if (cell_x > 63) {
                u8 rest = 7 - column;
                if (format == 0)
                    rest >>= 1;
                rest++;
                out += rest;
                break;
            }
            pixel_a = 0;
            pixel_b = 0;
            index = (y + row_offset) * 64 + cell_x;
            if ((u8)RetailCall_0801e648()) {
                u16 entry = map_a[index];
                if (entry != empty)
                    READ_TILE_PIXEL(pixel_a, palette_a, entry)
            }
            if ((u8)RetailCall_0801e658() && pixel_a == 0) {
                u16 entry = map_b[index];
                if (entry != empty)
                    READ_TILE_PIXEL(pixel_b, palette_b, entry)
            }
            if (pixel_a == 0 && pixel_b == 0) {
                color = 0;
                palette = 16;
            } else if (pixel_a != 0) {
                color = pixel_a;
                palette_counts[palette_a]++;
                palette = palette_a;
            } else {
                color = pixel_b;
                palette_counts[palette_b]++;
                palette = palette_b;
            }
            if (format == 0) {
                if (column & 1) {
                    *out |= color << 4;
                    out++;
                } else {
                    *out = color;
                }
            } else {
                if (color == 0)
                    color = transparent;
                *out = ((palette & 15) << 4) | color;
                out++;
            }
        }
    }
    palette = 255;
    if (format == 0) {
        /* ORIGINAL BUG: the first comparison reads palette_counts[255], past
         * the 17 counters (docs/original-bugs.md). */
        for (index = 0; index < 16; index++) {
            if (palette_counts[index] > palette_counts[palette])
                palette = (u8)index;
        }
    } else {
        for (index = 0; index < 64; index++) {
            if (start[index] != transparent)
                break;
        }
        if (index == 64)
            palette = 254;
    }
    return (u8)palette;
}

u32 RemainingBand43_000D7B08(struct TaskNode *task, TileEvent *event, TilePayload *work)
{
    switch (event->phase) {
    case 0: {
        const TileDescriptor *descriptor = event->parameters;
        volatile u32 source;
        u32 fill;
        u8 x_begin;
        u8 y_begin;
        work->flip_x = descriptor->flip_x;
        work->flip_y = descriptor->flip_y;
        work->format = descriptor->format;
        work->transparent = descriptor->transparent;
        work->fill_tile = descriptor->fill_tile;
        work->tile_base = descriptor->tile_base;
        work->tile_limit = descriptor->tile_limit;
        work->tile_dest = descriptor->tile_dest;
        work->map_dest = descriptor->map_dest;
        x_begin = descriptor->x;
        work->x_begin = x_begin;
        work->x_end = x_begin + descriptor->width;
        y_begin = descriptor->y;
        work->y_begin = y_begin;
        work->y_end = y_begin + descriptor->height;
        fill = descriptor->fill_tile;
        if (work->format == 1)
            fill |= fill << 8;
        source = fill | (fill << 16);
        RetailCall_08141868((const void *)&source, work->map_scratch, 0x01000200U);
        work->bank0 = RetailCall_0800a654(0x4000);
        work->bank1 = RetailCall_08005b28(0x1000);
        work->tile_source = RetailCall_0801e6a8();
        work->x = work->x_begin;
        work->y = work->y_begin;
        break;
    }
    case 1:
        break;
    case 0x100:
        if (work->load_progress > 0x4FFF) {
            event->phase = 0x101;
        } else {
            if (work->load_progress > 0x3FFF)
                RetailCall_08000adc(RetailCall_080d3af8(), work->tile_source + work->load_progress,
                                    Bank1Window(work->bank1) + work->load_progress, 0x200);
            else
                RetailCall_08000adc(RetailCall_080d3af8(), work->tile_source + work->load_progress,
                                    work->bank0 + work->load_progress, 0x200);
            work->load_progress += 0x800;
        }
        break;
    case 0x101:
        if (work->format == 1 && work->transparent != 0) {
            u32 pattern = work->transparent;
            u32 color = pattern;
            pattern |= pattern << 8;
            pattern |= color << 16;
            pattern |= color << 24;
            RetailCall_08000b68(RetailCall_080d3af8(), pattern, work->tile_dest, 16);
            work->tile_progress = 1;
        }
        if (work->progress != NULL)
            *work->progress = 0;
        event->phase++;
        break;
    case 0x102: {
        u32 x;
        u32 y;
        u32 map_x;
        u32 map_y;
        u32 tile_progress;
        u8 *out;
        u32 uploaded;
        u32 interrupted = 0;
        u8 *upload_dest;
        u8 *map_bytes;
        u8 count;
        if (work->delay != 0) {
            work->delay--;
            break;
        }
        data_0836D4B8(work->tile_scratch, 0x800);
        tile_progress = work->tile_progress;
        out = work->tile_scratch + (work->ring << 9);
        map_bytes = (u8 *)work->map_scratch;
        upload_dest = work->tile_dest + (work->tile_progress << data_0839552A[work->format]);
        uploaded = 0;
        count = 0;
        x = 0;
        y = work->y;
        map_x = 0;
        map_y = work->map_y;
        while (y < work->y_end) {
            x = work->x;
            map_x = work->map_x;
            work->x = work->x_begin;
            work->map_x = work->x_begin;
            if (x >= work->x_end) {
                x = work->x_begin;
                map_x = 0;
            }
            while (x < work->x_end) {
                u8 palette = RenderMapTile(x, y, work->format, work->flip_x, work->flip_y, out,
                                            work->bank0, work->bank1, work->transparent);
                if (tile_progress < work->tile_limit) {
                    s32 used = 0;
                    if (work->format == 0) {
                        if (palette == 255) {
                            work->map_scratch[map_y * 32 + map_x] = work->fill_tile;
                        } else {
                            work->map_scratch[map_y * 32 + map_x] = (u16)(tile_progress + work->tile_base + 0) | (palette << 12);
                            used = 1;
                        }
                    } else if (work->transparent != 0 && palette == 254) {
                        map_bytes[map_y * 32 + map_x] = work->tile_base;
                    } else {
                        map_bytes[map_y * 32 + map_x] = work->tile_base + tile_progress;
                        used = 1;
                    }
                    if (used != 0) {
                        out += data_08395528[work->format];
                        tile_progress = (u16)(tile_progress + 1);
                        uploaded = (u8)(uploaded + 1);
                    }
                } else if (work->format == 0) {
                    work->map_scratch[map_y * 32 + map_x] = work->fill_tile;
                } else {
                    map_bytes[map_y * 32 + map_x] = work->fill_tile;
                }
                count++;
                x = (u16)(x + data_0839552C[work->flip_x] + 0);
                map_x = (u16)(map_x + 1);
                if (count == 8) {
                    interrupted = 1;
                    break;
                }
            }
            if (x >= work->x_end) {
                x = work->x_begin;
                map_x = 0;
                work->map_x = 0;
                y = (u16)(y + data_0839552C[work->flip_y] + 0);
                map_y = (u16)(map_y + 1);
                if (tile_progress < work->tile_limit && work->progress != NULL)
                    ++*work->progress;
            }
            if (interrupted != 0)
                break;
        }
        if (uploaded != 0 && (s32)(tile_progress - 8) < work->tile_limit) {
            RetailCall_08000a98(RetailCall_080d3af8(), work->tile_scratch + (work->ring << 9), upload_dest,
                                (u16)((uploaded << data_0839552A[work->format]) >> 1));
            if (++work->ring > 3)
                work->ring = 0;
            work->delay = 1;
        }
        if (interrupted != 0) {
            work->x = x;
            work->y = y;
            work->map_x = map_x;
            work->map_y = map_y;
            work->tile_progress = tile_progress;
        } else {
            event->phase++;
        }
        break;
    }
    case 0x103:
        RetailCall_08000a98(RetailCall_080d3af8(), work->map_scratch, work->map_dest, 0x400);
        work->delay = 4;
        event->phase++;
        break;
    case 0x104:
        if (--work->delay == 0) {
            RetailCall_0800a668(work->bank0);
            RetailCall_08005b40(work->bank1);
            event->phase = 2;
        }
        break;
    }
    return 0;
}
