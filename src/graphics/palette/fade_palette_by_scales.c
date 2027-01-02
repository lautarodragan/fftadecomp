/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 43f7f78cfe893ab4d99d2004e0740459589bfb5c (PR #20)
 * Original file: src/081473E4.c
 * Original SHA-256: ff882f79cdb177c028af6badef9ee4ea1e9e216de9b2e30da9cd29cbf1c75fa9
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred. Validation: data/upstream-imports-20261030.json.
 */
#include "ffta/types.h"
#include "graphics/palette_effects.h"

PaletteEffect *FadePaletteByScales(u16 first, u16 count, u16 frames,
                                u16 red, u16 green, u16 blue)
{
    u16 last = first + count - 1;
    u16 index;

    if (last > LAST_COLOR)
        last = LAST_COLOR;

    for (index = first; index <= last; index++) {
        u16 source_red = gPaletteBuffer[index] & 0x1F;
        u16 source_green = (gPaletteBuffer[index] & 0x3E0) >> 5;
        u16 source_blue = (gPaletteBuffer[index] & 0x7C00) >> 10;

        source_red = source_red > 2 ? source_red : 3;
        source_green = source_green > 2 ? source_green : 3;
        source_blue = source_blue > 2 ? source_blue : 3;

        gPaletteBuffer[index] = source_red | (source_green << 5) | (source_blue << 10);
        gPaletteFades[index].color = ScaleColor(gPaletteBuffer[index], red, green, blue);
    }

    return AddPaletteFade(first, last, frames, 0);
}
