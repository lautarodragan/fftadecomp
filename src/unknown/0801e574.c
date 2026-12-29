/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ee15e50544c499f1d3c7656af3908184ba3c83e1
 * Original file: src/0801E574.c
 * Original SHA-256: 639e855570cc3407b92f392787a494d2709fecca8d7a17b64e6b4babf977324e
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 * Adaptation: include paths pinned under include/abi/upstream/shubshub/pin-ee15e505.
 */
#include "abi/upstream/shubshub/pin-ee15e505/ffta.h"

typedef struct {
    u8 unknown_00[0x1C];
    u8 first;
    u8 second;
} State0801E574;

extern State0801E574 g_state_02007F40;

/* Complete [0x0801E574, 0x0801E580): 12 bytes, 4 instructions. */
void func_0801E574(u8 first, u8 second)
{
    g_state_02007F40.first = first;
    g_state_02007F40.second = second;
}
