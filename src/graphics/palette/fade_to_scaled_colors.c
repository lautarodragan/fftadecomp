/* 0x081474BC FadeToScaledColors */
#include "ffta/types.h"
#include "graphics/palette_effects.h"

PaletteEffect *FadeToScaledColors(u16 first, u16 count, u16 frames, const u16 *colors,
                                u16 red, u16 green, u16 blue)
{
    u16 last = first + count - 1;
    u16 index;
    u16 source;

    if (last > LAST_COLOR)
        last = LAST_COLOR;

    for (index = first, source = 0; index <= last; index++, source++) {
        u16 source_red = colors[source] & 0x1F;
        u16 source_green = (colors[source] & 0x3E0) >> 5;
        u16 source_blue = (colors[source] & 0x7C00) >> 10;

        source_red = source_red > 2 ? source_red : 3;
        source_green = source_green > 2 ? source_green : 3;
        source_blue = source_blue > 2 ? source_blue : 3;

        gPaletteFades[index].color = ScaleColor(
            source_red | (source_green << 5) | (source_blue << 10), red, green, blue);
    }

    return AddPaletteFade(first, last, frames, 0);
}
