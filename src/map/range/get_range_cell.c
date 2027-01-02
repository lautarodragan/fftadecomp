/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/0801D58C.c
 * Original SHA-256: eaceeb98cab6e8eb95f0b680e7407da4767d2a0618e3d6538b89675bd3f871e2
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
/* 0x0801D58C GetRangeCell */
#include "map/map.h"

static inline u8 IsReady(const RangeOverlay *range)
{
    if (!range->open || range->phase != 3)
        return 0;
    return 1;
}

/* The kind that MarkRangeCell got for this cell. */
u32 GetRangeCell(u8 column, u8 row)
{
    const RangeOverlay *range = &gRangeOverlay;
    u8 front;
    u8 back;
    u32 kind;

    if (!IsReady(range))
        return 0;
    front = range->corners[0][row][column];
    back = range->corners[1][row][column];
    kind = 0;
    if (front) {
        u32 corner;

        if ((corner = front >> 6) != 0)
            kind = corner;
        else if ((corner = (front >> 4) & 3) != 0)
            kind = corner;
        else if ((corner = (front >> 2) & 3) != 0)
            kind = corner;
        else if ((corner = front & 3) != 0)
            kind = corner;
    } else if (back) {
        u32 corner;

        if ((corner = back >> 6) != 0)
            kind = corner;
        else if ((corner = (back >> 4) & 3) != 0)
            kind = corner;
        else if ((corner = (back >> 2) & 3) != 0)
            kind = corner;
        else if ((corner = back & 3) != 0)
            kind = corner;
    }
    return kind;
}
