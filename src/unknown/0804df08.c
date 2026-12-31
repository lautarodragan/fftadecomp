// Complete target [0x0804DF08, 0x0804E006), 254 bytes, plus 2 bytes of
// trailing alignment.
/* Blend keyframe step: find the keyframe pair around the cursor, write
 * BLDALPHA (interpolated, or the last keyframe's values once the cursor has
 * passed the final pair), advance the cursor and return 1 when there is no
 * next keyframe. Sibling with the same interpolation:
 * src/vendor/shubshub/08006720.c.
 *
 * Disclosed lever: Zero() is always 0 (the upper half of a u16), and only
 * combine folds it. Combine runs after life analysis and does not shrink the
 * live sets, so the value it reads stays live up to that point for register
 * allocation and leaves no instruction. The original's loop has index in r2,
 * following in r3 and the next-key offset in r4; that needs index live through
 * the loop tests to its exits (`current + Zero(index)` right after the loop,
 * so index conflicts with the r0/r1 time and cursor temporaries) and
 * following live a little longer than the loop (`Zero(following)` in the
 * last-keyframe arm), so that global allocation takes index before
 * following. With both, the `mov r1, r9` reload of blend for `current` is
 * reused for `next` as in the original. `current` is set in two steps
 * (`blend->keys`, then `+= index`) so loop.c does not take it as an induction
 * variable: the original recomputes it each pass and reduces only the
 * next-key offset. */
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

/* Always 0: the upper half of a u16. Only combine folds it, so the value
 * it reads stays live up to this point for register allocation. */
static inline u32 Zero(s32 value)
{
    return (u16)value >> 16;
}

u8 CoreRegion_0004DF08(void)
{
    BlendState *blend = func_0804CAB0();
    BlendKeyframe *current;
    BlendKeyframe *next;
    s32 index = 0;
    s32 following;

    for (index = 0; ; index++) {
        current = blend->keys;
        current += index;
        following = index + 1;
        next = following < 2 ? &blend->keys[following] : 0;
        if (next == 0)
            break;
        if (current->time <= blend->cursor && blend->cursor < next->time)
            break;
    }

    if (current + Zero(index) != 0) {
        if (next == 0) {
            g_control_flags_03000940.bldalpha_lo = current->first;
            g_control_flags_03000940.bldalpha_hi = current->second + Zero(following);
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
