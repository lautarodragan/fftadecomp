/* Imported shubshub/fftadecomp f6df61ff17768901c47265fab4b261ca541e802c src/08013A5C.c; original notices retained; no additional license grant. Local adaptation: hex dump removed from a comment. */
/* 0x08013A5C GetGlyphWidth */
#include "text/text.h"
#include "text/text_context.h"

extern const u8 gGlyphWidths[];

u8 GetGlyphWidth(u16 glyph)
{
    u8 width;

    if (gTextContext.fixed_width == 0)
        width = gGlyphWidths[(s16)glyph];
    else
        width = TEXT_FIXED_WIDTH;
    return width;
}
