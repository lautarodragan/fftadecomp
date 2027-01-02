#include "abi/upstream/shubshub/pin-f6df61ff/ffta.h" /* Imported from https://github.com/shubshub/fftadecomp, commit f6df61ff17768901c47265fab4b261ca541e802c; src/080078A8.c; original SHA256 f5e32b0921d561be2f0ede0a25ba0164704fd191dec67d6c3d75e6a1af426f99; original notices retained; no additional license grant. Local adaptation: hex dump removed from a comment. */

/* Complete [0x080078A8, 0x08007A4C): 420 bytes, 210 instructions.
 */

typedef struct {
    s16 x;
    s16 y;
} LinePoint;

/* Stores (x, y) at index max(|ox - x|, |oy - y|).  The ROM has this block
 * once in each loop: 0x08007968-0x08007990 and 0x080079F2-0x08007A1A. */
static inline void set_point(LinePoint *points, s32 ox, s32 oy, s32 x, s32 y)
{
    s32 hx;
    s32 hy;
    s32 index;

    hx = ox - x;
    if (hx < 0)
        hx = -hx;
    hy = oy - y;
    if (hy < 0)
        hy = -hy;
    index = hx > hy ? hx : hy;
    points[index].x = x;
    points[index].y = y;
}

/* Rasterizes the line (x0, y0)-(x1, y1) into points[], indexed by each
 * point's Chebyshev distance from (x0, y0), and returns the point count. */
s32 ListLinePoints(s16 x0, s16 y0, s16 x1, s16 y1, LinePoint *points)
{
    s16 ox;
    s16 oy;
    s32 dx;
    s32 dy;
    s32 length;
    s32 direction;
    /* Wider than the coordinates: the ROM sign-extends the swapped value
     * (0x0800792C, 0x080079B0) and narrows it back (0x08007936, 0x080079BA). */
    s32 temp;
    s32 error;

    dx = x1 - x0;
    if (dx < 0)
        dx = -dx;
    dy = y1 - y0;
    if (dy < 0)
        dy = -dy;
    length = (dx > dy ? dx : dy) + 1;
    ox = x0;
    oy = y0;
    direction = -1;
    if (x0 < x1 && y0 < y1)
        direction = 1;

    if (dx > dy) {
        if (x0 > x1) {
            temp = x0;
            x0 = x1;
            x1 = temp;
            if (y0 > y1)
                direction = 1;
            y0 = y1;
        }
        error = dx / 2;
        for (; x0 <= x1; x0++) {
            set_point(points, ox, oy, x0, y0);
            error -= dy;
            if (error < 0) {
                error += dx;
                y0 += direction;
            }
        }
    } else {
        if (y0 > y1) {
            temp = y0;
            y0 = y1;
            y1 = temp;
            if (x0 > x1)
                direction = 1;
            x0 = x1;
        }
        error = dy / 2;
        for (; y0 <= y1; y0++) {
            set_point(points, ox, oy, x0, y0);
            error -= dx;
            if (error < 0) {
                error += dy;
                x0 += direction;
            }
        }
    }
    return length;
}
