/* 0x08013BC0 RoundUpToMultiple */
#include "ffta/types.h"

u32 RoundUpToMultiple(u16 value, u16 multiple)
{
    u32 remainder = (u16)(value % multiple);
    u32 result;

    if (remainder)
        result = (u16)(value + multiple - remainder);
    else
        result = value;
    return result;
}
