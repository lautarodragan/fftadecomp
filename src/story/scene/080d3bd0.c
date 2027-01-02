#include "abi/upstream/shubshub/control_flags.h"

typedef struct SequenceRamp {
    u16 value;
    s16 remaining;
    s16 error;
    u16 step;
    u16 period;
    u16 magnitude;
} SequenceRamp;

typedef struct SequenceContext {
    const u8 *definition;
    u8 flags;
    u8 channelMode;
    u8 unknown06[2];
    u8 currentA, currentB;
    u8 unknown0A[2];
    u16 index;
    u16 holdA, holdB;
    u16 unknown12;
    SequenceRamp rampA, rampB;
} SequenceContext;

extern void InitializeSequenceRamp(SequenceRamp *, s32, s32, s32);
#define SHADOW g_control_flags_03000940

struct SequenceEntry {
    u16 duration;
    u8 targetA;
    u8 targetB;
} __attribute__((packed));
struct SequenceDefinition {
    u8 unknown00[4];
    u16 count;
    struct SequenceEntry entries[1];
} __attribute__((packed));

void LoadNextSequenceTransition(SequenceContext *context)
    __asm__("RemainingBand43_000D3BD0");

void LoadNextSequenceTransition(SequenceContext *context)
{
    const struct SequenceDefinition *definition = (const struct SequenceDefinition *)context->definition;
    const struct SequenceEntry *entry;
    u32 sentinel = 0xFFFF;

    for (;;) {
        entry = &definition->entries[context->index];
        if (entry->duration != sentinel)
            goto transition;
        context->currentA = entry->targetA;
        context->currentB = entry->targetB;
        context->index++;
        if (context->index >= definition->count && (context->flags & 1))
            context->index = 0;
    }
transition:
    context->holdA = 0;
    context->holdB = 0;
    if (entry->targetA != context->currentA)
        InitializeSequenceRamp(&context->rampA, context->currentA, entry->targetA, (s16)entry->duration);
    else
        context->holdA = entry->duration;
    if (context->channelMode == 1 && entry->targetB != context->currentB)
        InitializeSequenceRamp(&context->rampB, context->currentB, entry->targetB, (s16)entry->duration);
    else
        context->holdB = entry->duration;
    if (context->channelMode == 1) {
        SHADOW.bldalpha_lo = context->currentA;
        SHADOW.bldalpha_hi = context->currentB;
    } else {
        SHADOW.bldy_lo = context->currentA;
    }
}
