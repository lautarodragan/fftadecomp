/* Contributed by gg; original source and attribution follow. */
/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ece7856b4816550174d46a7e6e9b246a5a70a54c
 * Original file: src/0801AE20.c
 * Original SHA-256: c05500c24899fdaf5af1108e5de06d5b7e05b648512771995ac543028764c7c9
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred. Local verification recorded in data/upstream-imports.json.
 */
/* 0x0801AE34 CloseMap */
#include "map/map.h"

void CloseMap(void)
{
    gMapView.flags |= MAP_CLOSE;
}
