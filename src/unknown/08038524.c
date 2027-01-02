#include "ffta/unsigned_types.h"

/* The 64-entry item table of src/unknown/08038564.c and 080385a8.c. */
struct ItemSlot {
    u8 item;
    u8 unknown01;
    u16 count;
};

struct ItemSlotState {
    u8 unknown0000[0x2b08];
    struct ItemSlot slots[64];
};

extern struct ItemSlotState gSavedImage;

/* Exchange one slot's item: store the new one and return the old one. The
 * caller in src/inventory/0804afe0.c writes the result back to the record it
 * took the new item from, like its twin ReplaceLawCardAt
 * (src/laws/cards/replace_law_card_at.c). */
u16 SetMissionItemOccupancy(u16 item, u16 index)
{
    u16 old = gSavedImage.slots[index].item;

    gSavedImage.slots[index].item = item;
    return old;
}
