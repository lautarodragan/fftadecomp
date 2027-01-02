/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ece7856b4816550174d46a7e6e9b246a5a70a54c
 * Original file: src/0801EFB0.c
 * Original SHA-256: 859f1e7ad7e59727a7bec244549b6b59ed28358312718d80fdbf032eb662141e
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred. Local verification recorded in data/upstream-imports.json.
 */
/* 0x0801EFB0 WriteFrontCellRuns */
#include "map/map_runs.h"

/* From gMapView.front_cell_runs; the rest in the next frame. */
void WriteFrontCellRuns(void)
{
    const u8 *source = gMapView.front_cell_runs;
    const u16 *dictionary = gMapView.front_cell_dictionary;
    u8 *base = GetFrontCells(0);
    u16 read = 0;

    for (;;) {
        u16 offset = source[0] | (source[1] << 8);
        u16 *destination = (u16 *)(base + offset);
        s16 i;
        s16 count;

        source += 2;
        if (dictionary != 0) {
            count = *source++;
            read += 3;
            for (i = 0; i < count; i++) {
                u8 index = *source++;

                *destination++ = dictionary[index];
                read++;
            }
        } else {
            count = *(const u16 *)source >> 1;
            source += 2;
            read += 4;
            for (i = 0; i < count; i++) {
                u16 value = source[0] | (source[1] << 8);

                source += 2;
                *destination++ = value;
                read += 2;
            }
        }
        if ((source[0] | source[1]) == 0) {
            gMapView.front_cell_runs = 0;
            return;
        }
        if (read > RUN_BUDGET)
            break;
    }
    gMapView.front_cell_runs = source;
}
