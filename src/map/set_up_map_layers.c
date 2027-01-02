/* Imported from https://github.com/shubshub/fftadecomp; commit e1149cf7e771448e8d531abeded13923916237fc; src/0801E204.c; SHA256 5feef4cd07175a2e787fec4dc27e61dd07c9a187dc9df36c7019ee23fe8d079e; upstream contributors; original notices retained; no additional license grant inferred. Local adaptation: hex dump removed from a comment. */
/* 0x0801E204 SetUpMapLayers */
#include "map/map.h"

extern u16 GetMapBaseBits(u32 tilemap);
extern u16 GetTileBaseBits(u32 tiles);
extern void SetBackgroundControl(u16 control, u8 background);
extern void SetMapTilemapSize(u8 size);

static inline void SetBackgrounds(u8 front, u8 back)
{
    gMapView.front_background = front;
    gMapView.back_background = back;
}

static inline void SetPriorities(u8 front, u8 back)
{
    gMapView.front_priority = front;
    gMapView.back_priority = back;
}

static inline void SetVram(u32 tiles, u32 front, u32 back)
{
    gMapView.tile_vram = (void *)tiles;
    gMapView.front_vram = (void *)front;
    gMapView.back_vram = (void *)back;
}

static inline void SetPaletteRange(u8 first, u8 count)
{
    gMapView.first_palette = first;
    gMapView.palette_count = count;
}

static inline void SetEmptyTile(u16 tile)
{
    gMapView.empty_tile = tile;
}

void SetUpMapLayers(void)
{
    SetBackgrounds(1, 0);
    SetPriorities(2, 3);
    SetMapTilemapSize(1);
    SetBackgroundControl(GetMapBaseBits(0x06007000) | GetTileBaseBits(0x06000000) | 2, 1);
    SetBackgroundControl(GetMapBaseBits(0x06006000) | GetTileBaseBits(0x06000000) | 3, 0);
    SetVram(0x06000000, 0x06007000, 0x06006000);
    SetPaletteRange(0, 8);
    SetEmptyTile(0);
}
