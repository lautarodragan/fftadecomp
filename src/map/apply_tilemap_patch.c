/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ece7856b4816550174d46a7e6e9b246a5a70a54c
 * Original file: src/0801F548.c
 * Original SHA-256: 4477730dbef3dbe774ca899127bffeb00e52849fb0fec4188c92b808cbf0d460
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred. Local verification recorded in data/upstream-imports.json.
 */
/* 0x0801F548 ApplyTilemapPatch */
#include "map/map_runs.h"

extern void LZ77UnCompWram(const void *source, void *destination);
extern void CpuFastSet(const void *source, void *destination, u32 control);
extern u8 gDecompressionBuffer[] __asm__("data_02003CB0");

enum { DICTIONARY_OFFSET = 0x0FFFFFFF, LONG_INDICES = 0x40000000 };

/* table: see CountRunTables; the offset of the dictionary has two flags. Returns 0 while the
 * one before is still being written. */
u32 ApplyTilemapPatch(const s32 *table, u16 step)
{
    const s32 *entry = table;
    u16 last;
    s32 dictionary_offset;
    const u8 *runs;
    const void **dictionary;

    while (!*entry)
        entry++;
    last = (*entry - 4) >> 2;
    if (gMapView.tilemap_runs)
        return 0;

    gMapView.tilemap_run_flags = 0;
    dictionary = &gMapView.tilemap_dictionary;
    dictionary_offset = table[last];
    *dictionary = (const u8 *)table + (dictionary_offset & DICTIONARY_OFFSET);
    if (dictionary_offset == -1) {
        *dictionary = 0;
    } else {
        if (dictionary_offset < 0)
            gMapView.tilemap_run_flags = RUNS_SHORT_ENTRIES;
        if (table[last] & LONG_INDICES)
            gMapView.tilemap_run_flags |= RUNS_LONG_INDICES;
    }

    if (table[step]) {
        runs = (const u8 *)table + table[step];
        if (*runs) {
            LZ77UnCompWram(runs, gDecompressionBuffer);
            runs = gDecompressionBuffer;
        } else {
            runs += 4;
        }
        gMapView.tilemap_runs = runs;
        gMapView.tilemap_runs = WriteTilemapRuns(runs, gMapView.tilemap_dictionary,
                                                 gMapView.tilemap_run_flags, 0, 0, 0, 0,
                                                 RUN_BUDGET);
    }
    return 1;
}
