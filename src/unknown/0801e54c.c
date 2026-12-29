/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ee15e50544c499f1d3c7656af3908184ba3c83e1
 * Original file: src/0801E54C.c
 * Original SHA-256: 490dbc6e40b99e61c3f403cbeb20caaa5d073de23e4196f693008c7072263ea3
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 * Adaptation: include paths pinned under include/abi/upstream/shubshub/pin-ee15e505.
 */
#include "abi/upstream/shubshub/pin-ee15e505/ffta.h"

typedef struct {
    u8 first_layer;
    u8 second_layer;
} LayerState0801E54C;

extern LayerState0801E54C g_state_02007F40;

/* Complete [0x0801E54C, 0x0801E558): 12 bytes, 4 instructions. */
void func_0801E54C(u8 first_layer, u8 second_layer)
{
    g_state_02007F40.first_layer = first_layer;
    g_state_02007F40.second_layer = second_layer;
}
