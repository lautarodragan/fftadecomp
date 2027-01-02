/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ee15e50544c499f1d3c7656af3908184ba3c83e1
 * Original file: src/08011110.c
 * Original SHA-256: 4314f39cd08a4f85d204398c3af07c136f0f0733d5bb88796e882d09adde64d9
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 * Adaptation: include paths pinned under include/abi/upstream/shubshub/pin-ee15e505.
 */
#include "abi/upstream/shubshub/pin-ee15e505/ffta.h"

/* Complete [0x08011110, 0x08011116): 6 bytes, 3 instructions. */
void SetSpriteColorMode(u8 *object, u8 value)
{
    object[0x27] = value;
}
