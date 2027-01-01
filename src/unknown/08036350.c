typedef unsigned char u8;
typedef unsigned int u32;

struct SceneRecord {
    u8 unknown_0[3];
    u8 selector;
    u8 unknown_4[8];
};
struct SceneRecordTable {
    u8 unknown_000[176];
    struct SceneRecord records[30];
    u8 unknown_218[48];
    u8 flags;
};

extern struct SceneRecordTable data_02002C10;
extern u8 gEwramBase[];

/* Return the one-based record slot for a selector, or zero when unavailable. */
u32 ResolveCurrentSceneSelector(u32 selector_value)
{
    u8 selector = (u8)selector_value;
    struct SceneRecordTable *table = &data_02002C10;
    u8 slot;

    if (selector == 0)
        return 0;
    if ((table->flags & 1) == 0 && selector == 9)
        return 0;
    /* The second flag test goes through the EWRAM base. */
    if ((gEwramBase[0x2e58] & 2) == 0 && selector == 28)
        return 0;
    for (slot = 0; slot <= 29; ++slot) {
        if (table->records[slot].selector == selector)
            return (u8)(slot + 1);
    }
    return 0;
}
