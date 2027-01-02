/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/08147A7C.c
 * Original SHA-256: 970f8ac8846d69a6ecd97bb89d0d64e09b859e968b4f0206818e77366c5f47be
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 * Local adaptation: hex dump removed from a comment.
 */
#include "ffta/types.h"
#include "graphics/palette_effects.h"

/* Target: complete [0x08147A7C, 0x08147AD0), 84 bytes.
 */
PaletteEffect *FadePaletteToBlack(u16 first, u16 count, u16 frames)
{
    u16 last = first + count - 1;
    u16 index;

    if (last > LAST_COLOR)
        last = LAST_COLOR;

    for (index = first; index <= last; index++)
        gPaletteFades[index].color = 0;

    return AddPaletteFade(first, last, frames, 0);
}
