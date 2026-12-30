/* func_0800CAF0: [0x0800CAF0, 0x0800CBFC), 268 bytes.  Affine wave scanline
 * profile for the elliptic shape of func_0800EA0C (both radii): clears the
 * 160 spans, rasterises the ellipse into them, stores one horizontal scale per
 * line (as func_0800CBFC), then, when asked, steps a line iterator over the
 * ellipse's rows and stores one vertical offset per row.  Siblings: 0x0800CBFC
 * (src/unknown/0800cbfc.c), 0x0800C9E4 (undone/).
 *
 * The first iterator call goes through an inline helper: its parameter is a
 * REG when the call is expanded, so calls.c does not precompute `&line` into a
 * pseudo before the stack argument; the original forms `add r0, sp, #648`
 * after the stack store and a fresh `state = &line` at the start of the loop
 * block.  The row index is the loop variable itself (`offsets[top]`,
 * `top++`): the strength-reduced pointer starts at `(top << 1) + offsets`,
 * operands in that order (patterns.md, "Expression shape"). */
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

void func_0800CAF0(AffineWave *wave, u8 make_offsets)
{
    Span spans[160];
    LineState line;
    u16 radius_x = wave->radius_x;
    u16 radius_y = wave->radius_y;
    u16 start = 245;
    u16 end = 250;
    Span *span;
    s16 *scale;
    s32 i;
    s32 numerator;

    {
        Span *fill = spans;
        s32 n;

        for (n = 159; n >= 0; n--) {
            fill->edge.left = start;
            fill->edge.right = end;
            fill++;
        }
    }
    func_0800EA0C(wave->screen_x, wave->screen_y, radius_x, radius_y, spans, 1);

    numerator = (radius_x * 2 + 1) << 16;
    scale = wave->line_scale_x;
    span = spans;
    for (i = 159; i >= 0; i--) {
        if (span->word == EMPTY_SPAN)
            *scale = 0x100;
        else {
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
        s32 top = screen_y - radius_y;
        u16 diameter = radius_y * 2 + 1;
        u16 count = diameter + top;

        StartLine(&line, diameter - 1);
        if (count != 0) {
            LineState *state;
            s32 n;

            state = &line;
            radius_y >>= 1;
            n = count;

            do {
                offsets[top] = (s16)(radius_y * func_08007A60(state->x)) >> 8;
                func_080076A0(state);
                n--;
                top++;
            } while (n != 0);
        }
    }
}
