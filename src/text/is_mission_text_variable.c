/* 0x08013BEC IsMissionTextVariable */
#include "text/text.h"

/* The codes of ExpandMissionTextVariable. The others stay in the text until it is
 * printed. */
u8 IsMissionTextVariable(u8 code)
{
    u8 result = 0;

    if (code == 0x80 || code == 0x87 || code == 0x13 || code == 0x89 ||
        code == 0x55 || code == 0x56 || (u8)(code - 0x90) <= 0xAC - 0x90)
        result = 1;
    return result;
}
