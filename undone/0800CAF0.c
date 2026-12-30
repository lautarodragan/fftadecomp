/* func_0800CAF0: [0x0800CAF0, 0x0800CBFC), 268 bytes; unmatched candidate
 * (fresh reconstruction, near-miss lane 2026-12-30): 268 bytes, 26
 * instructions differ.  The ellipse version of undone/0800C9E4.c
 * (func_0800EA0C, both radii).  Remaining: the else-arm scale store (see
 * undone/0800C9E4.c), the diameter temporary's register and where the
 * line iterator's address is formed. */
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
        else
            *scale = func_081426B8(numerator, span->edge.right - span->edge.left) >> 8;
        scale++;
        span++;
    }

    if (make_offsets) {
        s32 top = (u16)wave->screen_y - radius_y;
        s16 *offsets = wave->line_offset_y;
        u16 diameter = radius_y * 2 + 1;
        u16 count = diameter + top;

        func_080075CC(&line, 0, 0, 128, diameter - 1);
        if (count != 0) {
            const s32 *angle;
            s32 n;
            s16 *offset;

            radius_y >>= 1;
            n = count;
            offset = &offsets[top];
            angle = &line.x;

            do {
                *offset = (s16)(radius_y * func_08007A60(*angle)) >> 8;
                func_080076A0(&line);
                n--;
                offset++;
            } while (n != 0);
        }
    }
}
