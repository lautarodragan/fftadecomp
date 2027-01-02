#include "abi/upstream/shubshub/headers-abf21d825bd8/ffta.h" /* Imported from https://github.com/shubshub/fftadecomp, commit ce9961e68f9b1895829cf0e982d911f5959c1cd2; src/08146E54.c; SHA256 cf6c2646874f33a03d9484772802283e0e02feee542a7dfa16610c35982216fc; original notices retained. */

/* Complete [0x08146E54, 0x08146FB8), 356 bytes. */

typedef struct {
    u16 remaining;
    u16 duration;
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

typedef struct {
    u16 color;
    u16 step[3];
    s8 delta[3];
    u8 unknown_0b;
} PaletteFade;

typedef void (*BufferInitializer)(void *, u32);
extern IntervalList gPaletteEffects;
extern BufferInitializer gClearBytes[];
extern u16 gPaletteBuffer[];
extern PaletteFade gPaletteFades[];
extern void StopPaletteEffectsInRange(u16 first, u16 last, u16 flags);
extern void *AllocateMemory(void *allocator, u32 size);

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

/* As the initialize_range of 08146FB8, 08147068 and 08147124, for a range
 * with only an amount: the ROM forms &entry->range once (0x08146ECC-0x08146ED0)
 * and stores the target through it (0x08146F7C-0x08146F7E). */
static inline void initialize_range(RangeData *range, u16 amount)
{
    range->duration = range->remaining = amount;
}

Interval *AddPaletteFade(u16 first, u16 last, u16 duration, u16 setting);

Interval *AddPaletteFade(u16 first, u16 last, u16 duration, u16 setting)
{
    Interval *entry;
    u8 current[3];
    u8 target[3];
    u16 index;
    u16 channel;

    StopPaletteEffectsInRange(first, last, 29);
    entry = allocate_interval();
    if (entry == 0)
        return 0;
    for (index = first; index <= last; index++) {
        current[0] = gPaletteBuffer[index] & 0x1f;
        current[1] = (gPaletteBuffer[index] & 0x3e0) >> 5;
        current[2] = (gPaletteBuffer[index] & 0x7c00) >> 10;
        target[0] = gPaletteFades[index].color & 0x1f;
        target[1] = (gPaletteFades[index].color & 0x3e0) >> 5;
        target[2] = (gPaletteFades[index].color & 0x7c00) >> 10;
        for (channel = 0; channel <= 2; channel++) {
            gPaletteFades[index].step[channel] = duration >> 1;
            gPaletteFades[index].delta[channel] = target[channel] - current[channel];
        }
    }
    if (duration == 0)
        duration = 1;
    initialize_range(&entry->range, duration);
    entry->first = first;
    entry->last = last;
    entry->setting = setting;
    entry->flags = 1;
    entry->kind = 1;
    return entry;
}
