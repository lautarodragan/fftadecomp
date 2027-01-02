/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ee15e50544c499f1d3c7656af3908184ba3c83e1
 * Original file: src/0801AE8C.c
 * Original SHA-256: 412bd92269efcd7950d967e86c80e0360bcec04fe3eab85ec27a0de8364b6047
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 * Adaptation: include paths pinned under include/abi/upstream/shubshub/pin-ee15e505.
 */
/* 0x0801AE8C IsMapPaused */
#include "map/map.h"

u32 IsMapPaused(void)
{
    return (gMapView.flags >> 12) & 1;
}
