/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 1a8ef98ec0da7580594f2600c08727d82376610c
 * Original file: src/0801A100.c
 * Original SHA-256: 5f721b79d6ff69ca39627252fed04cf6424383d77d4ed49fc56cf090bb4ab8da
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred.
 */
/* 0x0801A100 SelectMap */
#include "map/map.h"

extern u8 GetMapBackdrop(s16 map);
extern void LoadBackdropNow(u16 backdrop);

/* number: from 1, 0: none. Before UpdateMap, which loads it. */
void SelectMap(u16 number, u8 variant)
{
    if (number == 0)
        number = MAP_NONE;
    else
        number--;
    gMapGrid.map = number;
    if (number == MAP_NONE)
        gMapGrid.backdrop.number = 0xFF;
    else
        gMapGrid.backdrop.number = GetMapBackdrop((s16)number);
    if (gMapGrid.backdrop.number != 0xFF)
        LoadBackdropNow(gMapGrid.backdrop.number);
    gMapGrid.backdrop.running = 0;
    gMapGrid.unknown_02 = 0xFFFF;
    gMapGrid.variant = variant;
    gMapGrid.unknown_28 = 0;
}
