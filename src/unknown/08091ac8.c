#include "ffta/unsigned_types.h"
struct BattleTransitionSavedState {
    u32 unknown00;
    void *owned_buffer;
    u8 unknown08[4];
    u8 transfer_request[28];
    u8 sequence_request[32];
    u8 saved_enable, saved_mask, saved_level, saved_fade;
    u8 unknown4c[72];
};
struct TransitionShadowBytes {
    u8 unknown00[74];
    volatile u8 enable, mask, level, fade;
};
struct TransitionBufferOwner { u8 unknown00[20]; u8 *buffer; };
extern struct TransitionShadowBytes SavedTransitionShadow;
extern struct TransitionBufferOwner SavedTransitionBuffers;
extern void (*const SavedTransitionClear)(void *, u32);
extern void (*const SavedTransitionCopy)(void *, const void *, u32);
extern const u8 TransitionPackedTiles[], TransitionMapRows[];
extern u8 TransitionPaletteDestination[];
extern void *AllocateSavedTransition(u32);
extern void DecodeSavedTransition(void *, const u8 *);
extern void QueueSavedTransitionCopy(void *, const void *, void *, u16);
extern void QueueSavedTransitionSequence(void *, const void *, void *, u16, u16, u16, u16);
extern const u8 *GetSavedTransitionPalette(u32);
typedef char saved_state_size[(sizeof(struct BattleTransitionSavedState) == 148) ? 1 : -1];

struct BattleTransitionSavedState *CreateBattleTransitionSavedState(void)
{
    struct BattleTransitionSavedState *state;
    state = AllocateSavedTransition(148);
    SavedTransitionClear(state, 148);
    state->owned_buffer = AllocateSavedTransition(1920);
    DecodeSavedTransition(state->owned_buffer, TransitionPackedTiles);
    QueueSavedTransitionCopy(state->transfer_request, state->owned_buffer,
                             (void *)0x06009c00, 960);
    QueueSavedTransitionSequence(state->sequence_request, TransitionMapRows,
                                 SavedTransitionBuffers.buffer + 652, 20, 3, 40, 64);
    {
        struct TransitionShadowBytes *shadow = &SavedTransitionShadow;
        u32 enable_offset;
        volatile u8 *first_address;
        volatile u8 *enable;
        u32 first_value;
        u8 *first_output;
        u32 zero;
        volatile u8 *mask;
        volatile u8 *level;
        volatile u8 *fade;
        u32 value;
        u8 *saved_cursor;
        u8 *fade_output;
        volatile u8 *enable_write;
        /* Retain the observed address/cursor roles; every constrained operand
           is initialized from the real state, shadow object or loaded byte. */
        enable_offset = 74;
        first_address = (volatile u8 *)(enable_offset + (u32)shadow);
        enable = first_address;
        first_value = *first_address;
        first_output = &state->saved_enable;
        zero = 0;
        *first_output = first_value;
        mask = &shadow->mask;
        value = *mask;
        saved_cursor = &state->saved_mask;
        *saved_cursor = value;
        level = &shadow->level;
        value = *level;
        ++saved_cursor;
        *saved_cursor = value;
        fade = &shadow->fade;
        value = *fade;
        fade_output = &state->saved_fade;
        *fade_output = value;
        enable_write = enable;
        (void)*enable_write;
        *enable_write = 68;
        (void)*mask;
        *mask = 59;
        (void)*level;
        *level = zero;
        (void)*fade;
        *fade = 16;
    }
    {
        void (*const *copy)(void *, const void *, u32) = &SavedTransitionCopy;
        u8 *destination = TransitionPaletteDestination;
        const u8 *palette = GetSavedTransitionPalette(10);
        (*copy)(destination, palette, 32);
    }
    return state;
}
