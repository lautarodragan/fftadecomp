/* 0x0801F438 LoadTerrain */
#include "map/map_runs.h"
#include "map/map_resource.h"

extern void LZ77UnCompWram(const void *source, void *destination);
extern void CpuFastSet(const void *source, void *destination, u32 control);
extern u8 gMapCells[];
extern u8 gDecompressionBuffer[] __asm__("gMapTerrainScratch");

struct TerrainHeader {
    u32 format : 8;
    u32 map : 24;
} __attribute__((packed));

void LoadTerrain(const u8 *source)
{
    const struct TerrainHeader *header = (const struct TerrainHeader *)source;
    const u8 *runs;
    u32 empty;

    if (header->format == MAP_DATA_LZ77) {
        LZ77UnCompWram(source, gMapCells);
    } else if (header->format == MAP_DATA_RUNS) {
        u32 map = header->map;

        if (map != MAP_RUNS_FROM_NOTHING) {
            const MapResource *resource = &gMapResources[map];
            u32 offset = resource->terrain;

            LoadTerrain((const u8 *)gMapResources + offset);
        } else {
            empty = 0;
            CpuFastSet(&empty, gMapCells, 0x01000080);
        }
        runs = source + 4;
        WriteTerrainRuns(runs, 0);
    } else if (header->format == MAP_DATA_LZ77_RUNS) {
        u32 map = header->map;

        if (map != MAP_RUNS_FROM_NOTHING) {
            const MapResource *resource = &gMapResources[map];
            u32 offset = resource->terrain;

            LoadTerrain((const u8 *)gMapResources + offset);
        } else {
            empty = 0;
            CpuFastSet(&empty, gMapCells, 0x01000080);
        }
        LZ77UnCompWram(source + 4, gDecompressionBuffer);
        runs = gDecompressionBuffer;
        WriteTerrainRuns(runs, 0);
    } else {
        CpuFastSet(source + 4, gMapCells, 128);
    }
}
