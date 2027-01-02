#include "abi/upstream/shubshub/pin-f6df61ff/ffta.h" /* Imported from https://github.com/shubshub/fftadecomp, commit f6df61ff17768901c47265fab4b261ca541e802c; src/0809FD28.c; original SHA256 fb05eee6a6d218ccbd290600c90b6a2e71994c3664b1bffe41d64a49f947d6de; original notices retained; no additional license grant. Local adaptation: hex dump removed from a comment. */

typedef struct {
    s16 x;
    s16 y;
} Point0809FD28;

/* The operation of func_0809FD88 (src/0809FD88.c), inlined.  Compiled out
 * of line this body also gives that function's 56 ROM bytes; it divides in
 * each arm, and src/0809FD88.c's text (select, then divide once) inlined
 * here gives 92 bytes, not the 94 at 0x0809FD28. */
static inline s32 distance_step(const Point0809FD28 *first,
                                const Point0809FD28 *second, s32 divisor)
{
    s32 delta_x = first->x - second->x;
    s32 delta_y;

    if (delta_x < 0)
        delta_x = -delta_x;
    delta_y = first->y - second->y;
    if (delta_y < 0)
        delta_y = -delta_y;
    if (delta_x >= delta_y)
        return delta_x / divisor;
    return delta_y / divisor;
}

/* Target [0809FD28, 0809FD86).
 */
s32 func_0809FD28(const Point0809FD28 *points, s32 count, s32 divisor)
{
    s32 total = 0;
    s32 index;

    for (index = 0; index < count - 1; index++)
        total += distance_step(&points[index], &points[index + 1], divisor);
    return total;
}
