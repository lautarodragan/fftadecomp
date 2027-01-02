/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/08013890.c
 * Original SHA-256: eed3edd9a372264df8df25da7f1a6a6baa49e20bbb4ed53ce164c6a0c1b7af51
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
/* 0x08013890 WriteGlyphColumn */
#include "text/text.h"

void WriteGlyphColumn(TextPen *pen, u32 column, u32 tile_column)
{
    u32 *source = &pen->columns[0][column];
    u32 *destination = (u32 *)pen->destination + tile_column * 16;

    destination[0] = source[0];
    destination[1] = source[8];
    destination[2] = source[16];
    destination[3] = source[24];
    destination[4] = source[32];
    destination[5] = source[40];
    destination[6] = source[48];
    destination[7] = source[56];
    destination[8] = source[64];
    destination[9] = source[72];
    destination[10] = source[80];
    destination[11] = source[88];
    destination[12] = source[96];
    destination[13] = source[104];
    destination[14] = source[112];
    destination[15] = source[120];
}
