/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ee15e50544c499f1d3c7656af3908184ba3c83e1
 * Original file: src/08007234.c
 * Original SHA-256: c060a8962dfcab1b9f0e167b2b4a0f897e1bd4b4d3c0a7727d5bb4159360b5b4
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 * Adaptation: include paths pinned under include/abi/upstream/shubshub/pin-ee15e505.
 */
#include "abi/upstream/shubshub/pin-ee15e505/ffta.h"

/* Complete [0x08007234, 0x08007242): 14 bytes, 7 instructions. */
s16 func_08007234(s16 first, s16 second)
{
    return (first * second) >> 16;
}
