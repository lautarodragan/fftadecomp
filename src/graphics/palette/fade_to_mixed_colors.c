/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 43f7f78cfe893ab4d99d2004e0740459589bfb5c (PR #20)
 * Original file: src/08147E28.c
 * Original SHA-256: a020bba50b23b838476873e4147344742176e74027fa725131dc74d5c01b0951
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred. Validation: data/upstream-imports-20261030.json.
 */
#include "ffta/types.h"
#include "graphics/palette_effects.h"

PaletteEffect *FadeToMixedColors(u16 first, u16 count, u16 frames,
                                const u16 *source, u16 reference,
                                u8 amount, u8 mode)
{
    u16 last = first + count - 1;
    u16 index;
    u16 source_index;

    if (last > LAST_COLOR)
        last = LAST_COLOR;

    for (index = first, source_index = 0; index <= last; index++, source_index++)
        gPaletteFades[index].color = MixColors(source[source_index],
                                                 reference, amount, mode);

    return AddPaletteFade(first, last, frames, 0);
}
