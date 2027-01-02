/* 0x081493AC GetPathCost */
/* Observed ROM 0x001493ac, Thumb 0x081493ad, span 20 bytes. */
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

u8 GetPathCost(u8 *grid, u8 x, u8 y)
{
    return BattleGridCell(grid, x, y)[4];
}
