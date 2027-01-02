/* 0x0801344C LoadGlyph */
#include "text/text.h"
#include "text/text_context.h"

extern const u8 gGlyphs[];
extern const u8 gGlyphWidths[];
extern void (*gCopyBytes)(void *destination, const void *source, u32 size);

enum { GLYPH_BYTES = 128 };

u32 LoadGlyph(void *destination, s16 glyph)
{
    const u8 *source = gGlyphs + glyph * GLYPH_BYTES;
    void (*copy)(void *, const void *, u32) = gCopyBytes;

    copy(destination, source, GLYPH_BYTES);
    if (gTextContext.fixed_width != 0)
        return TEXT_FIXED_WIDTH;
    return gGlyphWidths[glyph];
}
