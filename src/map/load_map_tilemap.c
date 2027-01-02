/* 0x0801F1A8 LoadMapTilemap */
#include "map/map_runs.h"
#include "map/map_resource.h"

extern void LZ77UnCompWram(const void *source, void *destination);
extern void CpuFastSet(const void *source, void *destination, u32 control);
extern u8 gDecompressionBuffer[] __asm__("MapPatchScratch");
extern u16 GetEmptyMapTile(void);
extern void StartTilemapRuns(const void *source);

static inline u32 ReadMapNumber(const u8 *source)
{
    u32 low = source[1];
    u32 number = source[2];

    number = (number << 8) | low;
    low = (u32)source[3] << 16;
    return low | number;
}

void LoadMapTilemap(const u8 *source)
{
    void *tilemap = GetMapTilemap(0);
    u32 map;
    u32 fill;
    const u8 *runs;

    if (source[0] == MAP_DATA_LZ77) {
        LZ77UnCompWram(source, tilemap);
        return;
    }
    if (source[0] == MAP_DATA_RUNS) {
        map = ReadMapNumber(source);
        if (map != MAP_RUNS_FROM_NOTHING) {
            const MapResource *resource = &gMapResources[map];
            u32 offset = resource->tilemap;

            LoadMapTilemap((const u8 *)gMapResources + offset);
        } else {
            u32 tile = GetEmptyMapTile();

            fill = tile | (tile << 16);
            CpuFastSet(&fill, tilemap, 0x01001000);
        }
        runs = source + 4;
    } else if (source[0] == MAP_DATA_LZ77_RUNS) {
        map = ReadMapNumber(source);
        if (map != MAP_RUNS_FROM_NOTHING) {
            const MapResource *resource = &gMapResources[map];
            u32 offset = resource->tilemap;

            LoadMapTilemap((const u8 *)gMapResources + offset);
        } else {
            u32 tile = GetEmptyMapTile();

            fill = tile | (tile << 16);
            CpuFastSet(&fill, tilemap, 0x01001000);
        }
        LZ77UnCompWram(source + 4, gDecompressionBuffer);
        runs = gDecompressionBuffer;
    } else {
        goto plain;
    }
    StartTilemapRuns(runs);
    gMapView.tilemap_runs = WriteTilemapRuns(gMapView.tilemap_runs, gMapView.tilemap_dictionary,
                                             gMapView.tilemap_run_flags, 0, 0, 0, 0, RUN_BUDGET);
    return;

plain:
    CpuFastSet(source + 4, tilemap, 0x1000);
}
