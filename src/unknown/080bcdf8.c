#define ADDRESS_0836D4B8 0x0836d4b8

#include "ffta/unsigned_types.h"
typedef signed int s32;
struct IndicatorNode {
    u8 unknown_000[17];
    u8 visible;
    u8 unknown_012[6];
    struct IndicatorNode *next;
};
struct IndicatorContext {
    u8 unknown_000[448];
    struct IndicatorNode *head;
    u8 unknown_1c4[4];
    u8 current_mode;
    u8 attributes;
    u8 requested_mode;
    u8 flags;
    u8 unknown_1cc[4];
    u16 field_1d0;
};
typedef void (*ClearIndicatorBytes)(void *, u32);
extern void UpdateIndicatorModeOne(struct IndicatorContext *, u32);
extern void UpdateIndicatorModeTwo(struct IndicatorContext *, u32);


void AdvanceBattleIndicatorMode(struct IndicatorContext *input)
    __asm__("Source52_000BCDF8");
static inline void AdvanceBattleIndicatorModeBody(struct IndicatorContext *input)
{
    u32 all_inactive;
    u8 *mode_address;
    struct IndicatorContext *context = input;
    s32 entry_mode;
    /* Keep the native context and current-mode address across real updates. */
    do {
        mode_address = (u8 *)context + 456;
        entry_mode = *mode_address;
    } while (0);
    /* Retain the initialized signed dispatch value and explicit default arm. */
    switch (entry_mode) {
    case 0: {
        u8 *requested_address = (u8 *)context + 458;
        u32 requested_mode;
        requested_mode = *requested_address;
        if (requested_mode != 1) {
            /* Keep the two native accepted values as separate comparisons. */
            if (requested_mode != 2)
                return;
        }
        *mode_address = (u8)requested_mode;
        {
            u16 *transition_field = &context->field_1d0;
            *transition_field = (u16)requested_mode;
        }
        return;
    }
    case 1: {
        u8 *requested_address;
        u32 maintain_mode;
        struct IndicatorNode *node;
        u32 mode_after;
        u32 requested_after;
        /* Preserve the observed dispatch value, not a substituted case constant. */
        maintain_mode = 0;
        requested_address = (u8 *)context + 458;
        if (entry_mode == *requested_address)
            maintain_mode = 1;
        UpdateIndicatorModeOne(context, maintain_mode);
        mode_after = *mode_address;
        requested_after = *requested_address;
        if (mode_after == requested_after)
            return;
        {
            struct IndicatorNode **head_address = &context->head;
            /* Form the native head-cell address before the scan accumulator. */
            all_inactive = 1;
            node = *head_address;
        }
        while (node != (struct IndicatorNode *)0) {
            if (node->visible != 0)
                all_inactive = 0;
            node = node->next;
        }
        break;
    }
    case 2: {
        u32 maintain_mode;
        u8 *requested_address;
        u8 mode_after;
        struct IndicatorNode *node;
        u32 requested_after;
        maintain_mode = 0;
        requested_address = (u8 *)context + 458;
        if (entry_mode == *requested_address)
            maintain_mode = 1;
        UpdateIndicatorModeTwo(context, maintain_mode);
        mode_after = *mode_address;
        requested_after = *requested_address;
        if (mode_after == requested_after)
            return;
        {
            struct IndicatorNode **head_address = &context->head;
            /* Form the native head-cell address before the scan accumulator. */
            all_inactive = 1;
            node = *head_address;
        }
        while (node != (struct IndicatorNode *)0) {
            if (node->visible != 0)
                all_inactive = 0;
            node = node->next;
        }
        break;
    }
    default:
        return;
    }
    if (all_inactive != 0) {
        u32 saved_requested_mode;
        u8 *requested_address = (u8 *)context + 458;
        /* These callee-saved values survive the real full-context clear. */
        saved_requested_mode = *requested_address;
        {
            struct IndicatorContext *clear_context;
            ClearIndicatorBytes callback = *(ClearIndicatorBytes *)ADDRESS_0836D4B8;
            ClearIndicatorBytes clear_bytes = callback;
            /* Preserve native callback, context, then size argument formation. */
            clear_context = context;
            clear_bytes(clear_context, 536);
        }
        *requested_address = (u8)saved_requested_mode;
    }
}

void AdvanceBattleIndicatorMode(struct IndicatorContext *input)
{
    struct IndicatorContext *argument = input;
    AdvanceBattleIndicatorModeBody(argument);
}
