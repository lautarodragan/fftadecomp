/* Byte-identical upstream C import: c9e042201cbff2afeb0108cda849e8eb036ee382.
 * Linkage aliases only; no emitted instructions or helper implementations.
 * Local adaptation: hex dump removed from a comment. */

#define GetAllocationSize GetAllocationSize
/* 0x0800717C - 16 bytes
 */
#include "ffta/types.h"

u32 GetAllocationSize(void *owner, const u8 *payload)
{
    const u8 *block = payload - 12;
    u32 low = block[6];
    u32 size = (block[7] << 8) | low;

    return size * 4 - 12;
}

