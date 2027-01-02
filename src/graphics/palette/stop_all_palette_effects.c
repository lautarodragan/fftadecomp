/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ece7856b4816550174d46a7e6e9b246a5a70a54c
 * Original file: src/08148540.c
 * Original SHA-256: d5ee3ed12ac633e6a1f1105cc520ea361e472b8698c2c31a4e92499587cd25c6
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred. Local verification recorded in data/upstream-imports.json.
 */
#include "abi/interfaces/08001fec_bindings.h"

typedef struct EffectNode EffectNode;
struct EffectNode {
    u8 unknown_00[0x24];
    EffectNode *previous;
    EffectNode *next;
};

typedef struct {
    void *allocator;
    EffectNode *head;
} EffectManager;

extern EffectManager gPaletteEffects;
extern EffectNode *GetPaletteEffect(void *handle);
extern void FreeMemory(void *owner, u8 *allocation);

void StopAllPaletteEffects(void)
{
    EffectNode *current;

    for (current = gPaletteEffects.head; current; current = current->next)
    {
        EffectNode *node = GetPaletteEffect(current);
        if (node)
        {
            EffectNode *previous = node->previous;
            EffectNode *next = node->next;

            if (previous)
            {
                previous->next = next;
                next->previous = previous;
            }
            else
            {
                gPaletteEffects.head = next;
                next->previous = previous;
            }
            FreeMemory(gPaletteEffects.allocator, (u8 *)node);
        }
    }
}
