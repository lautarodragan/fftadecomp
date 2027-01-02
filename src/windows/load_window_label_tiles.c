/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/08018524.c
 * Original SHA-256: 2fa472be8d0d59054d6e8f95b5a1c342b427b7fe5a68a32e9942831b588e40e4
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 * Local adaptation: hex dump removed from a comment.
 */
/* 0x08018524 LoadWindowLabelTiles */
#include "windows/window_label.h"

extern const WindowLabel *GetWindowLabel(u32 label);
extern void DecodeDictionaryEntries(const void *images, void *destination, u32 image, u32 mode);
extern void CpuSet(const void *source, void *destination, u32 control);

extern const u8 gWindowLabelImages[];
extern u8 gWindowTiles[] __asm__("data_06008000");

enum { TILE_BYTES = 32 };

/* Returns the width in tiles. */
u32 LoadWindowLabelTiles(u8 *buffer, u16 tile, u8 number)
{
    const WindowLabel *label = GetWindowLabel(number);

    if (number == 30) {
        /* made of two pieces */
        DecodeDictionaryEntries(gWindowLabelImages, buffer, label->image, 1);
        CpuSet(buffer, gWindowTiles + tile * TILE_BYTES, 48);
        DecodeDictionaryEntries(gWindowLabelImages, buffer, label->first_tile, 1);
        CpuSet(buffer, gWindowTiles + (tile + 3) * TILE_BYTES, 48);
    } else {
        DecodeDictionaryEntries(gWindowLabelImages, buffer, label->image, 1);
        CpuSet(buffer + label->first_tile * TILE_BYTES, gWindowTiles + tile * TILE_BYTES,
               label->width * (TILE_BYTES / 2));
    }
    return label->width;
}
