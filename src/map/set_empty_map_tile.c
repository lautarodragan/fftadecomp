/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ee15e50544c499f1d3c7656af3908184ba3c83e1
 * Original file: src/0801E580.c
 * Original SHA-256: 3bdfa801e0fc03a7b80925b850089cf9caf1a6a5044a27f0d7344ff139f538d7
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 * Adaptation: include paths pinned under include/abi/upstream/shubshub/pin-ee15e505.
 */
#include "abi/upstream/shubshub/pin-ee15e505/ffta.h"

typedef struct {
    u8 unknown_00[0x1E];
    u16 fill_tile;
} State0801E580;

extern State0801E580 gMapView;

/* Complete [0x0801E580, 0x0801E58C): 12 bytes, 3 instructions. */
void SetEmptyMapTile(u16 fill_tile)
{
    gMapView.fill_tile = fill_tile;
}
