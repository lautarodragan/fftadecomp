#include "ffta/unsigned_types.h"

extern u32 Call_08096d7c(u32);
extern u32 Call_080970e8(u32, void *);
extern u32 Call_080c7ea4(void *, u32);
extern u32 Call_080c9540(u32);
extern u32 Call_08025fdc(u32);
extern u32 Call_08025f8c(u32);
extern u32 Call_080c95a8(u32);
extern u32 GetTextWidthInTiles(const void *);
extern u32 Call_080260e0(void *, u16 *);
extern u32 Call_080c8240(void *);
extern u32 Call_080cd4c0(void *);

struct MenuScene {
    u8 unknown_000[24];
    void *unit;
    u8 unknown_01c[1152 - 28];
    u8 entry_types[16];
};
struct MenuSummary {
    u8 left;
    u8 top;
    u8 width;
    u8 rows;
    u16 entries;
    u8 unknown_06[3];
    u8 flags;
};
struct MenuContext {
    u8 unknown_00[11];
    u8 column;
    u8 unknown_0c[116];
    struct MenuSummary summary;
    u8 unknown_8c[8];
    u32 *labels;
    u8 *usable;
};
struct __attribute__((packed)) PropertyRow {
    u16 name;
    u16 value;
};
extern struct MenuScene *gContextSlot_0200F438;
extern const void *const gItemWords_085567F0[];
extern const struct PropertyRow gPropertyBytes_08527244[];

#define SCENE gContextSlot_0200F438
#define UPDATE_MAXIMUM(number) \
    { \
        u32 width = (u16)GetTextWidthInTiles(gItemWords_085567F0[ \
            ((const struct PropertyRow *)(4 * (number) + (u32)gPropertyBytes_08527244))->name]); \
        if (width > maximum) \
            maximum = width; \
    }

/* The sum goes through a halfword, as an extra step before the byte. */
#define NEXT_SLOT() \
    { \
        u16 next = slot + 1; \
        slot = next; \
    }

void Source52_000261D8(struct MenuContext *context)
{
    struct MenuSummary *summary = &context->summary;
    u8 *descriptor;
    u8 slot = 0;
    u32 maximum = 6;
    u8 disabled;
    u8 enabled;
    u16 label;

    if (Call_080970e8(Call_08096d7c(6), SCENE->unit) != 0 && Call_080c7ea4(SCENE->unit, 3) == 13) {
        summary->entries--;
    } else {
        SCENE->entry_types[slot] = 12;
        if ((u8)Call_080c9540(2)) {
            summary->width -= 4;
            summary->left += 4;
            context->labels[slot] = 13;
        } else {
            context->labels[slot] = 12;
        }
        NEXT_SLOT();
    }

    descriptor = (u8 *)Call_080c7ea4(SCENE->unit, 34);
    disabled = Call_080c9540(2);
    if (disabled) {
        summary->entries--;
    } else {
        SCENE->entry_types[slot] = 13;
        context->labels[slot] = descriptor[1];
        if (!(u8)Call_08025fdc(6) || !(u8)Call_08025f8c(descriptor[1])
            || ((u8)Call_080c95a8(13) == 1 && descriptor[1] == 30))
            context->usable[slot] = disabled;
        UPDATE_MAXIMUM(descriptor[1]);
        NEXT_SLOT();
    }

    if (descriptor[2] == 0) {
        summary->entries--;
    } else {
        u8 *type = gContextSlot_0200F438->entry_types;

        type += slot;
        disabled = 0;
        *type = 14;
        context->labels[slot] = descriptor[2];
        if (!(u8)Call_08025fdc(7) || !(u8)Call_08025f8c(descriptor[2])
            || ((u8)Call_080c95a8(13) == 1 && descriptor[2] == 30))
            context->usable[slot] = disabled;
        UPDATE_MAXIMUM(descriptor[2]);
        NEXT_SLOT();
    }

    if (descriptor[3] == 0) {
        summary->entries--;
    } else {
        u8 *type = gContextSlot_0200F438->entry_types;

        type += slot;
        disabled = 0;
        *type = 15;
        context->labels[slot] = descriptor[3];
        if (!(u8)Call_08025f8c(descriptor[3])
            || ((u8)Call_080c95a8(13) == 1 && descriptor[3] == 30))
            context->usable[slot] = disabled;
        UPDATE_MAXIMUM(descriptor[3]);
        NEXT_SLOT();
    }

    enabled = Call_080c7ea4(SCENE->unit, 38);
    if (!(u8)Call_080260e0(SCENE->unit, &label)) {
        summary->entries--;
    } else {
        SCENE->entry_types[slot] = 16;
        context->labels[slot] = label;
        if (!(u8)Call_08025f8c(0))
            context->usable[slot] = 0;
        NEXT_SLOT();
    }

    if ((u8)Call_080c9540(2) || !enabled || (u8)Call_080c8240(SCENE->unit) || !(u8)Call_080cd4c0(SCENE->unit)) {
        summary->entries--;
    } else {
        SCENE->entry_types[slot] = 17;
        context->labels[slot] = 15;
        if (!(u8)Call_08025f8c(0))
            context->usable[slot] = 0;
    }

    summary->rows = summary->entries;
    if (summary->entries <= 5)
        /* The byte cast makes this read a halfword one, the same expression as
         * the first: gcse then keeps the first read in a second register. */
        summary->top += (u8)(6 - summary->entries) << 1;
    summary->width = maximum;
    summary->left = 28 - maximum;
    if ((u8)maximum > 10) {
        u32 increment = maximum + 245;

        context->column = increment + context->column;
    } else {
        summary->flags &= ~16;
    }
}
