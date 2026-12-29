/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ee15e50544c499f1d3c7656af3908184ba3c83e1
 * Original file: src/0801E668.c
 * Original SHA-256: 03e0e4c320bc6128caa58a3d13bcf4fdf8e7671728a9585aca2d6abc014974c3
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 * Adaptation: include paths pinned under include/abi/upstream/shubshub/pin-ee15e505.
 */
#include "abi/upstream/shubshub/pin-ee15e505/ffta.h"

typedef struct {
    u8 unknown_00[4];
    u8 format;
} State0801E668;

extern State0801E668 g_state_02007F40;

/* Complete [0x0801E668, 0x0801E674): 12 bytes, 3 instructions. */
u8 func_0801E668(void)
{
    return g_state_02007F40.format;
}
