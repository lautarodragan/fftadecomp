/* 0x08149384 IsSquareReachable */
/* Observed ROM 0x00149384, Thumb 0x08149385, span 38 bytes. */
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

u32 IsSquareReachable(u8 *grid, u8 x, u8 y)
{
    if ((BattleGridCell(grid, x, y)[2] & 128) != 0)
        return 1;
    return 0;
}
