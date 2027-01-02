/* Method-local interface declarations from the frozen build. */
#include "ffta/unsigned_types.h"
struct State {u32 values[24];u8 mode;u8 unknown;u8 count;u8 gap[3];u16 saved_display_control;u16 saved_display_mode;u16 padding;u16 state;u16 depth;u16 stack[34];};
struct PolicyState {u8 unknown;u8 flags;u8 active;u8 pending;u16 width;u16 height;u8 rest[64];u16 initialized;u8 tail[70];};
struct DisplayShadow {u16 control;u8 gap[72];volatile u8 mode;};
extern struct PolicyState gPolicyState;
extern struct DisplayShadow gDisplayRegisters;
extern u8 gSpritePalette[];
extern void (*gClearBytes)(void *,u32);
extern void (*gCopyBytes)(void *,const void *,u32);
extern const void *ReadPalette(u8);
extern u8 ReadSaveByte(u16);


static inline void PushCurrentState(struct State *state)
{
    state->stack[state->depth++] = state->state;
}
static inline void RequestPolicyMode(u16 value)
{
    u8 mode;
    struct PolicyState *policy;
    if (!ReadSaveByte(13)) return;
    mode = value;
    policy = &gPolicyState;
    if (policy->active) {
        if (policy->active != mode) {
            policy->flags |= 4;
            policy->pending = mode;
        }
    } else {
        gClearBytes(policy,144);
        policy->active = mode;
        policy->width = 216;
        policy->height = 152;
        if (mode) policy->initialized = 1;
    }
}
void InitializeSaveGatedSelectionState(struct State *state,const u32 *values,int count,u8 option)
{
    u32 *destination;
    const u32 *source;
    int remaining;
    u8 display_mode;
    gClearBytes(state,180);
    state->count = count;
    if (count > 0) {
        source = values;
        destination = state->values;
        remaining = count;
        do { *destination++ = *source++; } while (--remaining);
    }
    state->state = 15;
    if (option) {
        state->mode = 0;
        PushCurrentState(state);
        state->state = 11;
        PushCurrentState(state);
        state->state = 9;
        PushCurrentState(state);
        state->state = 8;
        PushCurrentState(state);
        state->state = 5;
    } else {
        state->mode = 1;
        PushCurrentState(state);
        state->state = 11;
        PushCurrentState(state);
        state->state = 9;
        PushCurrentState(state);
        state->state = 12;
    }
    PushCurrentState(state);
    state->state = 7;
    PushCurrentState(state);
    state->state = 14;
    gCopyBytes(gSpritePalette,ReadPalette(0),32);
    RequestPolicyMode(1);
    state->saved_display_control = gDisplayRegisters.control;
    state->saved_display_mode = gDisplayRegisters.mode;
    gDisplayRegisters.control |= 0x1000;
    display_mode = gDisplayRegisters.mode & 0xef;
    gDisplayRegisters.mode = display_mode;
}
