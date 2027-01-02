/* 0x0801624C WriteCharacterName */
#include "text/text.h"

extern const u8 *const gCharacterNames[];

u16 WriteCharacterName(u8 *destination, u8 character)
{
    return CopyText(destination, gCharacterNames[character]);
}
