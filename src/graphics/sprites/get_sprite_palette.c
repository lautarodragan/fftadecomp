/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ee15e50544c499f1d3c7656af3908184ba3c83e1
 * Original file: src/08011148.c
 * Original SHA-256: 74010367d437f0cccfce2dece75fbb069af51ffece0844b889390cfbeda2830d
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 * Adaptation: include paths pinned under include/abi/upstream/shubshub/pin-ee15e505.
 */
#include "abi/upstream/shubshub/pin-ee15e505/ffta.h"

typedef struct {
    u8 unknown_00[0x2B];
    u8 field_2b;
} Struct08011148;

/* Complete [0x08011148, 0x0801114E): 6 bytes, 3 instructions. */
u8 GetSpritePalette(const Struct08011148 *object)
{
    return object->field_2b;
}
