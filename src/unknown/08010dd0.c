typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
struct SpriteEntry {
    u8 active;
    u8 unknown_01[19];
    u16 flags;
    u8 unknown_16[6];
    u8 list;
    u8 unknown_1d[27];
    struct SpriteEntry *previous;
    struct SpriteEntry *next;
};
struct SpriteRuntime {
    u16 count;
    u16 unknown_02;
    struct SpriteEntry *list2;
    struct SpriteEntry *list0;
    struct SpriteEntry *list1;
    struct SpriteEntry *list3;
    struct SpriteEntry *entries;
};
extern struct SpriteRuntime data_02009170;
extern u32 RetailCall_08010afc(struct SpriteEntry *);
extern void RetailCall_08010d2c(struct SpriteEntry *);

static inline void UnlinkSpriteEntry(void *pointer)
{
    struct SpriteEntry *entry = pointer;
    struct SpriteEntry **head = 0;
    struct SpriteEntry *previous;
    struct SpriteEntry *next;

    switch (entry->list) {
    case 0: head = &data_02009170.list0; break;
    case 1: head = &data_02009170.list1; break;
    case 2: head = &data_02009170.list2; break;
    case 3: head = &data_02009170.list3; break;
    }
    previous = entry->previous;
    next = entry->next;
    if (previous)
        previous->next = next;
    else
        *head = next;
    if (next)
        next->previous = previous;
    entry->active = 0;
}

void CoreFrontier_00010DD0(void)
{
    struct SpriteEntry *entry = data_02009170.entries;
    int remaining = data_02009170.count;

    do {
        do { if (entry->active) {
            if (RetailCall_08010afc(entry) == 0)
                UnlinkSpriteEntry(entry);
            if ((entry->flags & 6) == 0)
                RetailCall_08010d2c(entry);
        }
        ++entry; } while (0);
        --remaining;
    } while (remaining > 0);
}
