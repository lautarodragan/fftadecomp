/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ee15e50544c499f1d3c7656af3908184ba3c83e1
 * Original file: src/08011108.c
 * Original SHA-256: c52646913e0d0128e9b3da9b45fc58781c84b7e14f2f23c021808f9d55dd83e2
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 * Adaptation: include paths pinned under include/abi/upstream/shubshub/pin-ee15e505.
 */
#include "abi/upstream/shubshub/pin-ee15e505/ffta.h"

/* Complete [0x08011108, 0x0801110E): 6 bytes, 3 instructions. */
void SetSpriteMosaic(u8 *object, u8 value)
{
    object[0x26] = value;
}
