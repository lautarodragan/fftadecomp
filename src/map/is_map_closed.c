/* Contributed by gg; original source and attribution follow. */
/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ece7856b4816550174d46a7e6e9b246a5a70a54c
 * Original file: src/0801D928.c
 * Original SHA-256: d85c2e02bf3b535ce26d54a4e3235167e3f8db1c9ed33cc490d9c9d4fe4a0be0
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred. Local verification recorded in data/upstream-imports.json.
 */
/* 0x0801AE48 IsMapClosed */
#include "map/map.h"

u32 IsMapClosed(void)
{
    return (gMapView.flags >> 13) & 1;
}
