/* Complete [0x080443F0, 0x080445BA): 458 bytes; 2 zero alignment bytes follow.
 * Not catalogued before; no call or pointer reference to it exists in the
 * ROM (unreferenced code). Picks one choice id of a record: the preferred id
 * if it is offered, otherwise a random one. With mode > 0 it prefers ids for
 * which func_08036440(id + 1, 0) is zero; note that the original then indexes
 * the full list, not the filtered one, when no id is preferred. */
#include "abi/interfaces/08001fec_bindings.h"

/* Same choice records as src/unknown/0804516c.c. */
typedef struct {
    u16 unknown_00;
    u8 active;
    u8 id;
} ChoiceSlot;

typedef struct {
    ChoiceSlot slots[4];
    u8 unknown_10[4];
} ChoiceRecord;

typedef struct {
    u8 unknown_00[0x67C];
    ChoiceRecord *records;
} ChoiceState;

extern ChoiceState *g_state_03002810;
extern u32 TestSceneSelectorState(u8 value, u32 mode) __asm__("func_08036440");
extern s16 NextRandom(void) __asm__("func_08002804");

#define COLLECT_CHOICE(n)                                                   \
    id = g_state_03002810->records[index].slots[n].id;                      \
    if (id != 0 || g_state_03002810->records[index].slots[n].active != 0) { \
        all[all_count++] = id;                                              \
        if (mode != 0 && !TestSceneSelectorState(id + 1, 0))                \
            open[open_count++] = id;                                        \
    }

u8 func_080443F0(u8 index, u8 preferred, s32 mode)
{
    u8 all[4];
    u8 open[4];
    s32 open_count = 0;
    s32 all_count = 0;
    s32 i;
    u8 id;

    COLLECT_CHOICE(0)
    COLLECT_CHOICE(1)
    COLLECT_CHOICE(2)
    COLLECT_CHOICE(3)
    if (mode > 0) {
        if (open_count > 0) {
            if (preferred == 0)
                return all[NextRandom() % open_count]; /* sic */
            for (i = 0; i < open_count; i++)
                if (open[i] == preferred)
                    return preferred;
            return open[NextRandom() % open_count];
        }
        if (mode == 2)
            return 0;
    }
    if (all_count > 0) {
        if (preferred != 0)
            for (i = 0; i < all_count; i++)
                if (all[i] == preferred)
                    return preferred;
        return all[NextRandom() % all_count];
    }
    return 0;
}
