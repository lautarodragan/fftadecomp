/* 0x0801F2EC LoadFrontCells */
#include "map/map_runs.h"
#include "map/map_resource.h"

extern void LZ77UnCompWram(const void *source, void *destination);
extern void CpuFastSet(const void *source, void *destination, u32 control);
extern u8 gDecompressionBuffer[] __asm__("data_02003CB0");

static inline u32 ReadMapNumber(const u8 *source)
{
    u32 low = source[1];
    u32 number = source[2];

    number = (number << 8) | low;
    low = (u32)source[3] << 16;
    return low | number;
}

void LoadFrontCells(const u8 *source)
{
    u8 *buffer = GetFrontCells(0);
    u32 zero;
    u32 map;

    if (source[0] == MAP_DATA_LZ77) {
        LZ77UnCompWram(source, buffer);
    } else if (source[0] == MAP_DATA_RUNS) {
        map = ReadMapNumber(source);
        if (map != MAP_RUNS_FROM_NOTHING) {
            const MapResource *resource = &gMapResources[map];
            u32 offset = resource->front_cells;

            LoadFrontCells((const u8 *)gMapResources + offset);
        } else {
            zero = 0;
            CpuFastSet(&zero, buffer, 0x01000800);
        }
        gMapView.front_cell_runs = source + 4;
        gMapView.front_cell_dictionary = 0;
        while (gMapView.front_cell_runs != 0)
            WriteFrontCellRuns();
    } else if (source[0] == MAP_DATA_LZ77_RUNS) {
        map = ReadMapNumber(source);
        if (map != MAP_RUNS_FROM_NOTHING) {
            const MapResource *resource = &gMapResources[map];
            u32 offset = resource->front_cells;

            LoadFrontCells((const u8 *)gMapResources + offset);
        } else {
            zero = 0;
            CpuFastSet(&zero, buffer, 0x01000800);
        }
        LZ77UnCompWram(source + 4, gDecompressionBuffer);
        gMapView.front_cell_runs = gDecompressionBuffer;
        gMapView.front_cell_dictionary = 0;
        while (gMapView.front_cell_runs != 0)
            WriteFrontCellRuns();
    } else {
        CpuFastSet(source + 4, buffer, 0x800);
    }
}
