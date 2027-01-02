/* Upstream shubshub/fftadecomp f6df61ff17768901c47265fab4b261ca541e802c; src/0801E954.c; original notices retained, no additional license grant. */
/* 0x0801E954 GetSpritePartPriority */
#include "map/front_cells.h"

extern void (*gClearBytes[])(void *destination, u32 size);

struct PackedPart {
    u32 attributes;         /* attributes 0 and 1 of OAM */
    u16 tile;
} __attribute__((packed));

typedef struct {
    u8 width;
    u8 height;
    u8 unknown_02;
    u8 unknown_03;
} PartSize;

extern const PartSize gMapSpriteSizesLog2[][4];
extern const PartSize gMapSpriteSizes[][4];

u8 GetSpritePartPriority(s16 x, s16 y, s16 z, s16 offset_x, s16 offset_y, const void *part_data,
                         u8 flip_x, u8 flip_y)
{
    const struct PackedPart *part = part_data;
    s16 map_x, map_y, map_depth;
    u8 width_log2, height_log2;
    u8 width, height;
    u32 attributes, shape, size;
    s16 offset;
    s16 part_x, part_y;

    WorldToMap(x, y, z, (u16 *)&map_x, (u16 *)&map_y, (u16 *)&map_depth);
    attributes = part->attributes;
    size = attributes >> 30;
    shape = (attributes & 0xC000) >> 14;
    width_log2 = gMapSpriteSizesLog2[shape][size].width;
    height_log2 = gMapSpriteSizesLog2[shape][size].height;
    width = gMapSpriteSizes[shape][size].width;
    height = gMapSpriteSizes[shape][size].height;
    offset = (attributes >> 16) & 0x1FF;
    if (offset & 0x100)
        offset |= 0xFF00;
    if (flip_x)
        part_x = map_x - offset - width;
    else
        part_x = offset + map_x;
    offset = part->attributes & 0xFF;
    if (offset & 0x80)
        offset |= 0xFF80;
    if (flip_y)
        part_y = map_y - offset - height;
    else
        part_y = offset + map_y;
    part_x += offset_x;
    part_y += offset_y;

    {
        int column, row;

        gClearBytes[0](gCellsBehind, sizeof(gCellsBehind));
        column = x >> 5;
        row = z >> 5;
        if (column - 1 >= 0 && IsMapCell(column - 1, row)) {
            gCellsBehind[0].column = column - 1;
            gCellsBehind[0].row = row;
            gCellsBehind[0].height = GetCellHeight(gCellsBehind[0].column, gCellsBehind[0].row);
        }
        if (row - 1 >= 0 && IsMapCell(column, row - 1)) {
            gCellsBehind[1].column = column;
            gCellsBehind[1].row = row - 1;
            gCellsBehind[1].height = GetCellHeight(gCellsBehind[1].column, gCellsBehind[1].row);
        }
        gCellsBehind[2].column = column;
        gCellsBehind[2].row = row;
        gCellsBehind[2].height = GetCellHeight(gCellsBehind[2].column, gCellsBehind[2].row);
    }
    gCornerQuery = 0;
    {
        int column, row;
        u8 has_column, has_row;

        gClearBytes[0](gCellsInFront, sizeof(gCellsInFront));
        column = x >> 5;
        row = z >> 5;
        has_column = 0;
        if (column + 1 <= 15 && IsMapCell(column + 1, row)) {
            gCellsInFront[0].column = column + 1;
            gCellsInFront[0].row = row;
            gCellsInFront[0].height = GetCellHeight(gCellsInFront[0].column, gCellsInFront[0].row);
            has_column = 1;
        }
        has_row = 0;
        if (row + 1 <= 15 && IsMapCell(column, row + 1)) {
            gCellsInFront[1].column = column;
            gCellsInFront[1].row = row + 1;
            gCellsInFront[1].height = GetCellHeight(gCellsInFront[1].column, gCellsInFront[1].row);
            has_row = 1;
        }
        if (has_column && has_row) {
            gCellsInFront[2].column = column + 1;
            gCellsInFront[2].row = row + 1;
#ifdef BUGFIX
            gCellsInFront[2].height = GetCellHeight(gCellsInFront[2].column, gCellsInFront[2].row);
#else
            /* Bug of the original, without effect: see docs/bugs/0801E954. */
            gCellsInFront[2].height = GetCellHeight(gCellsInFront[1].column, gCellsInFront[1].row);
#endif
        }
    }
    return GetMapPriorityAt(part_x, part_y, map_depth, y >> 4, width_log2, height_log2);
}
