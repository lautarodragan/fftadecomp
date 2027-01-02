#include "abi/upstream/shubshub/headers-bad4d0d19d61/ffta.h" /* Imported from https://github.com/shubshub/fftadecomp; commit e1149cf7e771448e8d531abeded13923916237fc; src/080A0854.c; SHA256 2fb7de53253d203d364955154cbdee4fc0b01f3246a9e209811e986eef1b7323; upstream contributors; original notices retained; no additional license grant inferred. Local adaptation: hex dump removed from a comment. */

/* Complete [0x080A0854, 0x080A09BC): 360 bytes, 180 instructions, no literal
 * pool.
 */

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
} Motion;

extern s32 abs(s32 value);

/* abs is the compiler builtin, expanded in line at every use.  The six entry
 * sign extensions, in parameter order, are this call's arguments; the planar
 * part is evaluated afresh for distance below rather than shared. */
static inline s32 travel_distance(s16 start_x, s16 start_y, s16 start_z,
                                  s16 end_x, s16 end_y, s16 end_z)
{
    return abs(end_x - start_x) + abs(end_z - start_z) + (end_y - start_y);
}

void func_080A0854(Motion *motion, s16 start_x, s16 start_y, s16 start_z,
                   s16 end_x, s16 end_y, s16 end_z, s16 limit,
                   s32 keep_end_height, s32 reversed)
{
    s32 travel;
    s32 distance;
    s32 half;
    s32 slack;
    s32 upper;
    s32 lower;
    s32 dx;
    s32 dz;

    travel = travel_distance(start_x, start_y, start_z, end_x, end_y, end_z);
    distance = abs(end_x - start_x) + abs(end_z - start_z);
    if (travel > limit) {
        if (keep_end_height == 0)
            end_y -= distance - limit + 48;
        travel = limit;
    }
    half = limit >> 1;
    slack = (limit - travel) >> 1;
    upper = half + slack;
    if (upper > limit)
        upper = limit;
    lower = half - slack;

    motion->start_x = start_x;
    motion->start_y = start_y + 24;
    motion->start_z = start_z;
    motion->end_x = end_x;
    motion->end_y = end_y + 24;
    motion->end_z = end_z;
    motion->unknown_46 = travel;
    if (travel <= 0)
        motion->unknown_44 = distance >> 1;
    else
        motion->unknown_44 = travel >> 1;

    dx = abs(motion->end_x - motion->start_x);
    dz = abs(motion->end_z - motion->start_z);
    if (dx >= dz)
        dz = dx;
    motion->unknown_44 = dz >> 1;

    if (lower >= upper) {
        motion->count = 1;
        motion->heights[0] = start_y + lower;
    } else {
        motion->count = 2;
        motion->heights[0] = start_y + lower;
        motion->heights[1] = start_y + upper;
    }
}
