/* Imported from https://github.com/shubshub/fftadecomp, commit ce9961e68f9b1895829cf0e982d911f5959c1cd2; src/0801A15C.c; SHA256 d021bfda546c7fc20c043f5c51ea3d17fe2f6c9c6c6f3a6096a103370b845e9b; original notices retained. Local adaptation: hex dump removed from a comment. */
/* 0x0801A15C LoadMapTilesNow */
#include "map/map.h"
#include "map/map_resource.h"

enum {
    MAP_RESOURCE_OFFSET_LZ77 = 0x12,
    MAP_RESOURCE_OFFSET_RAW = 2,
    MAP_RESOURCE_LZ77 = 0x10,
    MAP_TILE_BYTES = 32,
    MAP_PALETTE_BANK_BYTES = 32,
    MAP_EMPTY_TILE_FILL_BYTES = 0x4FE0,
};

typedef struct __attribute__((packed)) {
    u8 type;
    u32 bytes_or_offset : 24;
} MapResourceHeader;

typedef struct __attribute__((packed)) {
    u16 byte_count;
} MapAnimationHeader;

extern u16 gPaletteBuffer[];
extern void (*const gCopyBytes)(void *destination, const void *source, u32 length);

extern u16 GetEmptyMapTile(void);
extern void GetMapPaletteRange(u8 *first, u8 *second);
extern void LoadMapPalette(void);
extern void CpuFastSet(const void *source, void *destination, u32 control);
extern void LZ77UnCompVram(const void *source, void *destination);
extern void LZ77UnCompWram(const void *source, void *destination);

#define CpuFastFill(value, dest, size)                                    \
{                                                                         \
    volatile u32 tmp = (volatile u32)(value);                             \
    CpuFastSet((void *)&tmp, (dest),                                   \
        0x01000000 | ((size) / (32 / 8) & 0x1FFFFF));                     \
}

#define CpuFastCopy(src, dest, size)                                      \
    CpuFastSet((src), (dest), ((size) / (32 / 8) & 0x1FFFFF))

void LoadMapTilesNow(void)
{
    u32 tile_vram;
    u32 second;
    u32 third;
    const MapResourceHeader *header;
    const MapResourceHeader *payload;
    s32 tile_bytes;
    u16 vram_offset;
    u8 type;

    GetMapVram(&tile_vram, &second, &third);
    /* Its result, the map's fill tile, is dropped (bl at 0x0801A16A):
     * UpdateMap clears that tile's 32 bytes, first + (tile & 0x3FF) * 32,
     * where the second fill below clears the 32 bytes at first. */
    GetEmptyMapTile();
    if (gMapGrid.map == MAP_NONE) {
        /* The 0x13F8 words UpdateMap clears with QueueDmaFill32. */
        CpuFastFill(0, (void *)tile_vram, MAP_EMPTY_TILE_FILL_BYTES);
        LoadMapPalette();
    } else {
        header = (const MapResourceHeader *)
            ((const u8 *)gMapResources
             + gMapResources[gMapGrid.map].tiles);
        payload = header + 1;
        tile_bytes = header->bytes_or_offset;
        vram_offset = header->bytes_or_offset;
        type = header->type;
        if (type == MAP_RESOURCE_OFFSET_LZ77)
            LZ77UnCompVram(payload, (void *)(tile_vram + vram_offset));
        else if (type == MAP_RESOURCE_OFFSET_RAW)
            CpuFastCopy(payload + 1, (void *)(tile_vram + vram_offset), payload->bytes_or_offset);
        else if (type == MAP_RESOURCE_LZ77)
            LZ77UnCompVram(header, (void *)tile_vram);
        else
            CpuFastCopy(payload, (void *)tile_vram, tile_bytes);
        CpuFastFill(0, (void *)tile_vram, MAP_TILE_BYTES);

        {
            u16 saved = gPaletteBuffer[0];
            u8 first_palette_bank;
            u8 palette_bank_count;
            u8 *destination;

            GetMapPaletteRange(&first_palette_bank, &palette_bank_count);
            destination = (u8 *)gPaletteBuffer + first_palette_bank * MAP_PALETTE_BANK_BYTES;
            header = (const MapResourceHeader *)
                ((const u8 *)gMapResources
                 + gMapResources[gMapGrid.map].palette);
            payload = header + 1;
            if (header->type == MAP_RESOURCE_LZ77)
                LZ77UnCompWram(header, destination);
            else
                gCopyBytes(destination, payload, header->bytes_or_offset);
            gPaletteBuffer[0] = saved;
        }

        if (gMapResources[gMapGrid.map].first_animation_script != 0) {
            const u8 *base = (const u8 *)gMapResources;
            const MapResource *record = &gMapResources[gMapGrid.map];
            const MapAnimationHeader *animation =
                (const MapAnimationHeader *)(base + record->first_animation_script);
            const u8 *source = base + record->first_animation_tiles;
            void *destination = (void *)record->first_animation_vram;

            CpuFastCopy(source, destination, animation->byte_count);
        }
    }
}
