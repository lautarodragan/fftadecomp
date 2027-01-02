/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/0801E2A4.c
 * Original SHA-256: 6a512466903516cfb2e7b792f0839433e2330c5bc078a43e58e820d9e45333d1
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
/* 0x0801E2A4 ShowMapLayers */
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

static inline void SetUp(u8 background, u8 tilemap_size, u8 priority, s16 x, s16 y, u32 tiles,
                         u32 tilemap)
{
    u16 sizes[4];
    u16 priorities[4];
    BackgroundInfos infos;
    BackgroundInfo *info;

    memcpy(sizes, gTilemapSizeBits, sizeof(sizes));
    memcpy(priorities, gPriorityBits, sizeof(priorities));
    infos = gBackgroundInfos;
    {
        u32 tilemap_bits = GetMapBaseBits(tilemap);
        u32 tile_bits = GetTileBaseBits(tiles);
        u32 control = sizes[tilemap_size];

        control |= tilemap_bits;
        control |= tile_bits;
        control |= priorities[priority];
        SetBackgroundControl(control, background);
    }
    SetBackgroundScrollX(x, background);
    SetBackgroundScrollY(y, background);
    info = infos.background[background];
    info->width = gTilemapWidths[tilemap_size] >> 3;
    info->height = gTilemapHeights[tilemap_size] >> 3;
    info->tiles = tiles;
    info->tilemap = tilemap;
}

void ShowMapLayers(void)
{
    u16 x = gMapView.camera_x - gMapView.origin_x;
    u16 y = gMapView.camera_y - gMapView.origin_y;

    if ((gMapView.front_background >> 7) != 1)
        SetUp(gMapView.front_background, gMapView.tilemap_size, gMapView.front_priority, x, y,
              (u32)gMapView.tile_vram, (u32)gMapView.front_vram);
    if ((gMapView.back_background >> 7) != 1)
        SetUp(gMapView.back_background, gMapView.tilemap_size, gMapView.back_priority, x, y,
              (u32)gMapView.tile_vram, (u32)gMapView.back_vram);
}
