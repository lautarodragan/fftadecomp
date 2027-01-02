/* 0x081444B8 strlen */
/* Byte-identical upstream C import: c9e042201cbff2afeb0108cda849e8eb036ee382.
 * Linkage aliases only; no emitted instructions or helper implementations. */

#define strlen strlen
#include "ffta/types.h"

u32 strlen(const void *input)
{
    const u8 *bytes = input;
    const u8 *start = bytes;

    if (((u32)bytes & 3) == 0) {
        const u32 *words = (const u32 *)bytes;

        while (((*words - 0x01010101) & ~*words & 0x80808080) == 0) {
            words++;
        }
        bytes = (const u8 *)words;
    }
    while (*bytes != 0) {
        bytes++;
    }
    return bytes - start;
}
