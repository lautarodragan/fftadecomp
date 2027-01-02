#include "text/decimal_cells.h"
/* Continuation of the retained authored source, with the original ABI/constraints. */
typedef signed int s32;
extern u32 NativeUnsignedQuotient(u32,u32) asm("RetailCall_08142ab0");
extern u32 NativeUnsignedRemainder(u32,u32) asm("RetailCall_08142b28");
extern u32 ProcessEncodedTextStream(void *,u32,const u8 *,u32,u32) asm("RetailCall_08015110");
extern void BiosCpuSetHalfwordView(const void *,void *,u32) asm("RetailCall_0814186c");
/* Each displayed cell advances 64 bytes. Preserve all original register
 * constraints and signed leading-cell arithmetic, including narrow widths. */
enum {
    DECIMAL_TOKEN_BUFFER_BYTES = 21,
    DECIMAL_TOKEN_TERMINATOR_OFFSET = 20,
    DECIMAL_LAST_PAIR_INDEX = 9,
    DECIMAL_ZERO_GLYPH_CODE = 0x8118,
    ENCODED_GLYPH_BYTES = 2,
    DECIMAL_CELL_BYTE_SHIFT = 6,
    DECIMAL_CELL_HALFWORD_SHIFT = 5,
    BIOS_CPU_SET_COUNT_MASK = 0x001FFFFF,
    BIOS_CPU_SET_SOURCE_FIXED = 0x01000000
};

void RenderFixedWidthDecimalCells(void *context,u8 *output,u32 number,
                               u32 width_input,u32 style_input)
{
    u8 width=width_input;
    u8 style=style_input;
    u8 tokens[DECIMAL_TOKEN_BUFFER_BYTES];
    u16 zero;
    u8 index;
    u32 code;

    tokens[DECIMAL_TOKEN_TERMINATOR_OFFSET]=0;
    code=DECIMAL_ZERO_GLYPH_CODE;
    for (index=0;index<=DECIMAL_LAST_PAIR_INDEX || index<width;index++) {
        tokens[ENCODED_GLYPH_BYTES*(DECIMAL_LAST_PAIR_INDEX-index)]=code>>8;
        tokens[ENCODED_GLYPH_BYTES*(DECIMAL_LAST_PAIR_INDEX-index)+1]=number%10+code;
        number/=10;
        if (number==0) break;
    }
    ProcessEncodedTextStream(context,(u32)output+((width-index-1)<<DECIMAL_CELL_BYTE_SHIFT),
                             tokens+ENCODED_GLYPH_BYTES*(DECIMAL_LAST_PAIR_INDEX-index),style,1);
    if (index<width-1) {
        zero=0;
        BiosCpuSetHalfwordView(&zero,output,
             (((width-index-1)<<DECIMAL_CELL_HALFWORD_SHIFT)&BIOS_CPU_SET_COUNT_MASK)|BIOS_CPU_SET_SOURCE_FIXED);
    }
}
