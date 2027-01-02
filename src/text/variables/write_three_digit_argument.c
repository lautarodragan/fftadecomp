/* 0x08019740 WriteThreeDigitArgument */
#include "text/text_variables.h"

extern u16 WriteZeroPaddedNumber(void *destination, u32 number, u32 digits);

u32 WriteThreeDigitArgument(u8 *output)
{
    WriteZeroPaddedNumber(output, gTextContext.number_0e, 3);
    return 0;
}
