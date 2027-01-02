/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ee15e50544c499f1d3c7656af3908184ba3c83e1
 * Original file: src/0801E458.c
 * Original SHA-256: dd324d959822349b241b74ba3e38d7d15f9d5718eb309b86ecf35e9f928e4242
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 * Adaptation: include paths pinned under include/abi/upstream/shubshub/pin-ee15e505.
 */
#include "abi/upstream/shubshub/pin-ee15e505/ffta.h"

// Target: complete [0x0801E458, 0x0801E54C), 244 bytes, 105 instructions.

typedef struct {
    u8 unknown_00[0x0C];
    u8 width;
    u8 height;
    u8 unknown_0E[2];
    u32 tiles;
    u32 palette;
} Layer0801E458;

typedef struct {
    Layer0801E458 *layers[4];
} Layers0801E458;

extern const u16 gTilemapSizeBits[];
extern const u16 gPriorityBits[];
extern const Layers0801E458 gBackgroundInfos;
extern u16 gTilemapWidths[];
extern u16 gTilemapHeights[];
extern void *memcpy(void *destination, const void *source, u32 byte_count);
extern u32 GetMapBaseBits(u32 packed);
extern u32 GetTileBaseBits(u32 packed);
extern void SetBackgroundControl(u16 control, u8 layer);
extern void SetBackgroundScrollX(s16 offset, u8 layer);
extern void SetBackgroundScrollY(s16 offset, u8 layer);

void SetUpBackground(u8 layer, u8 size, u8 priority, s16 x, s16 y,
                   u32 tiles, u32 palette)
{
    u16 sizes[4];
    u16 priorities[4];
    Layers0801E458 layers;
    Layer0801E458 *state;
    u32 attributes;
    u32 character;

    memcpy(sizes, gTilemapSizeBits, sizeof(sizes));
    memcpy(priorities, gPriorityBits, sizeof(priorities));
    layers = gBackgroundInfos;
    attributes = GetMapBaseBits(palette);
    character = GetTileBaseBits(tiles);
    attributes |= sizes[size];
    SetBackgroundControl(attributes | character | priorities[priority], layer);
    SetBackgroundScrollX(x, layer);
    SetBackgroundScrollY(y, layer);
    state = layers.layers[layer];
    state->width = gTilemapWidths[size] >> 3;
    state->height = gTilemapHeights[size] >> 3;
    state->tiles = tiles;
    state->palette = palette;
}
