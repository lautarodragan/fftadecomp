/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ee15e50544c499f1d3c7656af3908184ba3c83e1
 * Original file: src/08011180.c
 * Original SHA-256: 48305265035be54bda36a28ff384eccbe47089abdec7cb00d4138df78f4843d9
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 * Adaptation: include paths pinned under include/abi/upstream/shubshub/pin-ee15e505.
 */
#include "abi/upstream/shubshub/pin-ee15e505/ffta.h"

typedef struct {
    u8 unknown_00[0x14];
    u16 field_14;
} Struct08011180;

/* Complete [0x08011180, 0x08011188): 8 bytes, 4 instructions. */
u8 IsSpriteVisible(const Struct08011180 *item)
{
    return !(item->field_14 & 1);
}
