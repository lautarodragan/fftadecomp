/* Byte-identical upstream C import: c9e042201cbff2afeb0108cda849e8eb036ee382.
 * Linkage aliases only; no emitted instructions or helper implementations.
 * Local adaptation: hex dump removed from a comment. */

#define ReciprocalFixed16 ReciprocalFixed16
/* 0x08007258 - 24 bytes
 */
#include "ffta/types.h"

extern s32 Mod(s32 dividend, s32 divisor);

s32 ReciprocalFixed16(s32 divisor)
{
    return (s16)Mod(65536, (s16)divisor);
}
