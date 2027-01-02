/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ee15e50544c499f1d3c7656af3908184ba3c83e1
 * Original file: src/0801E668.c
 * Original SHA-256: 03e0e4c320bc6128caa58a3d13bcf4fdf8e7671728a9585aca2d6abc014974c3
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 * Adaptation: include paths pinned under include/abi/upstream/shubshub/pin-ee15e505.
 */
/* 0x0801E668 GetMapTilemapSize */
#include "map/map.h"

u8 GetMapTilemapSize(void)
{
    return gMapView.tilemap_size;
}
