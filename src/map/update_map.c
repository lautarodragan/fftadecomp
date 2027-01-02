/* Imported from https://github.com/shubshub/fftadecomp, commit ce9961e68f9b1895829cf0e982d911f5959c1cd2; src/0801A518.c; SHA256 98af8630149b6e9eadc45020806af5d331517a612d1f2d6ef1adfe20d6e1a811; original notices retained. Local adaptation: hex dump removed from a comment. */
/* 0x0801A518 UpdateMap */
#include "map/map.h"
#include "map/map_resource.h"

enum {
    MAP_RESOURCE_OFFSET_LZ77 = 0x12,
    MAP_RESOURCE_OFFSET_BYTE_STREAM = 0x22,
    MAP_RESOURCE_OFFSET_RAW = 2,
    MAP_RESOURCE_LZ77 = 0x10,
    MAP_RESOURCE_BYTE_STREAM = 0x20,
};

enum MapLoadingPhase {
    MAP_LOAD_PREPARE = 0,
    MAP_LOAD_DECODE_TILES = 1,
    MAP_LOAD_QUEUE_FIRST_TILE_HALF = 2,
    MAP_LOAD_QUEUE_SECOND_TILE_HALF = 3,
    MAP_LOAD_PALETTE = 4,
    MAP_LOAD_QUEUE_ANIMATION_TILES = 5,
    MAP_LOAD_INITIALIZE_RUNTIME = 6,
    MAP_LOAD_REGISTER_CALLBACK = 7,
    MAP_LOAD_UPDATE_RUNTIME = 8,
    MAP_LOAD_REMOVE_CALLBACK = 9,
    MAP_LOAD_FINISHED = 0xFF,
};

typedef struct __attribute__((packed)) {
    u8 type;
    u32 bytes_or_offset : 24;
} MapResourceHeader;

typedef struct __attribute__((packed)) {
    u16 byte_count;
} MapAnimationHeader;

typedef struct MapDmaRequest {
    u8 status;
    u8 kind;
    u8 unknown_02[2];
    const void *source;
    void *destination;
    u32 control;
    u8 unknown_10[8];
    struct MapDmaRequest *next;
} MapDmaRequest;

extern MapDmaRequest gMapDmaRequests[];
extern u16 gMapCells[];
extern u16 gMapTilemaps[];
extern u16 gPaletteBuffer[];
extern u8 gVBlankRoutine2[];

extern void ResetMapView(void);
extern void QueueDmaFill32(MapDmaRequest *entry, u32 first, u32 second, u16 count);
extern void QueueDmaCopy32(MapDmaRequest *entry, const void *source,
                           void *destination, u16 words);
extern void DecompressLz(void *destination, const void *source);
extern void LZ77UnCompWram(const void *source, void *destination);
extern void CpuSet(const void *source, void *destination, u32 control);
extern u16 GetEmptyMapTile(void);
extern void GetMapPaletteRange(u8 *first, u8 *second);
extern void CopyMapPalette(s16 index, void *destination);
extern void ShowMapLayers(void);
extern void ClearMapTilemap(void);
extern void LoadMapCells(const void *first, const void *second,
                         const void *third, u8 x, u8 y);
extern void RequestMapRedraw(void);
extern void *func_08020DA0(const void *first, u32 parameters, const void *second);
extern void *CreateMapAnimation(u8 index);
extern void func_08020FA4(void *object, u32 value);
extern void func_08020274(u8 count);
extern void RemoveRoutine(void *routines, u8 index);
extern void UpdateMapInVBlank(void);
extern void func_08020F64(void *object);
extern void UpdateCamera(void);
extern void func_08020A68(void);
extern void UpdateMapShake(void);
extern u8 func_08020618(void);
extern void func_08020734(void);
extern void func_08020774(void);
extern void UpdateRangeOverlay(void);

void UpdateMap(u8 index, u8 *state)
{
    /* One fill source for steps 4 and 6: both sites use sp+6
     * (0x0801A870, 0x0801A958). */
    u16 zero;

    switch (*state) {
    case MAP_LOAD_PREPARE:
        ResetMapView();
        gMapView.flags |= MAP_LOADING;
        *state = MAP_LOAD_DECODE_TILES;
        break;
    case MAP_LOAD_DECODE_TILES:
    {
        u32 tile_vram;
        u32 second;
        u32 third;

        GetMapVram(&tile_vram, &second, &third);
        if (gMapGrid.map == MAP_NONE) {
            QueueDmaFill32(&gMapDmaRequests[0], 0, tile_vram, 0x13F8);
        } else {
            const MapResourceHeader *header = (const MapResourceHeader *)
                ((const u8 *)gMapResources
                 + gMapResources[gMapGrid.map].tiles);
            u8 type = header->type;

            if (type == MAP_RESOURCE_OFFSET_LZ77) {
                /* 0x0801A5E4 steps the pointer in place and joins the
                 * type 0x10 call at 0x0801A608. */
                header++;
                LZ77UnCompWram(header, gMapTilemaps);
            } else if (type == MAP_RESOURCE_OFFSET_BYTE_STREAM) {
                DecompressLz(gMapTilemaps, header + 2);
            } else if (type != MAP_RESOURCE_OFFSET_RAW) {
                if (type == MAP_RESOURCE_LZ77) {
                    LZ77UnCompWram(header, gMapTilemaps);
                } else if (type == MAP_RESOURCE_BYTE_STREAM) {
                    DecompressLz(gMapTilemaps, header + 1);
                }
            }
        }
        *state = MAP_LOAD_QUEUE_FIRST_TILE_HALF;
        break;
    }
    case MAP_LOAD_QUEUE_FIRST_TILE_HALF:
    {
        u32 tile_vram;
        u32 second;
        u32 third;

        GetMapVram(&tile_vram, &second, &third);
        if (gMapGrid.map != MAP_NONE) {
            const MapResourceHeader *header = (const MapResourceHeader *)
                ((const u8 *)gMapResources
                 + gMapResources[gMapGrid.map].tiles);
            const MapResourceHeader *inner = header + 1;
            s32 tile_bytes = header->bytes_or_offset;
            u16 vram_offset = header->bytes_or_offset;
            u8 type = header->type;

            /* The ROM keeps both wrapped arms: 0x0801A678 and 0x0801A6A4. */
            if (type == MAP_RESOURCE_OFFSET_LZ77) {
                QueueDmaCopy32(&gMapDmaRequests[0], gMapTilemaps,
                              (void *)(tile_vram + vram_offset), inner->bytes_or_offset >> 3);
            } else if (type == MAP_RESOURCE_OFFSET_BYTE_STREAM) {
                QueueDmaCopy32(&gMapDmaRequests[0], gMapTilemaps,
                              (void *)(tile_vram + vram_offset), inner->bytes_or_offset >> 3);
            } else if (type == MAP_RESOURCE_OFFSET_RAW) {
                QueueDmaCopy32(&gMapDmaRequests[0], inner + 1,
                              (void *)(tile_vram + vram_offset), inner->bytes_or_offset >> 3);
            } else if (type == MAP_RESOURCE_LZ77 || type == MAP_RESOURCE_BYTE_STREAM) {
                QueueDmaCopy32(&gMapDmaRequests[0], gMapTilemaps,
                              (void *)tile_vram, tile_bytes >> 3);
            } else {
                QueueDmaCopy32(&gMapDmaRequests[0], inner,
                              (void *)tile_vram, tile_bytes >> 3);
            }
        }
        *state = MAP_LOAD_QUEUE_SECOND_TILE_HALF;
        break;
    }
    case MAP_LOAD_QUEUE_SECOND_TILE_HALF:
    {
        u32 tile_vram;
        u32 second;
        u32 third;

        GetMapVram(&tile_vram, &second, &third);
        if (gMapGrid.map != MAP_NONE) {
            const MapResourceHeader *header = (const MapResourceHeader *)
                ((const u8 *)gMapResources
                 + gMapResources[gMapGrid.map].tiles);
            const MapResourceHeader *inner = header + 1;
            s32 tile_bytes = header->bytes_or_offset;
            u16 vram_offset = header->bytes_or_offset;
            u8 type = header->type;

            /* The ROM keeps both wrapped arms: 0x0801A76A and 0x0801A7A0. */
            if (type == MAP_RESOURCE_OFFSET_LZ77) {
                QueueDmaCopy32(&gMapDmaRequests[1],
                              (const u8 *)gMapTilemaps + (inner->bytes_or_offset >> 1),
                              (void *)(tile_vram + vram_offset + (inner->bytes_or_offset >> 1)),
                              inner->bytes_or_offset >> 3);
            } else if (type == MAP_RESOURCE_OFFSET_BYTE_STREAM) {
                QueueDmaCopy32(&gMapDmaRequests[1],
                              (const u8 *)gMapTilemaps + (inner->bytes_or_offset >> 1),
                              (void *)(tile_vram + vram_offset + (inner->bytes_or_offset >> 1)),
                              inner->bytes_or_offset >> 3);
            } else if (type == MAP_RESOURCE_OFFSET_RAW) {
                QueueDmaCopy32(&gMapDmaRequests[1],
                              (const u8 *)(inner + 1) + (inner->bytes_or_offset >> 1),
                              (void *)(tile_vram + vram_offset + (inner->bytes_or_offset >> 1)),
                              inner->bytes_or_offset >> 3);
            } else if (type == MAP_RESOURCE_LZ77 || type == MAP_RESOURCE_BYTE_STREAM) {
                QueueDmaCopy32(&gMapDmaRequests[1],
                              (const u8 *)gMapTilemaps + (tile_bytes >> 1),
                              (void *)(tile_vram + (tile_bytes >> 1)), tile_bytes >> 3);
            } else {
                QueueDmaCopy32(&gMapDmaRequests[1],
                              (const u8 *)inner + (tile_bytes >> 1),
                              (void *)(tile_vram + (tile_bytes >> 1)), tile_bytes >> 3);
            }
        }
        *state = MAP_LOAD_PALETTE;
        break;
    }
    case MAP_LOAD_PALETTE:
    {
        u16 tile = GetEmptyMapTile();
        u32 tile_vram;
        u32 second;
        u32 third;

        GetMapVram(&tile_vram, &second, &third);
        QueueDmaFill32(&gMapDmaRequests[2], 0, tile_vram + (tile & 0x3FF) * 32, 8);
        if (gMapGrid.map == MAP_NONE) {
            u8 first_palette_bank;
            u8 palette_bank_count;

            GetMapPaletteRange(&first_palette_bank, &palette_bank_count);
            zero = 0;
            CpuSet(&zero, gPaletteBuffer, 0x01000000 | (palette_bank_count << 4));
        } else {
            u16 saved = gPaletteBuffer[0];
            u8 first_palette_bank;
            u8 palette_bank_count;
            u8 *destination;

            GetMapPaletteRange(&first_palette_bank, &palette_bank_count);
            destination = (u8 *)gPaletteBuffer + first_palette_bank * 32;
            CopyMapPalette(gMapGrid.map, destination);
            gPaletteBuffer[0] = saved;
        }
        *state = MAP_LOAD_QUEUE_ANIMATION_TILES;
        break;
    }
    case MAP_LOAD_QUEUE_ANIMATION_TILES:
        if (gMapGrid.map != MAP_NONE) {
            const u8 *base = (const u8 *)gMapResources;
            const MapResource *record = &gMapResources[gMapGrid.map];

            if (record->first_animation_script != 0) {
                const MapAnimationHeader *header =
                    (const MapAnimationHeader *)(base + record->first_animation_script);
                const u8 *source = base + record->first_animation_tiles;
                void *destination = (void *)record->first_animation_vram;

                QueueDmaCopy32(&gMapDmaRequests[0], source, destination,
                              header->byte_count >> 2);
            }
        }
        ShowMapLayers();
        *state = MAP_LOAD_INITIALIZE_RUNTIME;
        break;
    case MAP_LOAD_INITIALIZE_RUNTIME:
    {
        const MapResource *record = &gMapResources[gMapGrid.map];

        if (gMapGrid.map == MAP_NONE) {
            ClearMapTilemap();
            zero = 0;
            CpuSet(&zero, gMapCells, 0x01000100);
            gMapGrid.cells = (MapCell *)gMapCells;
        } else {
            LoadMapCells((const u8 *)gMapResources + record->terrain,
                          (const u8 *)gMapResources + record->tilemap,
                          (const u8 *)gMapResources + record->front_cells,
                          32, 32);
        }
        RequestMapRedraw();
        if (gMapGrid.map != MAP_NONE) {
            s16 min_x = 63;
            s16 min_y = 63;
            s16 max_x = 0;
            s16 max_y = 0;
            const u8 *base;
            u16 i;

            for (i = 0; i < 0x1000; i++) {
                if (gMapTilemaps[i] != gMapView.empty_tile
                    || (gMapTilemaps + 0x1000)[i] != gMapTilemaps[i]) {
                    s32 x = i & 63;
                    s32 y = i >> 6;

                    if (x < min_x)
                        min_x = x;
                    if (x > max_x)
                        max_x = x;
                    if (y < min_y)
                        min_y = y;
                    if (y > max_y)
                        max_y = y;
                }
            }
            gMapView.left = min_x;
            gMapView.top = min_y;
            gMapView.right = max_x;
            gMapView.bottom = max_y;
            gMapView.first_animation = 0;
            base = (const u8 *)gMapResources;
            record = &gMapResources[gMapGrid.map];
            if (record->first_animation_script != 0) {
                gMapView.first_animation =
                    func_08020DA0(base + record->first_animation_script,
                                  record->first_animation_vram,
                                  base + record->first_animation_tiles);
            }
            for (i = 0; i < 4; i++) {
                gMapView.animations[i] = 0;
                if (gMapResources[gMapGrid.map].animation_scripts[i] != 0) {
                    gMapView.animations[i] = CreateMapAnimation(i);
                    func_08020FA4(gMapView.animations[i], 1);
                }
            }
        }
        *state = MAP_LOAD_REGISTER_CALLBACK;
        break;
    }
    case MAP_LOAD_REGISTER_CALLBACK:
        if (gMapGrid.variant != 0)
            func_08020274(gMapGrid.variant);
        SetRoutine(gVBlankRoutine2, 0, (u32)UpdateMapInVBlank);
        gMapView.flags &= ~MAP_LOADING;
        *state = MAP_LOAD_UPDATE_RUNTIME;
        break;
    case MAP_LOAD_UPDATE_RUNTIME:
        if (gMapView.flags & MAP_RELOAD) {
            u8 i;

            if (gMapView.first_animation != 0)
                func_08020F64(gMapView.first_animation);
            for (i = 0; i < 4; i++) {
                if (gMapView.animations[i] != 0)
                    func_08020F64(gMapView.animations[i]);
            }
            gMapView.flags &= ~MAP_RELOAD;
            *state = MAP_LOAD_PREPARE;
        } else {
            if (!(gMapView.flags & MAP_PAUSED)) {
                UpdateCamera();
                func_08020A68();
                UpdateMapShake();
                if (gMapView.change.active != 0) {
                    if (func_08020618() != 0)
                        gMapView.change.active = 0;
                }
                if (gMapView.tilemap_runs != 0)
                    func_08020734();
                if (gMapView.front_cell_runs != 0)
                    func_08020774();
                if (gMapView.range.open != 0)
                    UpdateRangeOverlay();
            }
            if (gMapView.flags & MAP_CLOSE) {
                gMapView.flags &= ~MAP_CLOSE;
                *state = MAP_LOAD_REMOVE_CALLBACK;
            }
        }
        break;
    case MAP_LOAD_REMOVE_CALLBACK:
        RemoveRoutine(gVBlankRoutine2, 0);
        gMapView.flags = MAP_CLOSED;
        *state = MAP_LOAD_FINISHED;
        break;
    case MAP_LOAD_FINISHED:
        break;
    }
}
