/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 43f7f78cfe893ab4d99d2004e0740459589bfb5c (PR #20)
 * Original file: src/08147CC0.c
 * Original SHA-256: f684614a6526dc6ddc0d43fa9b5d9e18357ba7722674eea47dc85a7f4c805365
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred. Validation: data/upstream-imports-20261030.json.
 */
#include "ffta/types.h"
#include "graphics/palette_effects.h"

PaletteEffect *FadePaletteToColor(u16 first, u16 count, u16 frames,
                                u16 red, u16 green, u16 blue)
{
    u16 last = first + count - 1;
    u16 index;

    if (last > LAST_COLOR)
        last = LAST_COLOR;

    for (index = first; index <= last; index++)
        gPaletteFades[index].color = (green << 5) | red | (blue << 10);

    return AddPaletteFade(first, last, frames, 0);
}
