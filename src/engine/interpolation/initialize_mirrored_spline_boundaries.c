/* 0x08007B70 - 274 bytes: [0x08007B70, 0x08007C82), 129 instructions
 */
#include "ffta/types.h" /* Imported from https://github.com/shubshub/fftadecomp, commit aac1e1343862fc1cfc96148120ca2c6e1336334b; src/08007B70.c; SHA256 c920c9998383458bc1c403af7d89f0d6cd37de1e6b3b766f12b5de6c1fae3a1b; original notices retained. Local adaptation: hex dump removed from a comment. */

/* BoundaryState of src/08007C84.c (and the 16-byte prefix src/0809AEF8.c
 * declares); the caller at 0x0809AEF8 passes the same member (+0x148). */
enum {
    SPLINE_REFLECTED_END_SAMPLES = 2,
    SPLINE_MIN_POINTS = 2,
    SPLINE_SAMPLES_PER_SEGMENT = 8,
};

typedef struct MirroredSplineBoundaryState {
    double *horizontal_points;
    double *vertical_points;
    s32 point_count;
    u8 phase;
    s32 index;
    s32 first_real_index;
    s32 last_real_index;
    double weights[4][SPLINE_SAMPLES_PER_SEGMENT];
} MirroredSplineBoundaryState;

/* Reflects two phantom samples about each end of the sample run
 * [start, end] that func_08007C84 then interpolates (its phase 0 sets the
 * same start = 2 and end = count + 1), and returns (end - start) * 8, the
 * index of the last point it writes, 8 per segment. */
s32 InitializeMirroredSplineBoundarySamples(MirroredSplineBoundaryState *state, double *horizontal_points, double *vertical_points, s32 point_count) __asm__("func_08007B70");

s32 InitializeMirroredSplineBoundarySamples(MirroredSplineBoundaryState *state, double *horizontal_points, double *vertical_points, s32 point_count)
{
    s32 last_real_index = point_count + 1;
    /* A named start, not a literal: the ROM forms horizontal[start]'s
     * address in the loop from a register holding 16 (movs r2, #0x10;
     * adds r0, r2, r4 at 0x08007BD6).  A literal 2, or a const local,
     * folds into #0x10 load offsets instead (228 bytes differ). */
    s32 first_real_index = SPLINE_REFLECTED_END_SAMPLES;
    s32 i;

    state->point_count = point_count;
    state->horizontal_points = horizontal_points;
    state->vertical_points = vertical_points;
    if (point_count < SPLINE_MIN_POINTS)
        return 0;
    for (i = 1; i <= SPLINE_REFLECTED_END_SAMPLES; i++) {
        horizontal_points[first_real_index - i] = 2.0 * horizontal_points[first_real_index] - horizontal_points[first_real_index + i];
        vertical_points[first_real_index - i] = 2.0 * vertical_points[first_real_index] - vertical_points[first_real_index + i];
        horizontal_points[last_real_index + i] = 2.0 * horizontal_points[last_real_index] - horizontal_points[last_real_index - i];
        vertical_points[last_real_index + i] = 2.0 * vertical_points[last_real_index] - vertical_points[last_real_index - i];
    }
    state->phase = 0;
    return (last_real_index - first_real_index) * SPLINE_SAMPLES_PER_SEGMENT;
}
