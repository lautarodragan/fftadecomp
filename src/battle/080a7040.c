#include "abi/upstream/shubshub/headers-bad4d0d19d61/ffta.h" /* Imported from https://github.com/shubshub/fftadecomp; commit e1149cf7e771448e8d531abeded13923916237fc; src/080A7040.c; SHA256 237b01e6a36ff3083c2123ae63988b0f90a20523eb1c71bf61c1df8139276290; upstream contributors; original notices retained; no additional license grant inferred. Local adaptation: hex dump removed from a comment. */

/* Complete [0x080A7040, 0x080A7138): 248 bytes, 118 instructions, including
 * the two-word literal pool at 0x080A70B4.
 *
 * For each usable state of the collection and each of its flagged entries,
 * asks CalculateProgressionValueAdjustment for an adjustment and records a positive one for the
 * state's object in the 13-slot table of src/080A7138.c.
 */
typedef struct {
    void *data;
} Object;

typedef struct {
    Object *object;
    u8 unknown_04[5];
    u8 status;
    u16 unknown_0a;
    u16 flags;
    u16 unknown_0e;
    union {
        u32 conditions;
        struct {
            u16 type;
            u16 unknown_12;
        } fields;
    } value;
    u8 unknown_14[0x0c];
} SelectionInfo;

typedef struct {
    SelectionInfo info;
    u8 unknown_20[0x0c];
} SelectionEntry;

typedef struct {
    SelectionInfo info;
    SelectionEntry entries[15];
    u8 unknown_2b4[0x0c];
    u8 count;
} SelectionState;

typedef struct {
    SelectionState states[14];
    u8 unknown_26b8[5];
    u8 count;
} SelectionCollection;

typedef struct {
    Object *reference;
    u16 adjustment;
    u16 unknown_06;
} ValueEntry;

u8 UnitField19IsZero(const void *object) __asm__("func_080C8280");
s32 CalculateProgressionValueAdjustment(void *unit, void *other) __asm__("func_0812E5B4");

/* Records an adjustment for one object in the 13-slot table: the first slot
 * that is empty or already holds the object takes it, unless that slot's
 * adjustment is already as large (0x080A70F4..0x080A7118).  The ROM has no
 * out-of-line copy and no second expansion of it. */
static inline void record_larger_adjustment(ValueEntry *entries, Object *reference, u16 adjustment)
{
    s32 i;

    for (i = 0; i < 13; i++) {
        if (entries[i].reference != 0 && entries[i].reference != reference)
            continue;
        if (entries[i].adjustment >= adjustment)
            break;
        entries[i].reference = reference;
        entries[i].adjustment = adjustment;
        break;
    }
}

void CollectPositiveProgressionAdjustments(void *result, SelectionCollection *collection, ValueEntry *entries) __asm__("func_080A7040");
void CollectPositiveProgressionAdjustments(void *result, SelectionCollection *collection, ValueEntry *entries)
{
    s32 i, j;
    s32 state_count, entry_count;
    SelectionState *state;
    SelectionInfo *info;
    SelectionInfo *entry;
    s32 adjustment;

    state_count = collection->count;
    for (i = 0; i < state_count; i++) {
        state = &collection->states[i];
        info = &state->info;
        if (info->object == 0)
            continue;
        if (info->status == 11)
            continue;
        if (info->status == 12)
            continue;
        if (UnitField19IsZero(info->object->data) == 1)
            continue;
        if (info->value.fields.type == 0x109)
            continue;

        entry_count = state->count;
        for (j = 0; j < entry_count; j++) {
            if (state->count < j)
                entry = 0;
            else
                entry = &state->entries[j].info;
            if (!(entry->flags & 0x80))
                continue;
            if (entry->flags & 0x40)
                continue;
            /* The ROM narrows the result to s16 (lsls/asrs #16 at 0x080A70E6). */
            adjustment = (s16)CalculateProgressionValueAdjustment(info->object->data, entry->object->data);
            if (adjustment <= 0)
                continue;
            record_larger_adjustment(entries, info->object, adjustment);
        }
    }
}
