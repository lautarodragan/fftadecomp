/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/0801E6A8.c
 * Original SHA-256: 2bc140a690d7c89547c6296d77d81ee8338cf9be89916f4e1a3326b538f0e815
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 * Local adaptation: hex dump removed from a comment.
 */
/* 0x0801E6A8 GetMapTileVram */
#include "map/map.h"

void *GetMapTileVram(void)
{
    return gMapView.tile_vram;
}
