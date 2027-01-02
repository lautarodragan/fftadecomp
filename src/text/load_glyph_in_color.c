/* Imported shubshub/fftadecomp f6df61ff17768901c47265fab4b261ca541e802c src/0801348C.c; original notices retained; no additional license grant. */
/* 0x0801348C LoadGlyphInColor */
#include "ffta/types.h"

extern s16 LoadGlyph(void *destination, s16 glyph);

/* The font has 4 bits for each pixel. Adds the colour to the ones that are not empty. */
s16 LoadGlyphInColor(u16 *destination, s16 glyph, u8 color)
{
    s16 width = LoadGlyph(destination, glyph);

    if (color != 0) {
        u16 *pixels = destination;
        u16 add = color & 0xF;
        int remaining;

        add |= (add << 4) | (add << 8) | (add << 12);
        for (remaining = 63; remaining >= 0; --remaining, ++pixels) {
            if (*pixels != 0) {
                u16 value = *pixels;

                if (value & 0x000F)
                    value += add & 0x000F;
                if (value & 0x00F0)
                    value += add & 0x00F0;
                if (value & 0x0F00)
                    value += add & 0x0F00;
                if (value & 0xF000)
                    value += add & 0xF000;
                *pixels = value;
            }
        }
    }
    return width;
}
