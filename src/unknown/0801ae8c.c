/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ee15e50544c499f1d3c7656af3908184ba3c83e1
 * Original file: src/0801AE8C.c
 * Original SHA-256: 412bd92269efcd7950d967e86c80e0360bcec04fe3eab85ec27a0de8364b6047
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 * Adaptation: include paths pinned under include/abi/upstream/shubshub/pin-ee15e505.
 */
#include "abi/upstream/shubshub/pin-ee15e505/ffta.h"

typedef struct {
    u8 unknown_00[0x2C];
    u16 flags;
} State0801AE8C;

extern State0801AE8C g_state_02007F40;

/* Complete [0x0801AE8C, 0x0801AE9C): 16 bytes, 6 instructions. */
u32 func_0801AE8C(void)
{
    return (g_state_02007F40.flags >> 12) & 1;
}
