/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ee15e50544c499f1d3c7656af3908184ba3c83e1
 * Original file: src/0801E558.c
 * Original SHA-256: f92f397a9c2f68826eaaa72c6422f5284d591a6e382e33075e9f4de659d40c4e
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 * Adaptation: include paths pinned under include/abi/upstream/shubshub/pin-ee15e505.
 */
/* 0x0801E558 SetMapPriorities */
#include "map/map.h"

void SetMapPriorities(u8 front, u8 back)
{
    gMapView.front_priority = front;
    gMapView.back_priority = back;
}
