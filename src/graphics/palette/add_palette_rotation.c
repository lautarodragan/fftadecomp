/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ece7856b4816550174d46a7e6e9b246a5a70a54c
 * Original file: src/08146FB8.c
 * Original SHA-256: fbc5c0cd51221f1d2c8908b7c7651cf1f0324880dc5fa8c3b4e0be07bb2e764a
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred. Local verification recorded in data/upstream-imports.json.
 */
#include "abi/interfaces/08001fec_bindings.h"

typedef struct {
    u16 current;
    u16 target;
    u16 first;
    u16 second;
    u8 unknown_08[8];
    u8 active;
    u8 unknown_11[7];
} RangeData;

typedef struct Interval {
    u16 kind;
    u16 setting;
    u16 flags;
    u16 first;
    u16 last;
    u8 unknown_0a[2];
    RangeData range;
    struct Interval *previous;
    struct Interval *next;
} Interval;

typedef struct {
    void *allocator;
    Interval *head;
} IntervalList;

typedef void (*BufferInitializer)(void *, u32);
extern IntervalList gPaletteEffects;
extern BufferInitializer gClearBytes[];
extern void StopPaletteEffectsInRange(u16 first, u16 last, u16 flags);
extern void *AllocateMemory(void *allocator, u32 size);
extern void *GetPaletteEffectHandle(Interval *entry);

static inline Interval *allocate_interval(void)
{
    IntervalList *list = &gPaletteEffects;
    Interval *entry = AllocateMemory(list->allocator, sizeof(*entry));
    Interval *tail;

    gClearBytes[0](entry, sizeof(*entry));
    if (list->head == 0) {
        list->head = entry;
        entry->previous = 0;
        entry->next = 0;
    } else {
        tail = list->head;
        while (tail->next != 0)
            tail = tail->next;
        tail->next = entry;
        entry->previous = tail;
        entry->next = 0;
    }
    return entry;
}

static inline void initialize_range(RangeData *range, u16 amount, u16 value)
{
    range->current = range->target = amount;
    range->first = range->second = value;
    range->active = 1;
}

void *AddPaletteRotation(u16 first, u16 last, u16 amount, u16 setting,
                    u16 value)
{
    Interval *entry;

    StopPaletteEffectsInRange(first, last, 30);
    entry = allocate_interval();
    if (entry == 0)
        return 0;
    if (amount == 0)
        amount = 1;
    initialize_range(&entry->range, amount, value);
    entry->first = first;
    entry->last = last;
    entry->setting = setting;
    entry->flags = 2;
    entry->kind = 1;
    return GetPaletteEffectHandle(entry);
}
