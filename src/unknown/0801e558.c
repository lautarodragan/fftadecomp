/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ee15e50544c499f1d3c7656af3908184ba3c83e1
 * Original file: src/0801E558.c
 * Original SHA-256: f92f397a9c2f68826eaaa72c6422f5284d591a6e382e33075e9f4de659d40c4e
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 * Adaptation: include paths pinned under include/abi/upstream/shubshub/pin-ee15e505.
 */
#include "abi/upstream/shubshub/pin-ee15e505/ffta.h"

typedef struct {
    u8 unknown_00[2];
    u8 first_mode;
    u8 second_mode;
} LayerState0801E558;

extern LayerState0801E558 g_state_02007F40;

/* Complete [0x0801E558, 0x0801E564): 12 bytes, 4 instructions. */
void func_0801E558(u8 first_mode, u8 second_mode)
{
    g_state_02007F40.first_mode = first_mode;
    g_state_02007F40.second_mode = second_mode;
}
