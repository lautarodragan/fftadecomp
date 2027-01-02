/* 0x08018D38 WriteNumberArgument */
#include "text/text_variables.h"

u32 WriteNumberArgument(u8 *output)
{
    WriteNumber(output, gTextContext.value.number);
    return 0;
}
