/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ee15e50544c499f1d3c7656af3908184ba3c83e1
 * Original file: src/080C486C.c
 * Original SHA-256: 7d62d9e0c0644194716b0d83f5d228970005a57161126fe70c67bf9e95b2f86b
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 * Adaptation: include paths pinned under include/abi/upstream/shubshub/pin-ee15e505.
 * It replaces a local reconstruction that needed register asm pins or empty
 * asm barriers.
 */
#include "abi/upstream/shubshub/pin-ee15e505/ffta.h"

typedef struct {
    u32 value;
    u8 unknown_04[0x324];
} Record080C486C;

// Complete [0x080C486C, 0x080C48A4): 56 bytes, 26 instructions.
s16 func_080C486C(void *object, u32 *output)
{
    u32 base = (u32)object;
    s32 index;

    for (index = 0; index < *(u16 *)(base + 0x2964); index++) {
        u32 displacement = index * sizeof(Record080C486C);
        u32 records = base + 0x5C;

        *output++ = *(u32 *)(displacement + records);
    }
    return *(s16 *)(base + 0x2964);
}
