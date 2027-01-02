/* 0x081484CC FreeFinishedPaletteEffect */
typedef unsigned int u32;
struct RangeRequestNode {
    unsigned char unknown_prefix[36];
    struct RangeRequestNode *previous;
    struct RangeRequestNode *next;
};
struct RangeRequestPool {
    void *allocator;
    struct RangeRequestNode *head;
};
extern struct RangeRequestPool gPaletteEffects;
extern u32 IsPaletteEffectFinished(struct RangeRequestNode *request);
extern struct RangeRequestNode *GetPaletteEffect(struct RangeRequestNode *request);
extern void FreeMemory(void *allocator, struct RangeRequestNode *node);

struct RangeRequestNode *FreeFinishedPaletteEffect(struct RangeRequestNode *request);
struct RangeRequestNode *FreeFinishedPaletteEffect(struct RangeRequestNode *request)
{
    if (request && IsPaletteEffectFinished(request)) {
        struct RangeRequestNode *node = GetPaletteEffect(request);
        if (node) {
            struct RangeRequestNode *previous = node->previous;
            struct RangeRequestNode *next = node->next;
            if (previous) {
                previous->next = next;
                next->previous = previous;
            } else {
                gPaletteEffects.head = next;
                next->previous = previous;
            }
            FreeMemory(gPaletteEffects.allocator, node);
        }
        return 0;
    }
    return request;
}
