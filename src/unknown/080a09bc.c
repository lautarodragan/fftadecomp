#include "abi/upstream/shubshub/headers-bad4d0d19d61/ffta.h" /* Imported from https://github.com/shubshub/fftadecomp; commit e1149cf7e771448e8d531abeded13923916237fc; src/080A09BC.c; SHA256 831484d3f7484fbcd44e010c24e39314d049b054a4242afa6a933c373013db43; upstream contributors; original notices retained; no additional license grant inferred. Local adaptation: hex dump removed from a comment. */

/* Complete [0x080A09BC, 0x080A0BB6): 506 bytes, 246 instructions, no literal
 * pool.
 */

typedef signed long long s64;

typedef struct {
    s64 times[3];
    s64 heights[3];
    u8 coefficients[0x28];
} Curve;

typedef struct {
    u8 unknown_00[0x28];
    s16 start_x;
    s16 start_y;
    s16 start_z;
    u8 unknown_2E[2];
    s16 end_x;
    s16 end_y;
    s16 end_z;
    u8 unknown_36[0x0A];
    s16 heights[2];
    s16 unknown_44;
    s16 unknown_46;
    s16 count;
    u8 unknown_4A[6];
    s32 velocity_x[2];
    s32 velocity_z[2];
    u8 unknown_60[0x18];
    Curve curves[3];
} Motion;

extern s32 abs(s32 value);
extern u16 func_08141860(s16 horizontal, s16 vertical);
extern s16 func_08007A60(u8 angle);
extern s32 func_08007A4C(u8 angle);

void func_080A09BC(Motion *motion, s32 speed)
{
    s32 dz = motion->end_z - motion->start_z;
    s32 dx = motion->end_x - motion->start_x;
    s32 abs_x;
    s32 abs_z;
    s32 i;
    s32 distance;
    s32 angle;

    abs_x = abs(dx);
    abs_z = abs(dz);
    distance = abs_z;
    if (abs_x >= abs_z)
        distance = abs_x;
    angle = func_08141860(dx, dz) >> 8;

    for (i = 0; i < motion->count; i++) {
        s32 top = motion->heights[i];
        s32 bottom = motion->heights[i];
        s32 span;
        s32 rise;

        if (top < motion->end_y)
            top = motion->end_y;
        if (bottom > motion->end_y)
            bottom = motion->end_y;
        if (top < motion->start_y)
            top = motion->start_y;
        if (bottom > motion->start_y)
            bottom = motion->start_y;
        span = top - bottom;
        rise = motion->heights[i] - motion->start_y;

        if (span > distance) {
            if (abs_x >= abs_z)
                speed = (func_08007A60(func_08141860(abs_x, rise) >> 8) * speed) >> 8;
            else
                speed = (func_08007A60(func_08141860(abs_z, rise) >> 8) * speed) >> 8;
            motion->velocity_x[i] = (func_08007A60(angle) * speed) >> 8;
            motion->velocity_z[i] = ((s16)func_08007A4C(angle) * speed) >> 8;
        } else {
            motion->velocity_x[i] = (func_08007A60(angle) * speed) >> 8;
            motion->velocity_z[i] = ((s16)func_08007A4C(angle) * speed) >> 8;
        }

        motion->curves[i].times[0] = 0;
        motion->curves[i].times[1] = (s64)motion->unknown_44 << 16;
        motion->curves[i].times[2] = (s64)distance << 16;
        motion->curves[i].heights[0] = 0;
        motion->curves[i].heights[1] = (s64)(motion->heights[i] - motion->start_y) << 16;
        motion->curves[i].heights[2] = (s64)(motion->end_y - motion->start_y) << 16;
    }
}
