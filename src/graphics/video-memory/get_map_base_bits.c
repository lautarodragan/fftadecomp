/* Byte-identical upstream C import: c9e042201cbff2afeb0108cda849e8eb036ee382.
 * Linkage aliases only; no emitted instructions or helper implementations. */

#define GetMapBaseBits GetMapBaseBits
#include "ffta/types.h"

/* 0x08003A74-0x08003A80: 12 bytes. */
u16 GetMapBaseBits(u32 packed)
{
    return (packed >> 3) & 0x1F00;
}
