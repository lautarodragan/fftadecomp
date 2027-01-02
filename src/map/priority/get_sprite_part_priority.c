#include "ffta/types.h" /* Upstream shubshub/fftadecomp f6df61ff17768901c47265fab4b261ca541e802c; src/0801E954.c; original notices retained, no additional license grant. */

// 0x0801E954..0x0801EC28: 724 target bytes, including literal pool.

typedef struct {
    s16 x;
    s16 height;
    s16 z;
    s16 unknown_06;
} MapCellNeighborView;

struct PackedSpriteAttributePairView {
    u32 oam_attribute_pair;
    u16 unknown_04;
} __attribute__((packed));

/* One entry per OBJ shape (square, horizontal, vertical) and size (0-3):
 * gMapSpriteSizes holds the GBA OBJ dimensions in pixels (8x8 ... 64x64,
 * 16x8 ... 64x32, 8x16 ... 32x64), gMapSpriteSizesLog2 their log2 in tiles. */
typedef struct {
    u8 x;
    u8 z;
    u8 unknown_02;
    u8 unknown_03;
} SpriteExtentTableEntry;

extern u8 gCornerQuery;
extern MapCellNeighborView gCellsBehind[3];
extern MapCellNeighborView gCellsInFront[3];
extern const SpriteExtentTableEntry gMapSpriteSizesLog2[3][4];
extern const SpriteExtentTableEntry gMapSpriteSizes[3][4];
extern void (*gClearBytes[])(void *destination, u32 size);
extern void WorldToMap(s16 world_x, s16 world_height, s16 world_z, s16 *first_output,
                          s16 *second_output, s16 *third_output);
extern u8 IsMapCell(u8 column, u8 row);
extern u8 GetCellHeight(u8 column, u8 row);
extern u8 GetMapPriorityAt(s16 x, s16 z, s16 height, u8 minimum, u8 width, u8 depth);

u8 GetSpritePartPriority(s16 world_x, s16 world_height, s16 world_z, s16 screen_x_offset, s16 screen_y_offset,
                 const void *data, u8 flip_horizontal, u8 flip_vertical);

u8 GetSpritePartPriority(s16 world_x, s16 world_height, s16 world_z, s16 screen_x_offset, s16 screen_y_offset,
                 const void *data, u8 flip_horizontal, u8 flip_vertical)
{
    const struct PackedSpriteAttributePairView *entry = data;
    s16 projected_x, projected_y, projected_depth;
    u8 width, depth;
    u8 pixel_width, pixel_height;
    u32 oam_attribute_pair, shape, size;
    s16 offset;
    s16 x, z;

    WorldToMap(world_x, world_height, world_z, &projected_x, &projected_y, &projected_depth);
    /* layout is an OAM attribute pair, attr0 | attr1 << 16: the shape is
     * attr0 bits 14-15, the size attr1 bits 14-15, and the offsets are the
     * signed 9-bit X of attr1 and the signed 8-bit Y of attr0. */
    oam_attribute_pair = entry->oam_attribute_pair;
    size = oam_attribute_pair >> 30;
    shape = (oam_attribute_pair & 0xC000) >> 14;
    width = gMapSpriteSizesLog2[shape][size].x;
    depth = gMapSpriteSizesLog2[shape][size].z;
    pixel_width = gMapSpriteSizes[shape][size].x;
    pixel_height = gMapSpriteSizes[shape][size].z;
    offset = (oam_attribute_pair >> 16) & 0x1FF;
    if (offset & 0x100)
        offset |= 0xFF00;
    if (flip_horizontal)
        x = projected_x - offset - pixel_width;
    else
        x = offset + projected_x;
    /* Read again: the ROM reloads the four bytes (0x0801EA28); reusing
     * layout compiles 12 bytes shorter. */
    offset = entry->oam_attribute_pair & 0xFF;
    if (offset & 0x80)
        offset |= 0xFF80;
    if (flip_vertical)
        z = projected_y - offset - pixel_height;
    else
        z = offset + projected_y;
    x += screen_x_offset;
    z += screen_y_offset;

    {
        int column, row;

        gClearBytes[0](gCellsBehind, sizeof(gCellsBehind));
        column = world_x >> 5;
        row = world_z >> 5;

        if (column - 1 >= 0 && IsMapCell(column - 1, row)) {
            gCellsBehind[0].x = column - 1;
            gCellsBehind[0].z = row;
            gCellsBehind[0].height = GetCellHeight(gCellsBehind[0].x, gCellsBehind[0].z);
        }
        if (row - 1 >= 0 && IsMapCell(column, row - 1)) {
            gCellsBehind[1].x = column;
            gCellsBehind[1].z = row - 1;
            gCellsBehind[1].height = GetCellHeight(gCellsBehind[1].x, gCellsBehind[1].z);
        }
        gCellsBehind[2].x = column;
        gCellsBehind[2].z = row;
        gCellsBehind[2].height = GetCellHeight(gCellsBehind[2].x, gCellsBehind[2].z);
    }
    gCornerQuery = 0;

    {
        int column, row;
        u8 has_x, has_z;

        gClearBytes[0](gCellsInFront, sizeof(gCellsInFront));
        column = world_x >> 5;
        row = world_z >> 5;

        has_x = 0;
        if (column + 1 <= 15 && IsMapCell(column + 1, row)) {
            gCellsInFront[0].x = column + 1;
            gCellsInFront[0].z = row;
            gCellsInFront[0].height = GetCellHeight(gCellsInFront[0].x, gCellsInFront[0].z);
            has_x = 1;
        }
        has_z = 0;
        if (row + 1 <= 15 && IsMapCell(column, row + 1)) {
            gCellsInFront[1].x = column;
            gCellsInFront[1].z = row + 1;
            gCellsInFront[1].height = GetCellHeight(gCellsInFront[1].x, gCellsInFront[1].z);
            has_z = 1;
        }
        if (has_x && has_z) {
            gCellsInFront[2].x = column + 1;
            gCellsInFront[2].z = row + 1;
            /* BUG: the diagonal cell's height is looked up at entry 1's
             * cell (column, row + 1): ldrb r0, [r4, #8]; ldrb r1, [r4, #0xc]
             * at 0x0801EBCC, where entry 2 sits at +0x10/+0x14.  So
             * GetMapPriorityAt's test of the high-side heights checks the cell
             * at (column, row + 1) twice and never the diagonal cell
             * (column + 1, row + 1).  No observable effect: that test (bgt
             * at 0x0801E8CE) and the fall-through after the low-side loop
             * both reach result + 1 at 0x0801E902, and the low-side exit
             * between them (bgt at 0x0801E8F8) is never taken for the
             * entries this function stores.  See docs/bugs/0801E954. */
#ifdef BUGFIX
            gCellsInFront[2].height = GetCellHeight(gCellsInFront[2].x, gCellsInFront[2].z);
#else
            gCellsInFront[2].height = GetCellHeight(gCellsInFront[1].x, gCellsInFront[1].z);
#endif
        }
    }

    return GetMapPriorityAt(x, z, projected_depth, world_height >> 4, width, depth);
}
