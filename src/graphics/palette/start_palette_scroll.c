/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/08148034.c
 * Original SHA-256: 2a099fbfe61c511da85c9e28c542524d0dda6c0eed8379ab604a009946129de0
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 * Local adaptation: hex dump removed from a comment.
 */
#include "abi/upstream/shubshub/ffta.h"

extern void *AddPaletteScroll(u16 first, u16 last, u16 amount, u16 setting,
                           u16 value, const void *data);

/* Target: complete [0x08148034, 0x08148084), 80 bytes.
 */
void *StartPaletteScroll(u16 first, u16 count, u16 amount, u16 value,
                    u16 enabled, const void *data)
{
    u16 last = first + count - 1;
    u16 setting;

    if (last > 511)
        last = 511;
    setting = 2;
    if (enabled == 0)
        setting = 1;
    return AddPaletteScroll(first, last, amount, setting, value, data);
}
