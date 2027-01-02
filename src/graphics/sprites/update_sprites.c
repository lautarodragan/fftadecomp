/* 0x08010DD0 UpdateSprites */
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
extern struct SpriteRuntime gSpritePool;
extern u32 RetailCall_08010afc(struct SpriteEntry *);
extern void SelectSpriteFrame(struct SpriteEntry *);

static inline void UnlinkSpriteEntry(void *pointer)
{
    struct SpriteEntry *entry = pointer;
    struct SpriteEntry **head = 0;
    struct SpriteEntry *previous;
    struct SpriteEntry *next;

    switch (entry->list) {
    case 0: head = &gSpritePool.list0; break;
    case 1: head = &gSpritePool.list1; break;
    case 2: head = &gSpritePool.list2; break;
    case 3: head = &gSpritePool.list3; break;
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

void UpdateSprites(void)
{
    struct SpriteEntry *entry = gSpritePool.entries;
    int remaining = gSpritePool.count;

    do {
        do { if (entry->active) {
            if (RetailCall_08010afc(entry) == 0)
                UnlinkSpriteEntry(entry);
            if ((entry->flags & 6) == 0)
                SelectSpriteFrame(entry);
        }
        ++entry; } while (0);
        --remaining;
    } while (remaining > 0);
}
