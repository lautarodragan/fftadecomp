/* AppendSpriteParts: [0x080014C8, 0x080016D4), 524 bytes, pure C (the catalogue
 * row stopped at 0x0800168C).  Appends the visible pieces of a sprite
 * packet placed at (x, y) to an OAM buffer, like its neighbour
 * AppendSpritePartsPlain: `attributes` carries extra attribute bits for the first
 * word, whose flip bits (0x30000000, attr1 bits 12-13) mirror the piece and
 * are toggled in the entry; tile, priority and palette offsets are added.
 * At most `capacity` entries are filled; the new count is returned.
 *
 * The piece, header and OAM entry types are those of the matched
 * 0x08A39458 (src/graphics/objects/append_mapped_sprite_parts.c, 76% of the opcode skeleton), which
 * took them from shubshub's 0x08A3915C; the OAM union gains a u32 view for
 * the first word.  The early `return count` and the capacity test after
 * each append (a return, not a break) reproduce the original block order
 * and its reload of `attributes`. */
#include "ffta/types.h"

typedef struct {
    u16 count;
} __attribute__((packed)) SpritePacketHeader;

typedef union {
    struct {
        u32 y : 8;
        u32 unknown_01 : 6;
        u32 shape : 2;
        u32 x : 9;
        u32 unknown_03 : 5;
        u32 size : 2;
        u16 unknown_04;
    } __attribute__((packed)) field;
    struct {
        u16 attr0;
        u16 attr1;
        u16 attr2;
    } __attribute__((packed)) word;
} __attribute__((packed)) SpritePiece;

typedef volatile union {
    struct {
        u32 y : 8;
        u32 unknown_01_0 : 2;
        u32 mode : 2;
        u32 mosaic : 1;
        u32 bpp : 1;
        u32 unknown_01_6 : 2;
        u32 x : 9;
        u32 unknown_03_1 : 3;
        u32 flip_x : 1;
        u32 flip_y : 1;
        u32 unknown_03_6 : 2;
        u16 tile : 10;
        u16 priority : 2;
        u16 palette : 4;
        u16 unknown_06;
    } field;
    struct {
        u16 attr0;
        u16 attr1;
        u16 attr2;
        u16 unknown_06;
    } word;
    struct {
        u32 attr01;
        u32 attr2_06;
    } words;
} SpriteOam;

typedef struct {
    s16 width;
    s16 height;
} SpriteDimensions;

/* The OAM size table, indexed by shape * 4 + size. */
extern const SpriteDimensions gSpriteSizes[16];

s32 AppendSpriteParts(const u8 *packet, s32 x, s32 y, u32 attributes, s32 tile,
                  u32 priority, u32 palette, SpriteOam *oam, s32 capacity,
                  s32 count)
{
    const SpritePiece *piece;
    s32 n;
    const SpriteDimensions *size;
    s16 px, py;
    u32 flips;

    if (count >= capacity)
        return count;
    {
        flips = attributes & 0x30000000;
        attributes &= ~0x30000000;
        oam += count;
        piece = (const SpritePiece *)(packet + 2);
        for (n = ((const SpritePacketHeader *)packet)->count; n > 0;
             n--, piece++) {
            size = &gSpriteSizes[piece->field.shape * 4 + piece->field.size];

            px = piece->field.x;
            if (px & 0x100)
                px |= 0xFF00;
            if (flips & 0x10000000)
                px = x - px - size->width;
            else
                px = px + x;
            if (px < 0 && px + size->width < 0)
                continue;
            if (px > 239 && px + size->width > 239)
                continue;

            py = piece->field.y;
            if (py & 0x80)
                py |= 0xFF80;
            if (flips & 0x20000000)
                py = y - py - size->height;
            else
                py = py + y;
            if (py < 0 && py + size->height < 0)
                continue;
            if (py > 159 && py + size->height > 159)
                continue;

            oam->word.attr0 = piece->word.attr0;
            oam->word.attr1 = piece->word.attr1;
            oam->word.attr2 = piece->word.attr2;
            oam->field.y = py;
            oam->field.x = px;
            oam->words.attr01 = (oam->words.attr01 | attributes) ^ flips;
            oam->field.tile += tile;
            oam->field.priority += priority;
            oam->field.palette += palette;
            oam++;
            count++;
            if (count >= capacity)
                return count;
        }
    }
    return count;
}
