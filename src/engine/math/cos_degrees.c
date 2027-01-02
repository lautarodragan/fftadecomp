/* 0x08007A74 CosDegrees */
/* Byte-identical upstream C import: c9e042201cbff2afeb0108cda849e8eb036ee382.
 * Linkage aliases only; no emitted instructions or helper implementations. */

#define CosDegrees CosDegrees
#include "ffta/types.h"

s16 SinDegrees(s16 angle);

s16 CosDegrees(s16 angle)
{
    return SinDegrees(angle + 90);
}
