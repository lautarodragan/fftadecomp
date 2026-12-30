/* func_0800C9E4: [0x0800C9E4, 0x0800CAF0), 268 bytes; unmatched candidate
 * (fresh reconstruction, near-miss lane 2026-12-30): 260 bytes, 47
 * instructions differ.  Builds the circular affine scanline profile of
 * src/graphics/scanline/create_circular_affine_transfer.c: fills 160 spans
 * with the empty marker (245, 250), has func_0800E718 rasterize the circle,
 * stores 256 / width-scaled factors per line and, when asked, the per-line
 * offsets from func_08007A60 stepped by the line iterator func_080075CC /
 * func_080076A0.  Siblings: 0x0800CAF0 (ellipse) and 0x0800CBFC.
 * Remaining: the scale store of the else arm (the original divides
 * `right - left` into r1 and stores from r1, so the two arms keep separate
 * stores; this source's arms share one), the radius*2 temporary's
 * placement, and the offset loop's registers. */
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
    scale = wave->line_scale_x;
    span = spans;
    for (i = 159; i >= 0; i--) {
        if (span->word == EMPTY_SPAN)
            *scale = 0x100;
        else
            *scale = func_081426B8(numerator, span->edge.right - span->edge.left) >> 8;
        scale++;
        span++;
    }

    if (make_offsets) {
        s32 top = (u16)wave->screen_y - radius;
        s16 *offsets = wave->line_offset_y;
        u16 diameter = radius * 2 + 1;
        u16 count = diameter + top;

        func_080075CC(&line, 0, 0, 128, diameter - 1);
        if (count != 0) {
            u32 half = radius >> 1;
            s32 n = count;
            s16 *offset = &offsets[top];

            do {
                *offset = (s16)(half * func_08007A60(line.x)) >> 8;
                func_080076A0(&line);
                n--;
                offset++;
            } while (n != 0);
        }
    }
}
