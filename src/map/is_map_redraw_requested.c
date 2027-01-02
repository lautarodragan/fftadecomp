/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ece7856b4816550174d46a7e6e9b246a5a70a54c
 * Original file: src/0801B888.c
 * Original SHA-256: de8474902509f29b56a66841b641ee10d37b445f681ee4a89f4cf284c8869d9e
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred. Local verification recorded in data/upstream-imports.json.
 */
/* 0x0801B888 IsMapRedrawRequested */
#include "map/map.h"

u32 IsMapRedrawRequested(void)
{
    return gMapView.flags & MAP_REDRAW;
}
