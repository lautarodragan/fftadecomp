/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ee15e50544c499f1d3c7656af3908184ba3c83e1
 * Original file: src/081339A8.c
 * Original SHA-256: 527337bea86ec4150562c18ba93d29af4bb2ba501a685b17ac3058e5b72a506d
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 * Adaptation: include paths pinned under include/abi/upstream/shubshub/pin-ee15e505.
 * It replaces a local reconstruction that needed register asm pins or empty
 * asm barriers.
 */
#include "abi/upstream/shubshub/pin-ee15e505/ffta.h"

typedef struct {
    u8 flags[12];
} BitRecord;

extern BitRecord g_table_0852790C[];

u8 func_08131DA4(u8 *flags, s32 index, u8 second);

u8 func_081339A8(u32 recordIndex, s32 bitIndex, u8 second)
{
    return func_08131DA4(g_table_0852790C[recordIndex].flags, bitIndex, second);
}
