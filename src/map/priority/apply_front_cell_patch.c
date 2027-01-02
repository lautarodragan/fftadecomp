/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ece7856b4816550174d46a7e6e9b246a5a70a54c
 * Original file: src/0801F62C.c
 * Original SHA-256: 0a734fcac47ff63bff955e7175e6bcbf7346b0cf480f2ebee2c5354d22c559e2
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred. Local verification recorded in data/upstream-imports.json.
 */
/* 0x0801F62C ApplyFrontCellPatch */
#include "map/map_runs.h"

extern void LZ77UnCompWram(const void *source, void *destination);
extern void CpuFastSet(const void *source, void *destination, u32 control);
extern u8 gDecompressionBuffer[] __asm__("data_02003CB0");

/* table: see CountRunTables. Returns 0 while the one before is still being written. */
int ApplyFrontCellPatch(const u32 *table, u16 step)
{
    const u32 *entry = table;
    u16 last;
    u32 dictionary_offset;
    u32 offset;

    while (!*entry)
        entry++;
    last = (*entry - 4) / 4;
    if (gMapView.front_cell_runs)
        return 0;
    {
        const u8 **dictionary = (const u8 **)&gMapView.front_cell_dictionary;

        dictionary_offset = table[last];
        *dictionary = (const u8 *)table + dictionary_offset;
        if (dictionary_offset == (u32)-1)
            *dictionary = 0;
    }
    offset = table[step];
    if (offset) {
        const u8 *runs = (const u8 *)table + offset;

        if (*runs) {
            LZ77UnCompWram(runs, gDecompressionBuffer);
            runs = gDecompressionBuffer;
        } else {
            runs += 4;
        }
        gMapView.front_cell_runs = runs;
        WriteFrontCellRuns();
    }
    return 1;
}
