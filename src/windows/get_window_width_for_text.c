/* 0x08013AAC GetWindowWidthForText */
#include "ffta/unsigned_types.h"

/* Preserve unsigned-byte wrap; the parent record meaning is tentative. */
u32 GetWindowWidthForText(u8 value, u16 flags)
{
    if (flags & 2)
        return value;
    return (u8)(value + 2);
}
