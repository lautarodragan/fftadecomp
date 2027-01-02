/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 43f7f78cfe893ab4d99d2004e0740459589bfb5c (PR #20)
 * Original file: src/08147BA4.c
 * Original SHA-256: 7055d179083a43407e2308efafa128b8271f87679700d4128b4de87643a9d044
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred. Validation: data/upstream-imports-20261030.json.
 */
#include "ffta/types.h"
#include "graphics/palette_effects.h"

PaletteEffect *FadePaletteToSepia(u16 first, u16 count, u16 frames)
{
    u16 last = first + count - 1;
    u16 index;

    if (last > LAST_COLOR)
        last = LAST_COLOR;

    for (index = first; index <= last; index++)
        gPaletteFades[index].color = TintColor(gPaletteBuffer[index],
                                                  294, 273, 204);

    return AddPaletteFade(first, last, frames, 0);
}
