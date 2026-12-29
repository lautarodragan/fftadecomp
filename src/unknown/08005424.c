/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ee15e50544c499f1d3c7656af3908184ba3c83e1
 * Original file: src/08005424.c
 * Original SHA-256: 7f5d3a7d6e75667236939ba54720486599d6f48a41204c7bce12769d2f729c9a
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 * Adaptation: include paths pinned under include/abi/upstream/shubshub/pin-ee15e505.
 */
#include "abi/upstream/shubshub/pin-ee15e505/ffta.h"

/* Complete [0x08005424, 0x0800543C): 24 bytes, 12 instructions. */
u32 func_08005424(const u8 *bytes)
{
    u32 value = (u32)bytes[0] << 24;
    value |= (u32)bytes[1] << 16;
    value |= (u32)bytes[2] << 8;
    value |= (u32)bytes[3];
    return value;
}
