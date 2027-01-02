/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ee15e50544c499f1d3c7656af3908184ba3c83e1
 * Original file: src/0801E54C.c
 * Original SHA-256: 490dbc6e40b99e61c3f403cbeb20caaa5d073de23e4196f693008c7072263ea3
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 * Adaptation: include paths pinned under include/abi/upstream/shubshub/pin-ee15e505.
 */
/* 0x0801E54C SetMapBackgrounds */
#include "map/map.h"

void SetMapBackgrounds(u8 front, u8 back)
{
    gMapView.front_background = front;
    gMapView.back_background = back;
}
