/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/080D3CB4.c
 * Original SHA-256: 02dccf404e0c30e75ddf2361b9999d43ae1f5fca67155a7ac8ec9be25fb17c6d
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 * Local adaptation: hex dump removed from a comment.
 */
#include "abi/upstream/shubshub/control_flags.h"

typedef struct {
    u16 control;
    u16 values;
    u16 count;
} __attribute__((packed)) Sequence;

typedef struct {
    s16 current;
    s16 remaining;
    s16 error;
    s16 step;
    s16 period;
    s16 distance;
} InterpolationState;

typedef struct {
    const Sequence *sequence;
    u8 flags;
    u8 mode;
    u8 control;
    u8 control_high;
    u8 first;
    u8 second;
    u16 delay;
    u16 index;
    u16 first_duration;
    u16 second_duration;
    u8 unknown_12[2];
    InterpolationState first_transition;
    InterpolationState second_transition;
} State;

typedef struct {
    u16 phase;
    u8 unknown_02[2];
    const Sequence *sequence;
    u8 unknown_08[12];
    u16 flags;
    u16 delay;
} Descriptor;

extern void func_080D3BD0(State *state);
extern void func_080E064C(InterpolationState *state);
extern u8 func_080E0690(InterpolationState *state);

/* 0x080D3CB4..0x080D3E9C, 488 bytes.
 */
u32 func_080D3CB4(void *task, void *descriptor, void *payload)
{
    Descriptor *desc = descriptor;
    State *state = payload;

    switch (desc->phase) {
    case 0:
        state->sequence = desc->sequence;
        state->flags = desc->flags;
        state->delay = desc->delay + 1;
        state->mode = (state->sequence->control & 0xC0) >> 6;
        state->control = state->sequence->control;
        state->control_high = (state->sequence->control & 0x3F00) >> 8;
        state->first = state->sequence->values & 0x1F;
        state->second = (state->sequence->values & 0x1F00) >> 8;
        break;

    case 1:
        break;

    case 0x100:
        state->delay--;
        if (state->delay == 0) {
            g_control_flags_03000940.bldcnt_lo = (state->mode << 6) | state->control;
            g_control_flags_03000940.bldcnt_hi = state->control_high;
            func_080D3BD0(state);
            desc->phase++;
        }
        break;

    case 0x101:
        if (!(state->flags & 0x80)) {
            u8 first = state->first;
            u8 second = state->second;
            int first_done = 0;
            int second_done = 0;

            if (state->first_duration != 0) {
                state->first_duration--;
                if (state->first_duration == 0)
                    first_done = 1;
            } else {
                func_080E064C(&state->first_transition);
                if (state->mode == 1)
                    g_control_flags_03000940.bldalpha_lo = state->first_transition.current;
                else
                    g_control_flags_03000940.bldy_lo = state->first_transition.current;
                if (func_080E0690(&state->first_transition))
                    first_done = 1;
                first = state->first_transition.current;
            }

            if (state->second_duration != 0) {
                state->second_duration--;
                if (state->second_duration == 0)
                    second_done = 1;
            } else {
                func_080E064C(&state->second_transition);
                g_control_flags_03000940.bldalpha_hi = state->second_transition.current;
                if (func_080E0690(&state->second_transition))
                    second_done = 1;
                second = state->second_transition.current;
            }

            state->first = first;
            state->second = second;
            if (first_done && second_done) {
                state->index++;
                if (state->index >= state->sequence->count) {
                    if (state->flags & 1)
                        state->index = 0;
                    else
                        desc->phase = 2;
                }
                if (desc->phase != 2)
                    func_080D3BD0(state);
                else if (state->flags & 2)
                    g_control_flags_03000940.bldcnt_lo = 0;
            }
        }
        break;
    }
    return 0;
}
