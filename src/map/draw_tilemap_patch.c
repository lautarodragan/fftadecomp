/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/0801F6C0.c
 * Original SHA-256: d2f3dc225985838d017164b0442193ffb71b3ff522670d959d0d52cb37bbcaf7
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
/* 0x0801F6C0 DrawTilemapPatch */
#include "map/map_runs.h"

extern void LZ77UnCompWram(const void *source, void *destination);
extern void CpuFastSet(const void *source, void *destination, u32 control);
extern u8 gDecompressionBuffer[] __asm__("data_02003CB0");

enum { DICTIONARY_OFFSET = 0x0FFFFFFF, LONG_INDICES = 0x40000000, SHORT_ENTRIES = 0x80000000 };

/* front and back: screens of 32 by 32 tiles that show the map from x, y in tiles. 0: not that
 * layer. */
void DrawTilemapPatch(const u32 *table, u16 step, u16 x, u16 y, void *front, void *back, u8 clear)
{
    const u32 *entry = table;
    u16 last;
    const u8 *runs;
    const u8 *dictionary;
    u8 flags;
    u32 fill_a;
    u32 fill_b;

    while (!*entry)
        entry++;
    last = (*entry - 4) >> 2;
    if (!table[step]) {
        if (front) {
            fill_a = gMapView.empty_tile | (gMapView.empty_tile << 16);
            CpuFastSet(&fill_a, front, 0x01000200);
        }
        if (back) {
            fill_b = gMapView.empty_tile | (gMapView.empty_tile << 16);
            CpuFastSet(&fill_b, back, 0x01000200);
        }
        return;
    }
    runs = (const u8 *)table + table[step];
    if (*runs == MAP_DATA_LZ77) {
        LZ77UnCompWram(runs, gDecompressionBuffer);
        runs = gDecompressionBuffer;
    } else {
        runs += 4;
    }
    dictionary = (const u8 *)table + (table[last] & DICTIONARY_OFFSET);
    if (clear) {
        if (front) {
            fill_b = gMapView.empty_tile | (gMapView.empty_tile << 16);
            CpuFastSet(&fill_b, front, 0x01000200);
        }
        if (back) {
            fill_a = gMapView.empty_tile | (gMapView.empty_tile << 16);
            CpuFastSet(&fill_a, back, 0x01000200);
        }
    }
    flags = 0;
    if (table[last] & SHORT_ENTRIES)
        flags = RUNS_SHORT_ENTRIES;
    if (table[last] & LONG_INDICES)
        flags |= RUNS_LONG_INDICES;
    WriteTilemapRuns(runs, (void *)dictionary, flags, front, back, x, y, 0);
}
