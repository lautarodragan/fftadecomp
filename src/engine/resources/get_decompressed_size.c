/* Byte-identical upstream C import: c9e042201cbff2afeb0108cda849e8eb036ee382.
 * Linkage aliases only; no emitted instructions or helper implementations. */

#define GetDecompressedSize GetDecompressedSize
#include "ffta/types.h"

/* 0x0800588C-0x080058A4: 24 bytes. */
u32 GetDecompressedSize(const u8 *bytes)
{
    u32 value = (u32)bytes[0] << 24;

    value |= (u32)bytes[1] << 16;
    value |= (u32)bytes[2] << 8;
    value |= (u32)bytes[3];
    return value;
}
