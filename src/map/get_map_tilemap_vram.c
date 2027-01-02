/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ece7856b4816550174d46a7e6e9b246a5a70a54c
 * Original file: src/0801E6B4.c
 * Original SHA-256: 5d81580067d30f88b3b4780cc6ee4a7bbfa2889f8f6a03fc1f66387945f6d4b5
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred. Local verification recorded in data/upstream-imports.json.
 * Local adaptation: hex dump removed from a comment.
 */
/* 0x0801E6B4 GetMapTilemapVram */
#include "map/map.h"

void *GetMapTilemapVram(u8 back)
{
    if (back)
        return gMapView.back_vram;
    return gMapView.front_vram;
}
