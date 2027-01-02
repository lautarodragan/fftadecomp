/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ece7856b4816550174d46a7e6e9b246a5a70a54c
 * Original file: src/08019FC8.c
 * Original SHA-256: fd6325a67ccf0049fab83c8919a7492413335bbe87ab4cb48eab2aa947d07e0a
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred. Local verification recorded in data/upstream-imports.json.
 */
/* 0x08019FC8 CreateMapAnimation */
#include "map/map.h"
#include "map/map_resource.h"

extern void *CreateTileAnimation(const u8 *script, u32 vram, const u8 *tiles)
    __asm__("func_08020DA0");
extern void SetAnimationLooping(void *animation, u8 enabled) __asm__("func_08020FA4");

void *CreateMapAnimation(u8 index)
{
    const u8 *base = (const u8 *)gMapResources;
    const u8 *script = base + gMapResources[gMapGrid.map].animation_scripts[index];
    const u8 *tiles = base + gMapResources[gMapGrid.map].animation_tiles[index];
    u32 vram = gMapResources[gMapGrid.map].animation_vram[index];
    void *animation = CreateTileAnimation(script, vram, tiles);

    SetAnimationLooping(animation, 0);
    return animation;
}
