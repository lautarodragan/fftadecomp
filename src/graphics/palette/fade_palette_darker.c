/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 43f7f78cfe893ab4d99d2004e0740459589bfb5c (PR #20)
 * Original file: src/08147F50.c
 * Original SHA-256: d787f875dcbd4ec12af7d5cbe6fbc3479de806904c27089a561dc5118c041f9e
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred. Validation: data/upstream-imports-20261030.json.
 */
#include "ffta/types.h"
#include "graphics/palette_effects.h"

PaletteEffect *FadePaletteDarker(u16 first, u16 count, u16 frames, u8 amount)
{
    u16 last = first + count - 1;
    u16 index;

    if (last > LAST_COLOR)
        last = LAST_COLOR;

    for (index = first; index <= last; index++)
        gPaletteFades[index].color = DarkenColor(gPaletteBuffer[index], amount);

    return AddPaletteFade(first, last, frames, 0);
}
