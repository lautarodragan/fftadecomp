/* 0x08019480 WriteMissionNumber */
#include "text/text_variables.h"

u32 WriteMissionNumber(u8 *output)
{
    WriteNumber(output, gTextContext.number_0c);
    return 0;
}
