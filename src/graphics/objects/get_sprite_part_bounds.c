/* GetSpritePartBounds (0x08A38FC8, 300 bytes), part of the IWRAM block that
 * 0808F74C copies from 0x08A38ADC to 0x03005F28: for each piece of a sprite
 * packet placed at (x, y), optionally mirrored, it stores the piece's
 * rectangle (top, bottom, left, right) to `bounds`, and returns the piece
 * count (0 for an empty packet).
 *
 * The packet and piece types are those of AppendMappedSpriteParts
 * (src/graphics/objects/append_mapped_sprite_parts.c), taken from shubshub's matched sibling at
 * 0x08A3915C (src/graphics/objects/draw_sprite_with_priorities.c, imported from
 * https://github.com/shubshub/fftadecomp commit f6df61ff, src/08A3915C.c).
 * The header is read three times (0x08A38FEC, 0x08A39000 and 0x08A390D0,
 * each as two ldrb), hence the volatile qualifier on its pointer: without
 * it agbcc keeps the count in a stack slot. */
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

typedef struct {
    s16 width;
    s16 height;
} SpriteDimensions;

/* The IWRAM copy of the OAM size table (0x03006D28), indexed by
 * shape * 4 + size. */
extern const SpriteDimensions SpriteSizeTable[16];

typedef struct {
    s32 top;
    s32 bottom;
    s32 left;
    s32 right;
} SpriteBounds;

s32 GetSpritePartBounds(const u8 *packet, s32 x, s32 y, u8 flip_x, u8 flip_y,
                       SpriteBounds *bounds);

s32 GetSpritePartBounds(const u8 *packet, s32 x, s32 y, u8 flip_x, u8 flip_y,
                       SpriteBounds *bounds)
{
    const SpritePiece *piece;
    s16 n;
    const SpriteDimensions *size;
    s16 px, py;

    piece = (const SpritePiece *)(packet + 2);
    if (((const volatile SpritePacketHeader *)packet)->count == 0)
        return 0;
    for (n = ((const volatile SpritePacketHeader *)packet)->count; n > 0;
         n--, piece++) {
        size = &SpriteSizeTable[piece->field.shape * 4 + piece->field.size];

        px = piece->field.x;
        if (px & 0x100)
            px |= 0xFF00;
        if (flip_x)
            px = x - px - size->width;
        else
            px = px + x;

        py = piece->field.y;
        if (py & 0x80)
            py |= 0xFF80;
        if (flip_y)
            py = y - py - size->height;
        else
            py = py + y;

        bounds->left = px;
        bounds->right = px + size->width;
        bounds->top = py;
        bounds->bottom = py + size->height;
        bounds++;
    }
    return (s16)((const volatile SpritePacketHeader *)packet)->count;
}
