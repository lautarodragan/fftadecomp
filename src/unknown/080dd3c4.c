/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ee15e50544c499f1d3c7656af3908184ba3c83e1
 * Original file: src/080DD3C4.c
 * Original SHA-256: 120238f091a55e70977f37c7964a299e8694b0565ab8ba21f2270ec333aa6719
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 * Adaptation: include paths pinned under include/abi/upstream/shubshub/pin-ee15e505.
 * It replaces a local reconstruction that needed register asm pins or empty
 * asm barriers.
 */
#include "abi/upstream/shubshub/pin-ee15e505/ffta.h"

/* 0x080DD3C4..0x080DD3EE: 42 bytes. */
extern u8 func_080DD3F0(void **destination);
extern u8 func_080DD434(void **destination);

u8 func_080DD3C4(void **destination)
{
    u32 count = func_080DD3F0(destination);
    count += func_080DD434(destination + count);
    return count;
}
