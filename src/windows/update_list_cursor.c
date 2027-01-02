/* 0x08017C68 UpdateListCursor */
#include "ffta/unsigned_types.h"
typedef signed char s8;
typedef signed int s32;

struct SelectionWidget {
    void *callback;
    void *data;
    u16 animated_value;
    u16 unknown_0a;
    u16 counter;
    u16 unknown_0e;
    u8 flags;
    u8 unknown_11;
    u8 phase;
    u8 unknown_13;
};

extern const u8 SelectionPhaseDurations[];
extern const u8 SelectionPhaseSteps[];
extern u32 SelectionWidgetUnsignedRemainder(u32, u32);
extern void DispatchSelectionWidget(struct SelectionWidget *, void *);

/* The broader role of halfword8 is tentative; retain its observed arithmetic. */
void UpdateListCursor(struct SelectionWidget *widget)
{
    if (widget->callback != 0) {
        u32 flags;
        u32 animation_enabled;
        {
            u32 initial_flags = widget->flags;
            u32 initial_mask = initial_flags & 2;
            /* Preserve the original mask/capture boundary with initialized values. */
            flags = initial_flags;
            animation_enabled = initial_mask;
        }
        if (animation_enabled != 0) {
            if ((flags & 4) != 0) {
                if (widget->counter++ >= (u32)SelectionPhaseDurations[widget->phase]) {
                    if ((u32)++widget->phase > 2)
                        widget->phase = 0;
                    widget->counter = 0;
                }
            } else {
                u32 next_value;
                if ((flags & 8) != 0) {
                    const s8 *steps;
                    u8 phase;
                    s32 step;
                    {
                        const s8 *base = (const s8 *)SelectionPhaseSteps;
                        steps = base;
                    }
                    phase = widget->phase++;
                    {
                        u32 address = phase;
                        /* Keep index first in the original address addition. */
                        address += (u32)steps;
                        step = *(const s8 *)address;
                    }
                    next_value = widget->animated_value - step;
                } else {
                    const u8 *steps;
                    u8 phase;
                    u32 positioned_step;
                    {
                        const u8 *base = SelectionPhaseSteps;
                        steps = base;
                    }
                    phase = widget->phase++;
                    {
                        u32 address = phase;
                        address += (u32)steps;
                        positioned_step = (u32)*(const u8 *)address << 24;
                    }
                    /* Keep the unsigned load separate from the sign extension. */
                    next_value = widget->animated_value + ((s32)positioned_step >> 24);
                }
                widget->animated_value = next_value;
                widget->phase = SelectionWidgetUnsignedRemainder(widget->phase, 48);
            }
        }
        {
            u32 callback_enabled = flags & 1;
            /* Keep the captured flags live through the final nondestructive test. */
            if (callback_enabled != 0)
                DispatchSelectionWidget(widget, widget->callback);
        }
    }
}
