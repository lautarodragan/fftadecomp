/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ee15e50544c499f1d3c7656af3908184ba3c83e1
 * Original file: src/0801BDA4.c
 * Original SHA-256: c7c11b5ec1112f0c32fdd8b1c8879b31f592c68708b104bd5bfd943eb183e126
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 * Adaptation: include paths pinned under include/abi/upstream/shubshub/pin-ee15e505.
 */
#include "abi/upstream/shubshub/pin-ee15e505/ffta.h"

typedef struct {
    u8 unknown_00[0x3A];
    u16 speed;
} State0801BDA4;

extern State0801BDA4 g_state_02007F40;

/* Complete [0x0801BDA4, 0x0801BDB0): 12 bytes, 3 instructions. */
void func_0801BDA4(u16 speed)
{
    g_state_02007F40.speed = speed;
}
