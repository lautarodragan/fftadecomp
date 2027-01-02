#ifndef FFTA_MAP_MAP_RUNS_H
#define FFTA_MAP_MAP_RUNS_H

#include "map/map.h"

/* How the ROM stores tilemap, front cells and terrain. The first byte is the format, the
 * next three the map from which the data starts (MAP_RUNS_FROM_NOTHING: empty). */
enum MapDataFormat {
    MAP_DATA_PLAIN = 0,
    MAP_DATA_RUNS = 1,          /* changes to the other map */
    MAP_DATA_LZ77 = 16,
    MAP_DATA_LZ77_RUNS = 17,
};

#define MAP_RUNS_FROM_NOTHING 0xFFFFFF

/* A run: where it goes, in bytes (0: no more runs), how many halfwords (a byte with a
 * dictionary, otherwise a halfword with the number of bytes), and the values or their
 * numbers in the dictionary. None of it is aligned. */
#define READ_HALFWORD(data) ((data)[0] | ((data)[1] << 8))

/* Flags for WriteTilemapRuns. */
enum TilemapRunFlag {
    RUNS_SHORT_ENTRIES = 1,     /* the dictionary has halfwords: one tile, or the first of two */
    RUNS_LONG_INDICES = 2,
    RUNS_ALL_AT_ONCE = 4,
};

enum { RUN_BUDGET = 0x800 };    /* about this much is written in one frame */

extern const u8 *WriteTilemapRuns(const u8 *runs, const void *dictionary, u8 flags,
                                  u16 *front_screen, u16 *back_screen, u16 screen_x,
                                  u16 screen_y, s16 budget);
extern void WriteFrontCellRuns(void);
extern void WriteTerrainRuns(const u8 *runs, const u16 *dictionary);

/* The steps of a map change: offsets to the runs of each step, 0 for none, then the offset
 * of the dictionary, -1 for none. */
static inline u16 CountRunTables(const u32 *table)
{
    const u32 *entry = table;

    while (!*entry)
        entry++;
    return (*entry - 4) / 4;
}

#endif
