/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/08147AD0.c
 * Original SHA-256: 530dc335cab01473001818c3b4c7859c93d3d164918b15aa1baaf7a3ab5b359b
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 * Local adaptation: hex dump removed from a comment.
 */
#include "ffta/types.h"
#include "graphics/palette_effects.h"

/* Target: complete [0x08147AD0, 0x08147B28), 88 bytes.
 */
PaletteEffect *FadePaletteToWhite(u16 first, u16 count, u16 frames)
{
    u16 last = first + count - 1;
    u16 index;

    if (last > LAST_COLOR)
        last = LAST_COLOR;

    for (index = first; index <= last; index++)
        gPaletteFades[index].color = 0x7FFF;

    return AddPaletteFade(first, last, frames, 0);
}
