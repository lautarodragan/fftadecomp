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
};

extern u8 gEwramBase[];

/* Find a one-based slot in a caller-provided 30-record table. */
u32 FindSceneSelectorRecord(u32 selector_value, struct SceneRecordTable *table)
{
    u8 selector = (u8)selector_value;
    u8 slot;

    if ((gEwramBase[0x2e58] & 1) == 0 && selector == 9)
        return 0;
    if ((gEwramBase[0x2e58] & 2) == 0 && selector == 28)
        return 0;
    for (slot = 0; slot <= 29; ++slot) {
        if (table->records[slot].selector == selector)
            return (u8)(slot + 1);
    }
    return 0;
}
