/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ece7856b4816550174d46a7e6e9b246a5a70a54c
 * Original file: src/0801B7F8.c
 * Original SHA-256: 0eec98a873d5449ddb0f1e75af8415567fad2afe5bd31dbbe8c71aa907f58bf6
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred. Local verification recorded in data/upstream-imports.json.
 * Local adaptation: hex dump removed from a comment.
 */
/* 0x0801B7F8 DrawMapTilemapByDma */
#include "map/map.h"

void DrawMapTilemapByDma(MapTilemapLayout *layout, void *front_vram, void *back_vram, void *front,
                         void *back, u8 dma)
{
    DrawMapTilemap(layout, front_vram, back_vram, front, back, dma);
}
