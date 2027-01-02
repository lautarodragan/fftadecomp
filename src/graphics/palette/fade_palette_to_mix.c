/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 43f7f78cfe893ab4d99d2004e0740459589bfb5c (PR #20)
 * Original file: src/08147D94.c
 * Original SHA-256: ee14ef1d39bc6be40b26aaceeb38c0adc62daf417eef390f0d3f8bb7d80283f5
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred. Validation: data/upstream-imports-20261030.json.
 */
#include "ffta/types.h"
#include "graphics/palette_effects.h"

PaletteEffect *FadePaletteToMix(u16 first, u16 count, u16 frames,
                                u16 reference, u8 amount, u8 mode)
{
    u16 last = first + count - 1;
    u16 index;

    if (last > LAST_COLOR)
        last = LAST_COLOR;

    for (index = first; index <= last; index++)
        gPaletteFades[index].color = MixColors(gPaletteBuffer[index],
                                                 reference, amount, mode);

    return AddPaletteFade(first, last, frames, 0);
}
