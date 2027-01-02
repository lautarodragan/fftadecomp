/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ece7856b4816550174d46a7e6e9b246a5a70a54c
 * Original file: src/08148274.c
 * Original SHA-256: 207aa7d546e477cef48401bc913d9a8c29abe002824c34e9808492370f8a87fe
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred. Local verification recorded in data/upstream-imports.json.
 */
#include "ffta/types.h"
#include "graphics/palette_effects.h"

void MixColorArray(const u16 *source, u16 *destination, u16 count,
                  u16 reference, u8 amount, u8 mode)
{
    u16 index;

    for (index = 0; index < count; index++)
        destination[index] = MixColors(source[index], reference, amount, mode);
}
