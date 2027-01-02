#include "abi/upstream/shubshub/headers-bad4d0d19d61/ffta.h" /* Imported from https://github.com/shubshub/fftadecomp; commit e1149cf7e771448e8d531abeded13923916237fc; src/0801CC7C.c; SHA256 f2aca5128b080d40e2f561709caa36de3e2f91b87c34d40928d1e21a75b4add9; upstream contributors; original notices retained; no additional license grant inferred. */

typedef struct {
    u32 unknown_00;
    u8 *entries;
    u8 width;
} MapState;

extern MapState gMapGrid;
extern void GetMapBounds(u8 *width, u8 *depth, u8 *x, u8 *z);

/* Complete target [0x0801CC7C, 0x0801CD06): 138 bytes, 66 instructions,
 * including the literal word gMapGrid at 0x0801CCF0. */
u8 IsMapCell(u8 column, u8 row);
u8 IsMapCell(u8 column, u8 row)
{
    u8 width;
    u8 depth;
    u8 x;
    u8 z;
    u8 *entries;

    GetMapBounds(&width, &depth, &x, &z);
    if (column < x)
        return 0;
    if (row < z)
        return 0;
    if (column >= x + width)
        return 0;
    if (row >= z + depth)
        return 0;

    entries = gMapGrid.entries + row * gMapGrid.width * 2 + column * 2;
    return entries[0] != 0;
}
