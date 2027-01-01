/* Inventory scan idiom adapted from shubshub/fftadecomp
 * ce9961e68f9b1895829cf0e982d911f5959c1cd2, src/0808CBDC.c.
 * Sorting and writeback reconstructed from the complete original 0808D0C4 ASM.
 */
typedef unsigned char u8;
typedef unsigned short u16;
typedef signed short s16;
typedef unsigned int u32;
typedef signed int s32;

typedef struct {
    u16 item;
    u8 quantity;
    u8 reserved;
} InventoryRecord;

typedef struct {
    u8 unknown00[8];
    u8 category;
    u8 unknown09[23];
} ItemDefinition;

typedef struct {
    s32 item;
    s32 captured;
} InventorySortPair;

extern InventoryRecord data_02001940[];
extern const ItemDefinition data_0851D180[];
extern void func_08087D98(InventorySortPair *, s32, s32, s32);

static inline u8 CaptureCategoryRecords(const InventoryRecord *inventory,
        s32 length, s32 lower, s32 upper, InventoryRecord *items, u16 *slots)
{
    s32 count = 0;
    s32 i;
    for (i = 0; i < length; i++) {
        s32 category = data_0851D180[inventory[i].item].category;
        if (category >= lower && category < upper && inventory[i].quantity) {
            slots[count] = i;
            items[count] = inventory[i];
            count++;
        }
    }
    return count;
}

#define CAPTURE_CATEGORY(lower, upper) \
    { \
        first_count = CaptureCategoryRecords(data_02001940, 361, lower, upper, \
                items, slots); \
        count = first_count; \
        second_count = CaptureCategoryRecords(data_02001940 + 361, 14, lower, upper, \
                items + count, slots + count); \
        count += second_count; \
    }

/* Complete 0x0808D0C4..0x0808D554, including all intermediate literal pools. */
u32 Source52_0008D0C4(u16 category, const u8 *unused)
{
    InventoryRecord items[256];
    u16 slots[256];
    InventorySortPair pairs[256];
    u8 first_count, second_count;
    s32 count, i;

    if (category == 0)
        CAPTURE_CATEGORY(21, 24)
    else if (category == 1)
        CAPTURE_CATEGORY(24, 27)
    else if (category == 2)
        CAPTURE_CATEGORY(1, 20)
    else if (category == 3)
        CAPTURE_CATEGORY(20, 21)
    else if (category == 4)
        CAPTURE_CATEGORY(27, 30)
    else
        CAPTURE_CATEGORY(30, 31)

    for (i = 0; i < count; i++) {
        pairs[i].item = items[i].item;
        if (i < first_count)
            pairs[i].captured = i;
        else
            pairs[i].captured = i | 0x8000;
    }
    func_08087D98(pairs, 0, count - 1, 0);
    /* Records captured from the 14 overflow slots carry bit 15. The slot list is
     * indexed by the output position, as in the original. */
    for (i = 0; i < count; i++) {
        u16 captured = pairs[i].captured;
        if ((s16)captured >= 0) {
            InventoryRecord *destination = &data_02001940[slots[i]];
            *destination = items[captured];
        } else {
            /* Byte offset first, then base and mask, each one instruction away
             * from its use: loop.c's first pass then leaves both in the loop
             * and its second pass hoists them after the slot cursor, the
             * original's preheader order. */
            u32 offset = slots[i] * sizeof(InventoryRecord);
            InventoryRecord *overflow = data_02001940 + 361;
            u32 index_mask = 0x7fff;
            InventoryRecord *destination = (InventoryRecord *)((u8 *)overflow + offset);
            captured &= index_mask;
            *destination = items[captured];
        }
    }
    return count;
}
