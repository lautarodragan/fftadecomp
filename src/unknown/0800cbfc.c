/* func_0800CBFC: [0x0800CBFC, 0x0800CC8A), 142 bytes plus two bytes of zero
 * alignment padding (trailing_alignment_bytes: 2).  Affine wave scanline
 * profile for the elliptic shape of func_0800F6A8: clears the 160 spans,
 * rasterises the ellipse into them, then stores one horizontal scale per
 * line (256 for an empty line, (2 * radius_y + 1) << 16 / width >> 8
 * otherwise).  Siblings with the same scale loop: 0x0800CAF0, 0x0800C9E4
 * (undone/).
 *
 * The width and the scale are one local (`width = right - left; width =
 * divide(numerator, width) >> 8`): a local set twice is not tied by
 * local-alloc here, so the original's registers follow (right in r0, left in r1,
 * the shifted quotient in r1) and the two arms store from different
 * registers, which keeps jump2 from cross-jumping their stores
 * (patterns.md, "Local allocation"). */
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

#define EMPTY_SPAN 0x00FA00F5

extern void func_0800F6A8(s32 x, s32 y, u16 horizontal, u16 vertical, Span *spans, u8 clip);
extern s32 func_081426B8(s32 numerator, s32 denominator);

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
        if (span->word == EMPTY_SPAN) {
            *scale = 0x100;
        } else {
            s32 width = span->edge.right - span->edge.left;

            width = func_081426B8(numerator, width) >> 8;
            *scale = width;
        }
        scale++;
        span++;
    }
}
