/* Contributed by gg; original source and attribution follow. */
/* Upstream import provenance: https://github.com/shubshub/fftadecomp
 * Commit: c9e042201cbff2afeb0108cda849e8eb036ee382
 * Original file: src/0801E610.c
 * Adapted to local symbol bindings; original authorship/notices retained.
 * No additional license grant inferred. See data/upstream-imports.json.
 * Local adaptation: disassembly listing removed from a comment.
 */
/* Adapted upstream C, submitted by gg: c9e042201cbff2afeb0108cda849e8eb036ee382.
 * Linkage aliases only; no emitted instructions or helper implementations. */
/* 0x0801E6D4 GetMapPaletteRange */
#include "map/map.h"

void GetMapPaletteRange(u8 *first, u8 *count)
{
    MapView *view = &gMapView;

    *first = view->first_palette;
    *count = view->palette_count;
}
