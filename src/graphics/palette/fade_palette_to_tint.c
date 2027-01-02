/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 43f7f78cfe893ab4d99d2004e0740459589bfb5c (PR #20)
 * Original file: src/08147C2C.c
 * Original SHA-256: 75e85833977bf389f686a98e0a99dc633f6ac17566e28c23e30696426ff85181
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred. Validation: data/upstream-imports-20261030.json.
 */
#include "ffta/types.h"
#include "graphics/palette_effects.h"

PaletteEffect *FadePaletteToTint(u16 first, u16 count, u16 frames,
                                u16 red, u16 green, u16 blue)
{
    u16 last = first + count - 1;
    u16 index;

    if (last > LAST_COLOR)
        last = LAST_COLOR;

    for (index = first; index <= last; index++)
        gPaletteFades[index].color = TintColor(gPaletteBuffer[index], red, green, blue);

    return AddPaletteFade(first, last, frames, 0);
}
