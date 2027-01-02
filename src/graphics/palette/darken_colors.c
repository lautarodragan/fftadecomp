/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ece7856b4816550174d46a7e6e9b246a5a70a54c
 * Original file: src/08148318.c
 * Original SHA-256: 8c5adf752ab7efb1978927592503106cbef503b9fc4d75f767c2b9ebc282cd7c
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred. Local verification recorded in data/upstream-imports.json.
 */
#include "ffta/types.h"
#include "graphics/palette_effects.h"

void DarkenColors(const u16 *source, u16 *destination, u16 count, u8 amount)
{
    u16 index;

    for (index = 0; index < count; index++)
        destination[index] = DarkenColor(source[index], amount);
}
