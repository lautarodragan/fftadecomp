/* Pure-C candidate, 45 of 254 bytes differ. The rest of the body matches;
 * the original keeps current = blend + index*4 unreduced while next uses a
 * strength-reduced offset (r4 = 4, 8, ...). Every loop spelling tried here
 * (while/for, separate following index, GetKey inline helper, cur+1, u8/u16
 * index) either reduces both pointers or neither. Sibling with the same
 * keyframe interpolation: src/vendor/shubshub/08006720.c. */
#include "abi/upstream/shubshub/ffta.h"
#include "abi/upstream/shubshub/control_flags.h"

typedef struct {
    s16 time;
    u8 first;
    u8 second;
} BlendKeyframe;

typedef struct {
    BlendKeyframe keys[2];
    s16 cursor;
} BlendState;

extern BlendState *func_0804CAB0(void);

u8 CoreRegion_0004DF08(void)
{
    BlendState *blend = func_0804CAB0();
    BlendKeyframe *current;
    BlendKeyframe *next;
    s32 index = 0;
    s32 following;

    for (index = 0; ; index++) {
        current = &blend->keys[index];
        next = index + 1 < 2 ? &blend->keys[index + 1] : 0;
        if (next == 0)
            break;
        if (current->time <= blend->cursor && blend->cursor < next->time)
            break;
    }

    if (current != 0) {
        if (next == 0) {
            g_control_flags_03000940.bldalpha_lo = current->first;
            g_control_flags_03000940.bldalpha_hi = current->second;
        } else {
            s16 elapsed = blend->cursor - current->time;
            s16 duration = next->time - current->time;
            u8 next_first = next->first;
            u8 current_first = current->first;
            s16 second_delta = next->second - current->second;

            g_control_flags_03000940.bldalpha_lo =
                current_first + (next_first - current_first) * elapsed / duration;
            g_control_flags_03000940.bldalpha_hi =
                current->second + second_delta * elapsed / duration;
        }
    }
    blend->cursor++;
    if (next == 0)
        return 1;
    return 0;
}
