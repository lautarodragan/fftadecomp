/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ece7856b4816550174d46a7e6e9b246a5a70a54c
 * Original file: src/0801AE9C.c
 * Original SHA-256: 2c024d354ee9fd01c77935bcdf9c7fdedc1caebb4ded0137c2f14424dad6ede9
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred. Local verification recorded in data/upstream-imports.json.
 */
/* 0x0801AE9C GetMapPaletteSet */
#include "game/state.h"

/* 0: the palette of the map itself. 1 and 2: from two other tables. */
u32 GetMapPaletteSet(void)
{
    u8 option = gGame.settings.color_mode;

    if (gGame.settings.color_mode == 2)
        return 1;
    if (gGame.settings.color_mode == 1)
        return 2;
    return 0;
}
