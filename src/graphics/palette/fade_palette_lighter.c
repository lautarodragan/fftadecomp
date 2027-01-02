/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 43f7f78cfe893ab4d99d2004e0740459589bfb5c (PR #20)
 * Original file: src/08147EC8.c
 * Original SHA-256: 4c1b79d8b0f4556d8f52bae72a57e9a7f4ed10b8d207f284b804308bd387d48c
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred. Validation: data/upstream-imports-20261030.json.
 */
#include "ffta/types.h"
#include "graphics/palette_effects.h"

PaletteEffect *FadePaletteLighter(u16 first, u16 count, u16 frames, u8 amount)
{
    u16 last = first + count - 1;
    u16 index;

    if (last > LAST_COLOR)
        last = LAST_COLOR;

    for (index = first; index <= last; index++)
        gPaletteFades[index].color = LightenColor(gPaletteBuffer[index], amount);

    return AddPaletteFade(first, last, frames, 0);
}
