typedef unsigned short u16;
typedef unsigned int u32;
extern void FillNativeHalfwords(const void *,void *,u32) asm("RetailCall_0814186c");
extern u32 UnsignedDecimalRemainder(u32,u32) asm("RetailCall_08142b28");
extern u32 UnsignedDecimalQuotient(u32,u32) asm("RetailCall_08142ab0");
void FormatNativeAlternateDecimalTiles(u16 *,u32,u32,u32) asm("CoreRegion_00035BD4");
void FormatNativeAlternateDecimalTiles(u16 *output_in,u32 width_in,u32 value_in,u32 tile_base_in)
{
    u16 *output = output_in;
    register u32 width_snapshot asm("r4") = width_in;
    u32 value = value_in;
    u16 width, tile_base, zero;
    u16 *zero_slot;
    u32 glyph_offset;
    u32 remainder;
    asm("" : "+r"(output), "+r"(width_snapshot), "+r"(value));
    width = (u16)width_snapshot;
    tile_base = (u16)tile_base_in;
    zero_slot = &zero;
    *zero_slot = 0;
    FillNativeHalfwords(&zero,output,0x01000008);
    output += width;
    output--;
    while (width) {
        remainder = UnsignedDecimalRemainder(value,10);
        glyph_offset = tile_base + 169;
        remainder += glyph_offset;
        *output = remainder;
        output--;
        width--;
        value = UnsignedDecimalQuotient(value,10);
        if (!value) break;
    }
    if (width) {
        glyph_offset = tile_base + 179;
        do {
            *output = glyph_offset;
            output--;
            width--;
        } while (width);
    }
}
