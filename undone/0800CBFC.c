/* func_0800CBFC: [0x0800CBFC, 0x0800CC8C), 144 bytes; unmatched candidate
 * (fresh reconstruction, near-miss lane 2026-12-30): 140 bytes, 14
 * instructions differ, all in the scale store of the else arm (see
 * undone/0800C9E4.c): the original keeps one store per arm.  A bounded
 * permuter run found only semantic changes (moving `scale++` or `span++`
 * into one arm). */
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

void func_0800CBFC(AffineWave *wave)
{
    Span spans[160];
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
    func_0800F6A8(wave->screen_x, wave->screen_y, radius_x, radius_y, spans, 1);

    numerator = (radius_y * 2 + 1) << 16;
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
}
