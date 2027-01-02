/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ece7856b4816550174d46a7e6e9b246a5a70a54c
 * Original file: src/08148104.c
 * Original SHA-256: 4793b21cd7013a38965b4a5c7c0539240a5bbebb8ad5b7652ef89a03d3945a4c
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred. Local verification recorded in data/upstream-imports.json.
 */
#include "ffta/types.h"
#include "graphics/palette_effects.h"

void ScaleColors(const u16 *source, u16 *destination, u16 count, u16 adjustment)
{
    u16 index;
    for (index = 0; index < count; index++)
        destination[index] = ScaleColor(source[index], adjustment,
                                           adjustment, adjustment);
}
