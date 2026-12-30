/* func_0800C9E4: [0x0800C9E4, 0x0800CAF0), 268 bytes.  Affine wave scanline
 * profile for the circular shape of func_0800E718: clears the 160 spans,
 * rasterises the circle into them, stores one horizontal scale per line
 * (256 / width-scaled factor), then, when asked, steps a line iterator over
 * the circle's rows and stores one vertical offset per row.  Siblings:
 * 0x0800CAF0 (src/unknown/0800caf0.c, ellipse) and 0x0800CBFC.
 *
 * `double_radius = radius * 2` is assigned right after the numerator that
 * already computes `radius * 2`: CSE reuses the numerator's register and
 * leaves the copy to the long-lived pseudo in place (`mov sl, r1` before the
 * scale loop).  Computing `double_radius` first and the numerator from it
 * makes the pseudo the computation's destination instead; leaving it out lets
 * GCSE's PRE insert the copy at the end of the setup block (patterns.md,
 * "Expression shape").  The make_offsets part is 0x0800CAF0's shape (inline
 * helper for the first iterator call, `offsets[top]` with `top++`). */
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef signed short s16;
typedef unsigned int u32;
typedef signed int s32;

struct BgAffineSrc {
    s32 texX;
    s32 texY;
    s16 scrX;
    s16 scrY;
    s16 sx;
    s16 sy;
    u16 alpha;
};

typedef struct {
    u16 mode;
    s16 screen_x;
    s16 screen_y;
    s16 offset_x;
    s16 offset_y;
    u8 unknown_0A[2];
    struct BgAffineSrc src;
    struct BgAffineSrc line;
    u16 radius_x;
    u16 radius_y;
    s16 line_offset_y[160];
    s16 line_scale_x[160];
} AffineWave;

typedef union {
    struct {
        s16 left;
        s16 right;
    } edge;
    u32 word;
} Span;

typedef struct {
    s32 x;
    s32 y;
    s32 endX;
    s32 endY;
    s32 stepX;
    s32 stepY;
    s32 deltaX;
    s32 deltaY;
    s32 accumulator;
    s32 error;
    s32 remaining;
} LineState;

#define EMPTY_SPAN 0x00FA00F5

extern void func_0800E718(s32 x, s32 y, u16 radius, Span *spans, u8 clip);
extern void func_0800EA0C(s32 x, s32 y, u16 horizontal, u16 vertical, Span *spans, u8 clip);
extern void func_0800F6A8(s32 x, s32 y, u16 horizontal, u16 vertical, Span *spans, u8 clip);
extern s32 func_081426B8(s32 numerator, s32 denominator);
extern void func_080075CC(LineState *state, s32 x, s32 y, s32 end_x, s32 end_y);
extern void func_080076A0(LineState *state);
extern s16 func_08007A60(u8 angle);

static inline void StartLine(LineState *l, s32 last)
{
    func_080075CC(l, 0, 0, 128, last);
}

void func_0800C9E4(AffineWave *wave, u8 make_offsets)
{
    Span spans[160];
    LineState line;
    u16 radius = wave->radius_x;
    u16 start = 245;
    u16 end = 250;
    Span *span;
    s16 *scale;
    s32 i;
    s32 numerator;
    s32 double_radius;

    {
        Span *fill = spans;
        s32 n;

        for (n = 159; n >= 0; n--) {
            fill->edge.left = start;
            fill->edge.right = end;
            fill++;
        }
    }
    func_0800E718(wave->screen_x, wave->screen_y, radius, spans, 1);

    numerator = (radius * 2 + 1) << 16;
    double_radius = radius * 2;
    scale = wave->line_scale_x;
    span = spans;
    for (i = 159; i >= 0; i--) {
        if (span->word == EMPTY_SPAN)
            *scale = 0x100;
        else
            {
            s32 w = span->edge.right - span->edge.left;

            w = func_081426B8(numerator, w) >> 8;
            *scale = w;
        }
        scale++;
        span++;
    }

    if (make_offsets) {
        u16 screen_y = wave->screen_y;
        s16 *offsets = wave->line_offset_y;
        s32 top = screen_y - radius;
        u16 diameter = double_radius + 1;
        u16 count = diameter + top;

        StartLine(&line, diameter - 1);
        if (count != 0) {
            LineState *state;
            u32 half;
            s32 n;

            state = &line;
            half = radius >> 1;
            n = count;

            do {
                offsets[top] = (s16)(half * func_08007A60(state->x)) >> 8;
                func_080076A0(state);
                n--;
                top++;
            } while (n != 0);
        }
    }
}
