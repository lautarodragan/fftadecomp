/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/08147124.c
 * Original SHA-256: a80234ceec005d99a9148b780e7c8ae62958607dc7b834a408ab8e41a0c2b642
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 * Local adaptation: hex dump removed from a comment.
 */
#include "abi/upstream/shubshub/ffta.h"

typedef struct {
    const void *data;
    u16 count;
    u16 current;
    u16 target;
    u8 unknown_0A[10];
    u16 first;
    u16 second;
} RangeData08147124;

typedef struct Interval08147124 {
    u16 kind;
    u16 setting;
    u16 flags;
    u16 first;
    u16 last;
    u8 unknown_0A[2];
    RangeData08147124 range;
    struct Interval08147124 *previous;
    struct Interval08147124 *next;
} Interval08147124;

typedef struct {
    void *allocator;
    Interval08147124 *head;
} IntervalList08147124;

typedef void (*BufferInitializer08147124)(void *, u32);

extern IntervalList08147124 gPaletteEffects;
extern BufferInitializer08147124 gClearBytes[];
extern void StopPaletteEffectsInRange(u16 first, u16 last, u16 flags);
extern void *AllocateMemory(void *allocator, u32 size);
extern void *GetPaletteEffectHandle(Interval08147124 *entry);

static inline Interval08147124 *allocate_interval(void)
{
    IntervalList08147124 *list = &gPaletteEffects;
    Interval08147124 *entry = AllocateMemory(list->allocator, sizeof(*entry));
    Interval08147124 *tail;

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

static inline void initialize_range(RangeData08147124 *range, u16 amount,
                                    u16 value, const void *data)
{
    range->current = range->target = amount;
    range->first = range->second = value;
    range->data = data;
    range->count = 0;
}

/* Target: complete [0x08147124, 0x081471E0), 188 bytes.
 */
void *AddPaletteFrames(u16 first, u16 last, u16 amount, u16 setting,
                    u16 value, const void *data)
{
    Interval08147124 *entry;

    StopPaletteEffectsInRange(first, last, 31);
    entry = allocate_interval();
    if (entry == 0)
        return 0;
    if (amount == 0)
        amount = 1;
    if (value == 0)
        value = 1;
    initialize_range(&entry->range, amount, value, data);
    entry->first = first;
    entry->last = last;
    entry->setting = setting;
    entry->flags = 8;
    entry->kind = 1;
    return GetPaletteEffectHandle(entry);
}
