/* 0x0814914C InitializePathSearches */
typedef unsigned char u8;
typedef unsigned int u32;

#define BATTLE_OBJECT_COUNT (*gPathSearchCount)
#define BATTLE_OBJECT_LIST (*gPathSearches)
#define BATTLE_OBJECT_STRIDE 0x98a
#define BATTLE_OBJECT_STATE_OFFSET 0x980
#define BATTLE_OBJECT_STATE_COPY_SOURCE (gClearBytes)

extern void CallR2Trampoline(void *destination, u32 length, u32 target);

extern volatile u8 gPathSearchCount[];
extern u8 * volatile gPathSearches[];
extern const u32 gClearBytes[];

/* Publish an object pool and initialize each eight-byte observed state record. */
void InitializePathSearches(u8 *object, int count)
{
    u8 *current;
    int index;

    BATTLE_OBJECT_LIST = object;
    BATTLE_OBJECT_COUNT = count;
    current = object;
    index = 0;
    if (index < count) {
        const u32 *copy_source = BATTLE_OBJECT_STATE_COPY_SOURCE;

        do {
            CallR2Trampoline(current + BATTLE_OBJECT_STATE_OFFSET, 8,
                             *copy_source);
            ++index;
            current += BATTLE_OBJECT_STRIDE;
        /* The retail loop rereads the published byte count after every call. */
        } while (index < BATTLE_OBJECT_COUNT);
    }
}
