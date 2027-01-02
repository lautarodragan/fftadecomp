/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ee15e50544c499f1d3c7656af3908184ba3c83e1
 * Original file: src/08A397D8.c
 * Original SHA-256: 564f41b71200c4a7b802a67ef59978cd46ab4f7c10b5d12ec25fda910443c22e
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 * Adaptation: include paths pinned under include/abi/upstream/shubshub/pin-ee15e505.
 * It replaces a local reconstruction that held the call's result in r0 with
 * a register asm pin; the callee is AppendMappedSpriteParts
 * (src/graphics/objects/append_mapped_sprite_parts.c).
 */
#include "abi/upstream/shubshub/pin-ee15e505/ffta.h"

/* 0x08A397D8..0x08A39884: 172 bytes, 78 instructions.  Installed at
 * 0x03006C24 and called through ROM slot 0x08394044.  An OAM list builder
 * front end: it passes its arguments through to AppendMappedSpriteParts with the
 * current OAM buffer (128 entries) and the buffer's entry count, and stores
 * the new count back (see 08001F34).
 */
extern u8 gSpriteBuffer;
extern u8 gSprites[][1024];
extern s32 gSpriteCounts[];

extern s32 AppendMappedSpriteParts(const void *source, s32 x, s32 y, u8 obj_mode,
                         u8 mosaic, u8 color_256, u8 flip_x, u8 flip_y,
                         const u16 *tiles, u8 priority, s32 palette,
                         s32 tile_count, u8 *entries, s32 capacity,
                         s32 count);

void DrawMappedSprite(const void *source, s32 x, s32 y, u8 obj_mode,
                   u8 mosaic, u8 color_256, u8 flip_x, u8 flip_y,
                   const u16 *tiles, u8 priority, s32 palette,
                   s32 tile_count)
{
    u8 *entries = gSprites[gSpriteBuffer];
    s32 count = gSpriteCounts[gSpriteBuffer];

    gSpriteCounts[gSpriteBuffer] = AppendMappedSpriteParts(source, x, y, obj_mode,
        mosaic, color_256, flip_x, flip_y, tiles, priority, palette,
        tile_count, entries, 128, count);
}
