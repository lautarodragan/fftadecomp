typedef unsigned short u16;
typedef signed short s16;
typedef unsigned int u32;
typedef signed int s32;
struct ProjectedPoint { u16 x, y, depth; };
struct CoordinatePair { u16 x, y; };
struct BattleCoordinateTransition {
    s32 target_x, target_y;
    s32 current_x, current_y;
    u32 angle;
    u32 rate;
    s32 step;
    s16 saved_x, saved_y;
    u32 parameter;
    s32 maximum_delta;
};
extern void ProjectBattlePoint(s16, s16, s16, u16 *, u16 *, u16 *);
extern void ReadCurrentCoordinates(u16 *, u16 *);
extern u32 BiosArcTan2(s32, s32);

static inline void SetTransitionTarget(struct BattleCoordinateTransition *state, s16 x, s16 height, s16 y, s32 offset_x, s32 offset_y)
{
    u16 projected_x, projected_y, depth;

    ProjectBattlePoint(x, height, y, &projected_x, &projected_y, &depth);
    state->target_x = ((s16)projected_x + offset_x) << 8;
    state->target_y = ((s16)projected_y + offset_y) << 8;
}

#define ABS(value) ((value) < 0 ? -(value) : (value))

void InitializeBattleCoordinateTransition(struct BattleCoordinateTransition *state,
    s16 x, s16 height, s16 y, s16 offset_x, s16 offset_y,
    u32 parameter, u32 rate)
{
    u16 current_x, current_y;
    s32 delta_x, delta_y;

    SetTransitionTarget(state, x, height, y, offset_x, offset_y);
    if (state->step == 0)
        state->step = 256;
    ReadCurrentCoordinates(&current_x, &current_y);
    state->saved_x = current_x;
    state->saved_y = current_y;
    state->current_x = state->saved_x << 8;
    state->current_y = state->saved_y << 8;
    state->parameter = parameter;
    state->rate = rate;
    delta_x = state->target_x - state->current_x;
    if (delta_x < 0)
        delta_x = -delta_x;
    delta_y = state->target_y - state->current_y;
    if (delta_y < 0)
        delta_y = -delta_y;
    if (delta_x > delta_y)
        state->maximum_delta = delta_x;
    else
        state->maximum_delta = delta_y;
    state->angle = (u16)BiosArcTan2((s16)(delta_x >> 8), (s16)(delta_y >> 8)) >> 8;
    state->step = 256;
}
