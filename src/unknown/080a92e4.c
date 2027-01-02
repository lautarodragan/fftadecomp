/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ee15e50544c499f1d3c7656af3908184ba3c83e1
 * Original file: src/080A92E4.c
 * Original SHA-256: 7e4b9f296abab6efc12fbfb525bb3141c20bc342db09441001504df31d2e2a6e
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 * Adaptation: include paths pinned under include/abi/upstream/shubshub/pin-ee15e505.
 * Local adaptation: hex dump removed from a comment.
 */
#include "abi/upstream/shubshub/pin-ee15e505/ffta.h"

/* 0x080A92E4..0x080A93FC: 280 bytes, including literal pools.
 */
typedef struct {
    u8 unknown_00[0x1D];
    u8 active;
    u8 unknown_1E[2];
    s16 x, height, z;
    u8 unknown_26[6];
} Effect;

typedef struct {
    u16 active;
    u16 count;
} Counter;

typedef struct {
    u8 unknown_00[0x50];
    void *list;
    Effect effects[32];
    Counter counters[2];
} EffectManager;

extern EffectManager data_0200F9E8;
extern void func_080A8BC4(void *list, Effect *slot, s16 mode, s16 x, s16 height,
                          s16 z, s32 effect, Counter *counters, EffectManager *manager);

/* The next active effect at (x, z), from *cursor on.  The caller's cursor
 * stays in its stack frame (sp + 0x14, address kept in r8) because its
 * address is passed here. */
static inline Effect *next_at(EffectManager *manager, s16 x, s16 z, int *cursor)
{
    int i;

    for (i = *cursor; i < 32; i++) {
        if (manager->effects[i].active && manager->effects[i].x == x &&
            manager->effects[i].z == z) {
            *cursor = i + 1;
            return &manager->effects[i];
        }
    }
    return 0;
}

static inline Effect *first_free(EffectManager *manager)
{
    int i;

    for (i = 0; i < 32; i++) {
        if (!manager->effects[i].active)
            return &manager->effects[i];
    }
    return 0;
}

void func_080A92E4(s16 mode, s16 x, s16 height, s16 z, s32 effect)
{
    Effect *slot;
    int cursor = 0;
    int i;

    do {
        slot = next_at(&data_0200F9E8, x, z, &cursor);
        if (slot)
            height += 8;
    } while (slot);
    slot = first_free(&data_0200F9E8);
    if (slot) {
        func_080A8BC4(data_0200F9E8.list, slot, mode, x, height, z, effect,
                      data_0200F9E8.counters, &data_0200F9E8);
        for (i = 0; i < 2; i++) {
            if (data_0200F9E8.counters[i].active)
                data_0200F9E8.counters[i].count++;
        }
    }
}
