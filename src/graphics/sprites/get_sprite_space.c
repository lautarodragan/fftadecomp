/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ee15e50544c499f1d3c7656af3908184ba3c83e1
 * Original file: src/0801103C.c
 * Original SHA-256: 62a01a295da2cfd86ad13e4253b8e89a705040f5498b92caffa3cf34ec7cb553
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 * Adaptation: include paths pinned under include/abi/upstream/shubshub/pin-ee15e505.
 */
#include "abi/upstream/shubshub/pin-ee15e505/ffta.h"

/* Complete [0x0801103C, 0x08011040): 4 bytes, 2 instructions. */
u8 GetSpriteSpace(const Struct08011040 *source)
{
    return source->value;
}
