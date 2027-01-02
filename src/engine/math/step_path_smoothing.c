/* 0x08007C84 StepPathSmoothing */
typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;

/* Walks a path of points and writes eight samples per segment, interpolated
 * with the uniform cubic B-spline. Phase 0 tabulates the four basis
 * polynomials, phase 1 handles one segment per call, phase 2 is finished. */
struct PathInterpolationState {
    const double *first_points;
    const double *second_points;
    s32 point_count;
    u8 phase;
    u8 unused_0d[3];
    s32 current_index;
    s32 first_index;
    s32 end_index;
    double basis[4][8];
};
typedef char StateSize[sizeof(struct PathInterpolationState) == 284 ? 1 : -1];

/* One coordinate of the spline between two points of the segment. */
#define SPLINE(points) \
    ((points)[state->current_index + 2] * state->basis[0][sample] \
        + (points)[state->current_index + 1] * state->basis[1][sample] \
        + (points)[state->current_index] * state->basis[2][sample] \
        + (points)[state->current_index - 1] * state->basis[3][sample])

u32 StepPathSmoothing(struct PathInterpolationState *state,
    double *first_output, double *second_output)
{
    s32 sample;
    double t;
    double square;
    double cube;

    switch (state->phase) {
    case 0: {
        s32 point_count;

        state->current_index = 0;
        point_count = state->point_count;
        for (; state->current_index <= 7; ++state->current_index) {
            /* A variable keeps the constant the first factor. */
            double step = 0.125;

            t = step * state->current_index;
            state->basis[0][state->current_index] =
                (cube = (square = t * t) * t) / 6.0;
            state->basis[1][state->current_index] = ((-cube + square + t) * 3.0 + 1.0) / 6.0;
            state->basis[2][state->current_index] = (cube * 3.0 - square * 6.0 + 4.0) / 6.0;
            state->basis[3][state->current_index] = ((square - t) * 3.0 - cube + 1.0) / 6.0;
        }
        state->first_index = 2;
        state->end_index = point_count + 1;
        state->current_index = 2;
        state->phase = 1;
        break;
    }
    case 1: {
        s32 output;

        if (state->current_index >= state->end_index) {
            state->phase = 2;
            return 0;
        }
        for (sample = 0; sample <= 7; ++sample) {
            double first_value = SPLINE(state->first_points);
            double second_value = SPLINE(state->second_points);

            output = (state->current_index - state->first_index) * 8 + sample;
            first_output[output] = first_value;
            second_output[output] = second_value;
        }
        output = (state->end_index - state->first_index) * 8;
        first_output[output] = state->first_points[state->end_index];
        second_output[output] = state->second_points[state->end_index];
        if (++state->current_index >= state->end_index) {
            state->phase = 2;
            return 0;
        }
        break;
    }
    }
    return 1;
}
