typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct AnimationState AnimationState;
typedef void (*AnimationCallback)(void *context, AnimationState *state);

struct AnimationState {
    AnimationCallback callback;
    u32 unknown04;
    u16 value;
    u8 unknown0A[6];
    u8 flags;
    u8 unknown11;
    u8 sampleIndex;
};

extern const s8 animationDeltas[];
extern const s8 animationSamples[];
extern u32 AnimationRemainder(u32 value, u32 modulus);
extern void DispatchAnimationCallback(void *context, AnimationState *state,
                                      AnimationCallback callback);

void AdvanceAnimationState(void *context, AnimationState *state, u32 advance)
    __asm__("CoreScene34_000812E8");
void AdvanceAnimationState(void *context, AnimationState *state, u32 advance)
{
    u8 flags;

    if (state->callback == 0)
        return;

    flags = state->flags;
    if (advance != 0 && (flags & 2) != 0) {
        u32 modulus;
        u32 remainderIndex;

        if ((flags & 128) == 0) {
            const s8 *table = animationDeltas;
            u32 address;
            u32 sample;
            u8 index;

            index = (*(volatile u8 *)&state->sampleIndex)++;
            address = index;
            address += (u32)table;
            sample = *(const u8 *)address;
            state->value = (s8)sample + state->value;
            remainderIndex = *(volatile u8 *)&state->sampleIndex;
            modulus = 48;
        } else {
            const s8 *table = animationSamples;
            u32 address;
            u32 sample;
            u8 index;

            index = (*(volatile u8 *)&state->sampleIndex)++;
            address = index;
            address += (u32)table;
            sample = *(const u8 *)address;
            state->value = (s8)sample;
            remainderIndex = *(volatile u8 *)&state->sampleIndex;
            modulus = 40;
        }
        state->sampleIndex = AnimationRemainder(remainderIndex, modulus);
    }
    {
        u32 dispatch = 1;

        dispatch &= flags;
        if (dispatch != 0)
            DispatchAnimationCallback(context, state, state->callback);
    }
}
