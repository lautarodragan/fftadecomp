/* Byte-identical upstream C import: c9e042201cbff2afeb0108cda849e8eb036ee382.
 * Linkage aliases only; no emitted instructions or helper implementations. */

#define DivideFixed16 DivideFixed16
#include "ffta/types.h"

extern s32 Mod(s32 dividend, s32 divisor);

/* 0x08007244 - 20 bytes */
s16 DivideFixed16(s16 dividend, s16 divisor)
{
    return (s16)Mod((s32)((u32)dividend << 16), divisor);
}
