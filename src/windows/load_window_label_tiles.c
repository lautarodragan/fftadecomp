/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/08018524.c
 * Original SHA-256: 2fa472be8d0d59054d6e8f95b5a1c342b427b7fe5a68a32e9942831b588e40e4
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 * Local adaptation: hex dump removed from a comment.
 */
#include "abi/upstream/shubshub/ffta.h"

/* Complete 0x08018524..0x080185B8: 148 bytes, 58 instructions.
 */

extern const u32 *GetWindowLabel(u32 index);
extern s32 DecodeDictionaryEntries(const void *source, u8 *output,
                         u16 first, u16 count);
extern void CpuSet(const void *source, void *destination, u32 control);
extern const u8 gWindowLabelImages[];
extern u8 data_06008000[];

u32 LoadWindowLabelTiles(u8 *buffer, u16 tile, u8 variant)
{
    const u8 *entry = (const u8 *)GetWindowLabel(variant);

    if (variant == 30) {
        DecodeDictionaryEntries(gWindowLabelImages, buffer, entry[2], 1);
        CpuSet(buffer, data_06008000 + tile * 32, 48);
        DecodeDictionaryEntries(gWindowLabelImages, buffer, entry[1], 1);
        CpuSet(buffer, data_06008000 + (tile + 3) * 32, 48);
    } else {
        DecodeDictionaryEntries(gWindowLabelImages, buffer, entry[2], 1);
        CpuSet(buffer + entry[1] * 32,
                       data_06008000 + tile * 32, entry[0] * 16);
    }
    return entry[0];
}
