/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/0801E2A4.c
 * Original SHA-256: 6a512466903516cfb2e7b792f0839433e2330c5bc078a43e58e820d9e45333d1
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
#include "abi/upstream/shubshub/ffta.h"

// Target: complete [0x0801E2A4, 0x0801E458), 436 bytes, 218 instructions.
typedef struct {
    u8 unknown_00[0xC];
    u8 tile_x;
    u8 tile_y;
    u8 unknown_0E[2];
    u32 source_a;
    u32 source_b;
} Layer;

typedef struct {
    u8 layer_a;
    u8 layer_b;
    u8 offset_a;
    u8 offset_b;
    u8 index;
    u8 unknown_05[0xB];
    u32 source_a;
    u32 source_b;
    u32 source_c;
    u8 unknown_1C[8];
    s16 x;
    s16 y;
    s16 base_x;
    s16 base_y;
} Camera;

extern Camera gMapView;
extern const u8 gTilemapSizeBits[];
extern const u8 gPriorityBits[];
typedef struct { Layer *v[4]; } Layers;
extern const Layers gBackgroundInfos;
extern const u16 gTilemapWidths[];
extern const u16 gTilemapHeights[];
extern void *memcpy(void *destination, const void *source, u32 bytes);
extern void SetBackgroundControl(u16 control, u8 layer);
extern void SetBackgroundScrollX(s16 offset, u8 layer);
extern void SetBackgroundScrollY(s16 offset, u8 layer);
extern u32 GetMapBaseBits(u32 packed);
extern u32 GetTileBaseBits(u32 packed);

static inline void place(u8 layer, u8 index, u8 offset, s16 x, s16 y, u32 a, u32 b)
{
    u16 sizes[4];
    u16 modes[4];
    Layers layers;
    Layer *l;

    memcpy(sizes, gTilemapSizeBits, sizeof(sizes));
    memcpy(modes, gPriorityBits, sizeof(modes));
    layers = gBackgroundInfos;
    {
    u32 p = GetMapBaseBits(b);
    u32 q = GetTileBaseBits(a);
    u32 c = sizes[index];
    c |= p;
    c |= q;
    c |= modes[offset];
    SetBackgroundControl(c, layer);
    }
    SetBackgroundScrollX(x, layer);
    SetBackgroundScrollY(y, layer);
    l = layers.v[layer];
    l->tile_x = gTilemapWidths[index] >> 3;
    l->tile_y = gTilemapHeights[index] >> 3;
    l->source_a = a;
    l->source_b = b;
}

void ShowMapLayers(void)
{
    u16 dx = gMapView.x - gMapView.base_x;
    u16 dy = gMapView.y - gMapView.base_y;

    if ((gMapView.layer_a >> 7) != 1)
        place(gMapView.layer_a, gMapView.index, gMapView.offset_a, dx, dy,
              gMapView.source_a, gMapView.source_b);
    if ((gMapView.layer_b >> 7) != 1)
        place(gMapView.layer_b, gMapView.index, gMapView.offset_b, dx, dy,
              gMapView.source_a, gMapView.source_c);
}
