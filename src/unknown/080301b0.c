typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
struct MissionRecord { u16 identifier:10; u16 other:6; } __attribute__((packed));
struct MissionCollectionState { u8 unknown00[36]; struct MissionRecord *cached[16]; };
struct MissionCollectionRoot { unsigned int unknown00; struct MissionCollectionState *state; };
extern struct MissionCollectionRoot *MissionCollectionRoot;

/* The offset is scaled before the table address is formed. */
static inline struct MissionRecord **CachedSlot(struct MissionCollectionState *state, int index)
{
    u32 offset = index * sizeof(struct MissionRecord *);
    u8 *base = (u8 *)state->cached;

    return (struct MissionRecord **)(base + offset);
}

int StoreCachedMissionRecord(struct MissionRecord *record) __asm__("CoreRegion_000301B0");

/* Store the record in the first free slot, or over the one with its ID. */
int StoreCachedMissionRecord(struct MissionRecord *record)
{
    int index;

    for (index = 0; index < 16; index++) {
        struct MissionRecord **slot = CachedSlot(MissionCollectionRoot->state, index);

        if (*slot == 0 || (*slot)->identifier == 0) {
            *slot = record;
            return index;
        }
        if ((*slot)->identifier == record->identifier) {
            *slot = record;
            return index;
        }
    }
    return -1;
}
