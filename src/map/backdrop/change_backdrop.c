/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ece7856b4816550174d46a7e6e9b246a5a70a54c
 * Original file: src/0801DC24.c
 * Original SHA-256: 441c9aa24e05ae341f25f90af28e41a232fd1302122d7811863d684fabaf4f8a
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred. Local verification recorded in data/upstream-imports.json.
 */
/* 0x0801DC24 ChangeBackdrop */
#include "map/map.h"

extern u16 gPaletteBuffer[];
extern u16 LoadBackdrop(u16 number, u8 at_vblank);

/* Does nothing on a map without backdrop. */
void ChangeBackdrop(u16 number)
{
    MapGrid *grid = &gMapGrid;

    if (grid->backdrop.number != 0xFF) {
        if (grid->backdrop.running != 0)
            gPaletteBuffer[0] = LoadBackdrop(number, 1);
        else
            LoadBackdrop(number, 0);
    }
}
