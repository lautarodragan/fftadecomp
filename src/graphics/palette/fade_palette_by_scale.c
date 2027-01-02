#include "ffta/types.h"
#include "graphics/palette_effects.h"

/* 0x0814731C..0x081473E4 - 200 bytes including literal pool.
 * As FadePaletteByScales, with one scale applied to all three channels. */
PaletteEffect *FadePaletteByScale(u16 first, u16 count, u16 frames, u16 scale)
{
    u16 last = first + count - 1;
    u16 index;

    if (last > LAST_COLOR)
        last = LAST_COLOR;

    for (index = first; index <= last; index++) {
        u16 source_red = gPaletteBuffer[index] & 0x1F;
        u16 source_green = (gPaletteBuffer[index] & 0x3E0) >> 5;
        u16 source_blue = (gPaletteBuffer[index] & 0x7C00) >> 10;

        source_red = source_red > 2 ? source_red : 3;
        source_green = source_green > 2 ? source_green : 3;
        source_blue = source_blue > 2 ? source_blue : 3;

        gPaletteBuffer[index] = source_red | (source_green << 5) | (source_blue << 10);
        gPaletteFades[index].color = ScaleColor(gPaletteBuffer[index], scale, scale, scale);
    }

    return AddPaletteFade(first, last, frames, 0);
}
