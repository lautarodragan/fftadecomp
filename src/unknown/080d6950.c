/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ee15e50544c499f1d3c7656af3908184ba3c83e1
 * Original file: src/080D6950.c
 * Original SHA-256: 4711a9f4e2ebf8e28900bd58532c7493e6ad91a4708f032aa3d9103a9ff69ba7
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 * Adaptation: include paths pinned under include/abi/upstream/shubshub/pin-ee15e505.
 * It replaces a local reconstruction that needed register asm pins or empty
 * asm barriers.
 */
#include "abi/upstream/shubshub/pin-ee15e505/ffta.h"

extern u8 func_080D66F0(const u8 **stream, u16 *index, u8 encoded);

static inline u8 adjust_tile(u8 tile, s16 base)
{
    if (tile == 0xFF)
        return tile;
    return tile + base;
}

void func_080D6950(u16 *destination, s16 x, s16 y, const u8 *source,
                   u8 width, u8 height, u16 base, u8 encoded)
{
    u16 index = 0;
    s16 row;
    s16 column;

    for (row = 0; row < height; row++) {
        s16 py = y + row;
        u8 *line;

        if (py < 0)
            continue;
        if (py > 31)
            continue;
        line = (u8 *)destination + py * 32;
        for (column = 0; column < width; column++) {
            s16 px = x + column;
            u8 *cell;
            u16 value;

            if (px < 0)
                continue;
            if (px > 31)
                continue;
            cell = &line[px];
            value = func_080D66F0(&source, &index, encoded);
            if (base)
                value = adjust_tile(value, base);
            *cell = value;
        }
    }
}
