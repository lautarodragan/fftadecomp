#include "ffta/types.h" /* Imported from https://github.com/shubshub/fftadecomp; commit e1149cf7e771448e8d531abeded13923916237fc; src/08005FC4.c; SHA256 385171ccb150f47e8cb88977890f5b544633704d64cbd02e1ab84c8c3b898355; upstream contributors; original notices retained; no additional license grant inferred. Local adaptation: hex dump removed from a comment. */

/* Complete target [0x08005FC4, 0x0800620C): 584 bytes, 288 instructions,
 * including the literal word 0x000003FF at 0x08006148.
 */

/* Every member, the data pointer included, is read a byte at a time
 * (ldrb at +0..+7), as for the packed TransferDescriptor in src/08005E7C.c.
 * The only caller, func_0800620C (Parked), fills both on its stack, decoding
 * the source from a 16-byte record a byte at a time. */
enum {
    TILE_COPY_FLIP_X = 1,
    TILE_COPY_FLIP_Y = 2,
    TILE_COPY_REPEAT_X = 4,
    TILE_COPY_REPEAT_Y = 8,
    TILE_COPY_ALTERNATE_FLIP_X = 0x10,
    TILE_COPY_ALTERNATE_FLIP_Y = 0x20,
    TILE_DESCRIPTOR_BYTE_ENTRIES = 0x8000,
    TEXT_MAP_TILE_INDEX_MASK = 0x3FF,
    TEXT_MAP_FLIP_X = 0x400,
    TEXT_MAP_FLIP_Y = 0x800,
    TEXT_MAP_PALETTE_SHIFT = 12,
};

typedef struct __attribute__((packed)) {
    void *data;
    u8 width;
    u8 height;
    u16 flags;
} TileDescriptor;

s32 BiosDivArmRemainder(s32 denominator, s32 numerator) __asm__("func_0814187C");

void CopyTileMatrix(const TileDescriptor *source, u8 palette,
                   u16 tile_offset, u16 transparent, u16 fill,
                   const TileDescriptor *destination) __asm__("func_08005FC4");

void CopyTileMatrix(const TileDescriptor *source, u8 palette,
                   u16 tile_offset, u16 transparent, u16 fill,
                   const TileDescriptor *destination)
{
    u32 horizontal_flip = source->flags & TILE_COPY_FLIP_X;
    u32 vertical_flip = (source->flags >> 1) & 1;
    u16 row;
    u16 column;
    u16 source_row;
    u16 source_column;
    u16 value;

    for (row = 0; row < destination->height; row++) {
        source_row = (row >= source->height && (source->flags & TILE_COPY_REPEAT_Y))
            ? BiosDivArmRemainder(source->height, row) : row;
        if (vertical_flip && source_row < source->height)
            source_row = source->height - 1 - source_row;

        for (column = 0; column < destination->width; column++) {
            source_column = (column >= source->width && (source->flags & TILE_COPY_REPEAT_X))
                ? BiosDivArmRemainder(source->width, column) : column;
            if (horizontal_flip && source_column < source->width)
                source_column = source->width - 1 - source_column;

            if (source_row < source->height && source_column < source->width) {
                if (source->flags & TILE_DESCRIPTOR_BYTE_ENTRIES) {
                    value = ((u8 *)source->data)[source_row * source->width + source_column];
                    if (value == transparent)
                        value = fill;
                } else {
                    value = ((u16 *)source->data)[source_row * source->width + source_column];
                    if ((value & TEXT_MAP_TILE_INDEX_MASK) == transparent) {
                        value = fill;
                    } else {
                        value += tile_offset;
                        value += palette << TEXT_MAP_PALETTE_SHIFT;
                        if (horizontal_flip)
                            value ^= TEXT_MAP_FLIP_X;
                        if (vertical_flip)
                            value ^= TEXT_MAP_FLIP_Y;
                    }
                }
            } else {
                value = fill;
            }

            if (destination->flags & TILE_DESCRIPTOR_BYTE_ENTRIES)
                ((u8 *)destination->data)[row * destination->width + column] = value;
            else
                ((u16 *)destination->data)[row * destination->width + column] = value;
            if (source->flags & TILE_COPY_ALTERNATE_FLIP_X)
                horizontal_flip ^= 1;
        }
        if (source->flags & TILE_COPY_ALTERNATE_FLIP_Y)
            vertical_flip ^= 1;
    }
}
