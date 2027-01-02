/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/081471E0.c
 * Original SHA-256: ab807aca41e9dfa17a2d24b53dd01f593df8509ecd513ff4734b1b0eaf9bba38
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
#include "abi/upstream/shubshub/ffta.h"

typedef struct {
    u16 enabled;
    u16 phase;
    u16 duration;
    u16 unknown_06;
    void *data;
    void *context;
    u8 unknown_10[8];
} EffectPayload;

typedef struct EffectNode EffectNode;
struct EffectNode {
    u16 type;
    u16 flags;
    u16 handler;
    u16 group;
    u16 identifier;
    u16 unknown_0A;
    EffectPayload payload;
    EffectNode *previous;
    EffectNode *next;
};

typedef struct {
    void *allocator;
    EffectNode *head;
} EffectManager;

extern EffectManager gPaletteEffects;
extern void (*gClearBytes[])(void *destination, u32 size);
extern void StopPaletteEffectsInRange(u16 group, u16 identifier, u32 mask);
extern void *AllocateMemory(void *allocator, u32 size);
extern void *GetPaletteEffectHandle(EffectNode *node);

/* 0x081471E0: 168 bytes; append and initialize an effect with a payload. */
void *AddPaletteSequence(u16 group, u16 identifier, u16 duration, u16 flags,
                   void *context, void *data)
{
    EffectNode *node;
    void *handle;

    StopPaletteEffectsInRange(group, identifier, 0x1F);
    node = AllocateMemory(gPaletteEffects.allocator, sizeof(*node));
    gClearBytes[0](node, sizeof(*node));
    if (gPaletteEffects.head == 0) {
        gPaletteEffects.head = node;
        node->previous = 0;
        node->next = 0;
    } else {
        EffectNode *last = gPaletteEffects.head;

        while (last->next)
            last = last->next;
        last->next = node;
        node->previous = last;
        node->next = 0;
    }

    if (node) {
        EffectPayload *payload = &node->payload;

        payload->phase = 0;
        payload->duration = duration;
        payload->context = context;
        payload->data = data;
        node->payload.enabled = 1;
        node->group = group;
        node->identifier = identifier;
        node->flags = flags;
        node->handler = 0x10;
        node->type = 1;
        handle = GetPaletteEffectHandle(node);
    } else {
        handle = 0;
    }
    return handle;
}
