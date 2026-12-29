/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ee15e50544c499f1d3c7656af3908184ba3c83e1
 * Original file: src/0801E564.c
 * Original SHA-256: 323660468c00a29100e86b80e6dcf2b4e1cb50c7aca96cd155ee495629f7059e
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 * Adaptation: include paths pinned under include/abi/upstream/shubshub/pin-ee15e505.
 */
#include "abi/upstream/shubshub/pin-ee15e505/ffta.h"

typedef struct {
    u8 unknown_00[0x10];
    void *resource;
    u16 *first_tilemap;
    u16 *second_tilemap;
} LayerState0801E564;

extern LayerState0801E564 g_state_02007F40;

/* Complete [0x0801E564, 0x0801E574): 16 bytes, 5 instructions. */
void func_0801E564(void *resource, u16 *first_tilemap, u16 *second_tilemap)
{
    g_state_02007F40.resource = resource;
    g_state_02007F40.first_tilemap = first_tilemap;
    g_state_02007F40.second_tilemap = second_tilemap;
}
