/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ece7856b4816550174d46a7e6e9b246a5a70a54c
 * Original file: src/0801DC7C.c
 * Original SHA-256: 88e2dda271b8cb49df1307c687673460069153af40fb1acf68441261a1485729
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred. Local verification recorded in data/upstream-imports.json.
 */
/* 0x0801DC7C GetBackdropSource */
#include "map/map.h"

extern const u16 gBackdrops[];

enum { BACKDROP_HEADER_BYTES = 6 };

/* number -1: the current one. */
const u8 *GetBackdropSource(u16 number)
{
    const MapGrid *grid = &gMapGrid;

    if (grid->backdrop.number == 0xFF)
        return 0;
    if ((s16)number == -1)
        number = grid->backdrop.number;
    {
        const u16 *offsets = gBackdrops;

        return (const u8 *)offsets + offsets[(s16)number] + BACKDROP_HEADER_BYTES;
    }
}
