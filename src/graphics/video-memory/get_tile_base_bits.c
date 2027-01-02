/* Byte-identical upstream C import: c9e042201cbff2afeb0108cda849e8eb036ee382.
 * Linkage aliases only; no emitted instructions or helper implementations. */

#define GetTileBaseBits GetTileBaseBits
#include "ffta/types.h"

/* 0x08003A80-0x08003A88: 8 bytes. */
u32 GetTileBaseBits(u32 packed)
{
    return (packed >> 12) & 0x0C;
}
