/* 0x0801CD08 GetCellFlags */
typedef unsigned char u8;
typedef unsigned int u32;
struct BattleGridContext {
    u8 unknown_00_to_03[4];
    const u8 *cell_bytes;
    u8 width;
};
extern const struct BattleGridContext gMapGrid;

#define BATTLE_GRID_CONTEXT \
    (*(const struct BattleGridContext *)(&gMapGrid))

u8 GetCellFlags(u32 x, u32 y)
{
    u32 shifted_cell_x = x << 24;
    u8 cell_y = (u8)y;
    u32 row_byte_offset = BATTLE_GRID_CONTEXT.width;
    const u8 *row_bytes;

    /* The loaded width is the actual destructive multiply carrier. */
    row_byte_offset *= cell_y;
    row_byte_offset <<= 1;
    row_bytes = BATTLE_GRID_CONTEXT.cell_bytes;
    row_bytes += row_byte_offset;
    row_bytes += shifted_cell_x >> 23;
    return row_bytes[1];
}
