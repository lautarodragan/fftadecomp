/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/0801F098.c
 * Original SHA-256: 9eb82c25c99710809cb19bfe7d794ad3d4426804e4098e5a3729fb3c7fa9b464
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
/* 0x0801F098 WriteTerrainRuns */
#include "map/map_runs.h"

extern u8 gMapCells[];

static inline u16 ReadHalfword(const u8 *data)
{
    return data[0] | (data[1] << 8);
}

static inline s32 TakeByte(const u8 **data)
{
    s32 value = **data;

    (*data)++;
    return value;
}

/* dictionary 0: the values themselves. */
void WriteTerrainRuns(const u8 *runs, const u16 *dictionary)
{
    u8 *base = gMapCells;

    do {
        u16 offset = ReadHalfword(runs);
        u16 *destination = (u16 *)(base + offset);
        s16 i;

        runs += 2;
        if (dictionary) {
            s16 count = TakeByte(&runs);

            i = 0;
            if (i < count) {
                do {
                    u8 index = TakeByte(&runs);

                    *destination++ = dictionary[index];
                    i++;
                } while (i < count);
            }
        } else {
            u16 bytes = ReadHalfword(runs);

            runs += 2;
            for (i = 0; i < bytes / 2; i++) {
                u16 value = ReadHalfword(runs);

                runs += 2;
                *destination++ = value;
            }
        }
    } while (runs[0] | runs[1]);
}
