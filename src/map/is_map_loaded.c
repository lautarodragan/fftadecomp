/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ece7856b4816550174d46a7e6e9b246a5a70a54c
 * Original file: src/0801AE10.c
 * Original SHA-256: 095f097a6e7b0beb3f7a9571aa2ecc0f1cc442da9c8ee206069ea7d926814b8c
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred. Local verification recorded in data/upstream-imports.json.
 */
/* 0x0801AE10 IsMapLoaded */
#include "map/map.h"

u32 IsMapLoaded(void)
{
    return (gMapView.flags >> 15) ^ 1;
}
