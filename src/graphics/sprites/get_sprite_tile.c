/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ee15e50544c499f1d3c7656af3908184ba3c83e1
 * Original file: src/08011154.c
 * Original SHA-256: 823ba6c1c57e160c1df654485a7eaf1227ba90183201abfc8c6b3d2c2fa72c1e
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 * Adaptation: include paths pinned under include/abi/upstream/shubshub/pin-ee15e505.
 */
#include "abi/upstream/shubshub/pin-ee15e505/ffta.h"

typedef struct {
    u8 unknown_00[0x2C];
    s16 field_2c;
} Struct08011154;

/* Complete [0x08011154, 0x0801115A): 6 bytes, 3 instructions. */
s16 GetSpriteTile(const Struct08011154 *object)
{
    return object->field_2c;
}
