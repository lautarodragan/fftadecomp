/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ee15e50544c499f1d3c7656af3908184ba3c83e1
 * Original file: src/0801DC18.c
 * Original SHA-256: 0ccadffa63ac913ec33a53335a3ede5ee75fa216eeb03f99f69922c3a22f2cc0
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 * Adaptation: include paths pinned under include/abi/upstream/shubshub/pin-ee15e505.
 */
#include "abi/upstream/shubshub/pin-ee15e505/ffta.h"

typedef struct {
    u8 unknown_00[0x12];
    u16 selector;
} TransferState0801DC18;

extern TransferState0801DC18 data_02007F10;

/* Complete [0x0801DC18, 0x0801DC24): 12 bytes, 3 instructions. */
u16 func_0801DC18(void)
{
    return data_02007F10.selector;
}
