/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ee15e50544c499f1d3c7656af3908184ba3c83e1
 * Original file: src/080C84C0.c
 * Original SHA-256: 08f40cb9c4174b571a92f2f565ed09e39464425e248926c3b97e7e0cd361e5a7
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 * Adaptation: include paths pinned under include/abi/upstream/shubshub/pin-ee15e505.
 * It replaces a local reconstruction that needed register asm pins or empty
 * asm barriers.
 */
#include "abi/upstream/shubshub/pin-ee15e505/ffta.h"

u8 func_080C84C0(const void *object)
{
    const u8 *record = object;
    u8 result = 0;

    if (record != 0 &&
        (record[4] == 0x52 || record[4] == 0x54 || record[4] == 0x53 ||
         record[4] == 0x1E || record[4] == 0x1F ||
         (u8)(record[4] - 0x39) <= 0x0D))
        result = 1;
    return result;
}
