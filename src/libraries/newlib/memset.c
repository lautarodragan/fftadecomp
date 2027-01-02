/* 0x08144460 memset */
/* Byte-identical upstream C import: c9e042201cbff2afeb0108cda849e8eb036ee382.
 * Linkage aliases only; no emitted instructions or helper implementations. */

#define memset memset
#include "ffta/types.h"

void *memset(void *destination, s32 value, u32 length)
{
    u8 *bytes = destination;

    if (length > 3 && ((u32)bytes & 3) == 0) {
        u32 *words = (u32 *)bytes;
        u32 fill;

        value &= 0xFF;
        fill = (value << 8) | value;
        fill |= fill << 16;
        while (length > 15) {
            *words++ = fill;
            *words++ = fill;
            *words++ = fill;
            *words++ = fill;
            length -= 16;
        }
        while (length > 3) {
            *words++ = fill;
            length -= 4;
        }
        bytes = (u8 *)words;
    }
    while (length-- > 0) {
        *bytes++ = value;
    }
    return destination;
}
