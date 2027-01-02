/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ece7856b4816550174d46a7e6e9b246a5a70a54c
 * Original file: src/0801F124.c
 * Original SHA-256: aa230c2350bd35f49e26fee34154aa62a8dcf698f15a8e1c81a7090674c8c6d2
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred. Local verification recorded in data/upstream-imports.json.
 */
/* 0x0801F124 StartTilemapRuns */
#include "map/map_runs.h"

/* The header of a list of runs: where its dictionary is, and how it is packed. */
enum {
    HAS_DICTIONARY = 0x80000000,
    LONG_INDICES = 0x40000000,
    DICTIONARY_OFFSET = 0x0FFFFFFF,
};

void StartTilemapRuns(const u32 *source)
{
    u32 header;

    gMapView.tilemap_run_flags = 0;
    header = *source;
    if (header & HAS_DICTIONARY) {
        gMapView.tilemap_runs = source + 1;
        gMapView.tilemap_dictionary = (const u8 *)source + (header & DICTIONARY_OFFSET);
        gMapView.tilemap_run_flags = RUNS_SHORT_ENTRIES;
    } else {
        gMapView.tilemap_runs = source + 1;
        gMapView.tilemap_dictionary = 0;
    }
    if (*source & LONG_INDICES)
        gMapView.tilemap_run_flags |= RUNS_LONG_INDICES;
    gMapView.tilemap_run_flags |= RUNS_ALL_AT_ONCE;
}
