/* 0x08149194 SetPathCellBlocked */
typedef unsigned char u8;
typedef unsigned int u32;

/* Cells are seven bytes in 16-column row-major order. The helper takes plain
 * words and masks both coordinates itself; the masks are redundant after the
 * u8 parameters, and the combiner folds them into the two final shifts
 * (x << 24, y << 24, y >> 20, x >> 24), the order of the original. */
static inline u8 *BattleGridCell(u8 *grid, u32 x, u32 y)
{
    return grid + ((y & 0xff) * 16 + (x & 0xff)) * 7;
}

typedef struct {
    u8 unknown_0 : 6;
    u8 marked : 1;
    u8 unknown_7 : 1;
} GridCellFlags;

/* Set or clear observed attribute bit 6 in a seven-byte, 16-column grid cell. */
void SetPathCellBlocked(u8 *grid, u8 x, u8 y, int enabled)
{
    GridCellFlags *flags = (GridCellFlags *)(BattleGridCell(grid, x, y) + 1);

    if (enabled)
        flags->marked = 1;
    else
        flags->marked = 0;
}
