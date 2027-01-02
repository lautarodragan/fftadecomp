#include "abi/upstream/shubshub/headers-bad4d0d19d61/ffta.h" /* Imported from https://github.com/shubshub/fftadecomp; commit e1149cf7e771448e8d531abeded13923916237fc; src/0804BD4C.c; SHA256 5ec40a6e58854a19bdb6e9f8d90944cabb91b4c961207755001d173c3c9aecdb; upstream contributors; original notices retained; no additional license grant inferred. Local adaptation: hex dump removed from a comment. */

/* Complete target: [0x0804BD4C, 0x0804BDB0), 100 bytes, 47 instructions.
 */

typedef struct {
    s16 x;
    s16 y;
} Offset;

typedef struct {
    u8 count;
    u8 unknown_01[3];
    const s8 *coordinates;
} CoordinateSequence;

extern const CoordinateSequence data_083931B0[];

Offset func_0804BD4C(u8 reverse, u8 sequence, u8 index)
{
    Offset result;
    u8 count = data_083931B0[sequence].count;
    u16 offset;
    const s8 *coordinate;

    if (index >= count) {
        result.x = 0;
        result.y = 0;
        return result;
    }

    if (reverse == 0)
        offset = index * 2;
    else
        offset = (count - 1 - index) * 2;

    coordinate = data_083931B0[sequence].coordinates + offset;
    result.x = coordinate[0];
    result.y = coordinate[1];
    return result;
}
