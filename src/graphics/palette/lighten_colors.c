/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ece7856b4816550174d46a7e6e9b246a5a70a54c
 * Original file: src/081482D4.c
 * Original SHA-256: 5f4b46927144371e8c77481342d4e6a2aa7ad2b2b0f1eeef44f60f2c06708af9
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred. Local verification recorded in data/upstream-imports.json.
 */
#include "ffta/types.h"
#include "graphics/palette_effects.h"

void LightenColors(const u16 *source, u16 *destination, u16 count, u8 mode)
{
    u16 i;

    for (i = 0; i < count; ++i)
        destination[i] = LightenColor(source[i], mode);
}
