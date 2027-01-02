/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ee15e50544c499f1d3c7656af3908184ba3c83e1
 * Original file: src/0801E564.c
 * Original SHA-256: 323660468c00a29100e86b80e6dcf2b4e1cb50c7aca96cd155ee495629f7059e
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 * Adaptation: include paths pinned under include/abi/upstream/shubshub/pin-ee15e505.
 */
/* 0x0801E564 SetMapVram */
#include "map/map.h"

void SetMapVram(void *tiles, void *front, void *back)
{
    gMapView.tile_vram = tiles;
    gMapView.front_vram = front;
    gMapView.back_vram = back;
}
