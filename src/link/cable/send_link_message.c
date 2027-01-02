/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 11946243ba373da48154ed04cb3bb31e52dad97b
 * Original file: src/08003E88.c
 * Original SHA-256: b2b7c3c6c41a04d5329f913300c7cf8f0834c84194789c4cfd04192f0082ee76
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred.
 */
#include "abi/interfaces/08001fec_bindings.h"

extern u8 gLink[];
extern u16 gLinkMessageOut;
extern u8 data_03002B52[];
extern void CpuSet(const void *source, void *destination, u32 control);
extern u32 strlen(const void *input);

u32 SendLinkMessage(const u8 *input)
{
    u8 *destination = data_03002B52;
    u16 zero;
    s32 index;

    if (gLink[0x124] != 1)
        return 0;
    gLink[0x124] = 2;
    zero = 0;
    CpuSet(&zero, destination, 0x01000006);
    *((u16 *)destination - 1) =
        strlen(input) > 11 ? 12 : strlen(input);
    for (index = 0; index < gLinkMessageOut; ++index)
        *destination++ = *input++;
    gLink[0x124] = 10;
    return 1;
}
