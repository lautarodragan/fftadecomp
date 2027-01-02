/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ee15e50544c499f1d3c7656af3908184ba3c83e1
 * Original file: src/0801E458.c
 * Original SHA-256: dd324d959822349b241b74ba3e38d7d15f9d5718eb309b86ecf35e9f928e4242
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 * Adaptation: include paths pinned under include/abi/upstream/shubshub/pin-ee15e505.
 */
/* 0x0801E458 SetUpBackground */
#include "map/map.h"

extern void SetBackgroundScrollX(s16 x, u8 background);
extern void SetBackgroundScrollY(s16 y, u8 background);

extern u32 GetMapBaseBits(u32 tilemap);
extern u32 GetTileBaseBits(u32 tiles);
extern void SetBackgroundControl(u16 control, u8 background);
extern void *memcpy(void *destination, const void *source, u32 size);

/* What the display code knows about each background. */
typedef struct {
    u8 unknown_00[12];
    u8 width;               /* tiles */
    u8 height;
    u8 unknown_0e[2];
    u32 tiles;
    u32 tilemap;
} BackgroundInfo;

typedef struct {
    BackgroundInfo *background[4];
} BackgroundInfos;

extern const u16 gTilemapSizeBits[];
extern const u16 gPriorityBits[];
extern const BackgroundInfos gBackgroundInfos;
extern const u16 gTilemapWidths[];
extern const u16 gTilemapHeights[];

/* tiles and tilemap: addresses in VRAM. */
void SetUpBackground(u8 background, u8 tilemap_size, u8 priority, s16 x, s16 y, u32 tiles,
                     u32 tilemap)
{
    u16 sizes[4];
    u16 priorities[4];
    BackgroundInfos infos;
    BackgroundInfo *info;
    u32 control;
    u32 tile_bits;

    memcpy(sizes, gTilemapSizeBits, sizeof(sizes));
    memcpy(priorities, gPriorityBits, sizeof(priorities));
    infos = gBackgroundInfos;
    control = GetMapBaseBits(tilemap);
    tile_bits = GetTileBaseBits(tiles);
    control |= sizes[tilemap_size];
    SetBackgroundControl(control | tile_bits | priorities[priority], background);
    SetBackgroundScrollX(x, background);
    SetBackgroundScrollY(y, background);

    info = infos.background[background];
    info->width = gTilemapWidths[tilemap_size] >> 3;
    info->height = gTilemapHeights[tilemap_size] >> 3;
    info->tiles = tiles;
    info->tilemap = tilemap;
}
