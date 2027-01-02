/* AppendMappedSpriteParts (0x08A39458, 672 bytes): installed at 0x030068A4 with the
 * rest of the IWRAM block that 0808F74C copies from 0x08A38ADC; called by
 * EmitSpritesToActiveBank (src/graphics/objects/draw_mapped_sprite.c).  It appends the visible
 * pieces of a sprite packet placed at (x, y), optionally mirrored, to an OAM
 * buffer: each piece's attributes are copied, then the object mode (unless
 * 3), mosaic, colour mode, y, flips and x are written, the tile number is
 * mapped through `tile_map` (pieces whose tile is at or past `tile_limit` are
 * dropped), and the priority and palette offsets are added.  At most
 * `capacity` entries are filled; the new count is returned.
 *
 * The piece, header and OAM entry types are those of shubshub's matched
 * sibling at 0x08A3915C (src/graphics/objects/draw_sprite_with_priorities.c, imported from
 * https://github.com/shubshub/fftadecomp commit f6df61ff, src/08A3915C.c),
 * whose inline worker `append_pieces` has the same loop; see that file for
 * the evidence behind each qualifier (the volatile OAM entry, the packed
 * piece).  This out-of-line worker differs in its tile map, its object-mode
 * test and its capacity test at the top of each pass. */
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
} SpriteOam;

typedef struct {
    s16 width;
    s16 height;
} SpriteDimensions;

/* The IWRAM copy of the OAM size table, indexed by shape * 4 + size. */
extern const SpriteDimensions SpriteSizeTable[16];

s32 AppendMappedSpriteParts(const u8 *packet, s32 x, s32 y, u8 mode, u8 mosaic,
                      u8 color_mode, u8 flip_x, u8 flip_y,
                      const u16 *tile_map, u8 priority_offset,
                      s32 palette_offset, s32 tile_limit, SpriteOam *oam,
                      s32 capacity, s32 count);

s32 AppendMappedSpriteParts(const u8 *packet, s32 x, s32 y, u8 mode, u8 mosaic,
                      u8 color_mode, u8 flip_x, u8 flip_y,
                      const u16 *tile_map, u8 priority_offset,
                      s32 palette_offset, s32 tile_limit, SpriteOam *oam,
                      s32 capacity, s32 count)
{
    const SpritePiece *piece;
    s16 n;
    const SpriteDimensions *size;
    s16 px, py;

    if (count < capacity) {
        oam += count;
        piece = (const SpritePiece *)(packet + 2);
        for (n = ((const SpritePacketHeader *)packet)->count; n > 0;
             n--, piece++) {
            if (count >= capacity)
                return count;
            size = &SpriteSizeTable[piece->field.shape * 4 + piece->field.size];

            px = piece->field.x;
            if (px & 0x100)
                px |= 0xFF00;
            if (flip_x)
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
            if (flip_y)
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
            if (mode != 3)
                oam->field.mode = mode;
            oam->field.mosaic = mosaic;
            oam->field.bpp = color_mode;
            oam->field.y = py;
            oam->field.flip_x ^= flip_x;
            oam->field.flip_y ^= flip_y;
            oam->field.x = px;
            if (oam->field.tile >= tile_limit)
                continue;
            oam->field.tile = tile_map[oam->field.tile];
            oam->field.priority += priority_offset;
            oam->field.palette += palette_offset;
            oam++;
            count++;
        }
    }
    return count;
}
