/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ee15e50544c499f1d3c7656af3908184ba3c83e1
 * Original file: src/0801AD54.c
 * Original SHA-256: 6edde6f15525230fc45700cd2009e1823e21866da3779ad47cb5b1751dc6bd1b
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 * Adaptation: include paths pinned under include/abi/upstream/shubshub/pin-ee15e505.
 */
#include "abi/upstream/shubshub/pin-ee15e505/ffta.h"

typedef struct {
    u8 unknown_00[0x29];
    u8 unknown_29;
} State0801AD54;

extern State0801AD54 gMapGrid;

/* Complete [0x0801AD54, 0x0801AD60): 12 bytes, 4 instructions. */
void SetMapVariant(u8 value)
{
    gMapGrid.unknown_29 = value;
}
