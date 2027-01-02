/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ece7856b4816550174d46a7e6e9b246a5a70a54c
 * Original file: src/0813DB44.c
 * Original SHA-256: bf3ac0b0e4ceaaf7e05023befae9124c2cd079b7da693832a40f494780617f60
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred. Local verification recorded in data/upstream-imports.json.
 */
#include "abi/interfaces/08001fec_bindings.h"

typedef struct {
    u8 phase;
    u8 channel;
    u8 unknown_02[2];
    s16 start[4];
    s16 end[4];
    s16 current[4];
    u32 frame;
    u32 duration;
} TransitionState;

extern u16 gDisplayRegisters;
extern void SetOpeningWindow(const s16 *, u8);
extern s32 InterpolateOpening(s16, s16, u16, u16);

void StepOpeningWindow(TransitionState *state)
{
    switch (state->phase) {
    case 0:
        gDisplayRegisters &= state->channel == 0 ? ~0x2000u : ~0x4000u;
        break;
    case 1:
        SetOpeningWindow(state->start, state->channel);
        gDisplayRegisters |= state->channel == 0 ? 0x2000u : 0x4000u;
        if (state->duration != 0 && ++state->frame > state->duration)
            state->phase = 0;
        break;
    case 2:
        state->current[0] = InterpolateOpening(state->start[0], state->end[0],
                                         state->duration, state->frame);
        state->current[1] = InterpolateOpening(state->start[1], state->end[1],
                                         state->duration, state->frame);
        state->current[2] = InterpolateOpening(state->start[2], state->end[2],
                                         state->duration, state->frame);
        state->current[3] = InterpolateOpening(state->start[3], state->end[3],
                                         state->duration, state->frame);
        SetOpeningWindow(state->current, state->channel);
        gDisplayRegisters |= state->channel == 0 ? 0x2000u : 0x4000u;
        if (state->frame <= state->duration)
            state->frame++;
        break;
    }
}
