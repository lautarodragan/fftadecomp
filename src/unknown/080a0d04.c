#include "abi/upstream/shubshub/headers-bad4d0d19d61/ffta.h" /* Imported from https://github.com/shubshub/fftadecomp; commit e1149cf7e771448e8d531abeded13923916237fc; src/080A0D04.c; SHA256 9c2360e2e846075e3d076f73d32a0ac3775e7d8f6f3d245ed530608ce0eed8e9; upstream contributors; original notices retained; no additional license grant inferred. Local adaptation: hex dump removed from a comment. */

/* Complete [0x080A0D04, 0x080A0DEA): 230 bytes, 114 instructions, no literal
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

typedef struct {
    s16 x;
    s16 y;
    s16 z;
} Position;

extern s32 abs(s32 value);
extern s64 EvaluateFixedSpline(s64 time, s32 count, s64 *times,
                         s64 *heights, void *coefficients);

/* Samples the motion at step `progress`.  The height is the indexed curve
 * evaluated at (progress * the larger absolute planar velocity) >> 8, shifted
 * up 16 bits; the planar offset on each axis is (velocity * progress) >> 8.
 * Returns 1 while the start-to-end distance still exceeds the sampled offset
 * on either planar axis, else 0. */
s32 func_080A0D04(Motion *motion, s32 index, s32 progress, Position *out)
{
    s32 abs_x = abs(motion->velocity_x[index]);
    s32 abs_z = abs(motion->velocity_z[index]);
    s32 longest;
    s32 scaled;
    Curve *curve;
    s32 travel_x;
    s32 travel_z;

    longest = abs_z;
    if (abs_x > abs_z)
        longest = abs_x;
    scaled = progress * longest;
    curve = &motion->curves[index];
    out->y = EvaluateFixedSpline((s64)(scaled >> 8) << 16, 3, curve->times,
                           curve->heights, curve->coefficients) >> 16;
    out->y += motion->start_y;
    out->x = (motion->velocity_x[index] * progress) >> 8;
    out->z = (motion->velocity_z[index] * progress) >> 8;
    travel_x = abs(out->x);
    travel_z = abs(out->z);
    out->x += motion->start_x;
    out->z += motion->start_z;
    abs_x = abs(motion->start_x - motion->end_x);
    abs_z = abs(motion->start_z - motion->end_z);
    if (abs_x <= travel_x && abs_z <= travel_z)
        return 0;
    return 1;
}
