/* Imported shubshub/fftadecomp f6df61ff17768901c47265fab4b261ca541e802c src/08018C24.c; original notices retained; no additional license grant. */
/* 0x08018C24 CopyText */
#include "text/text.h"

/* A name may be stored with one byte for each glyph, after TEXT_SHORT_GLYPHS. */
u16 CopyText(u8 *destination, const u8 *source)
{
    u8 *output = destination;

    if (source == 0 || destination == 0)
        return 0;
    if (*source == TEXT_SHORT_GLYPHS) {
        source++;
        while (*source) {
            *output = TEXT_GLYPH_FLAG;
            output++;
            *output = *source - 1;
            source++;
            output++;
        }
    } else if (*source) {
        u32 glyph_flag = TEXT_GLYPH_FLAG;

        do {
            u32 value = *source;

            if (glyph_flag & value) {
                *output = value;
                source++;
                output++;
                *output = *source;
            } else {
                *output = value;
            }
            source++;
            output++;
        } while (*source);
    }
    *output = 0;
    return output - destination;
}
