#include "abi/upstream/shubshub/headers-bad4d0d19d61/script_entry.h" /* Imported from https://github.com/shubshub/fftadecomp; commit e1149cf7e771448e8d531abeded13923916237fc; src/080D0F74.c; SHA256 f28e8327c95307368a41053f75acb7520b7c8da04bc1d1c92dcb6402641f6fb8; upstream contributors; original notices retained; no additional license grant inferred. Local adaptation: hex dump removed from a comment. */

/* Complete [0x080D0F74, 0x080D1218): 676 bytes, 290 instructions, fourteen
 * literal words in eight pools.
 */

typedef struct {
    u16 id : 10;
    u16 unknown_0A : 6;
    u8 unknown_flags_low : 2;
    u8 status : 3;
    u8 unknown_flags_high : 3;
    u8 unknown_03;
    u8 unknown_04[12];
} __attribute__((packed)) Item;

typedef struct ItemNode {
    Item *item;
    struct ItemNode *previous;
    struct ItemNode *next;
} ItemNode;

typedef struct {
    u8 unknown_00[0x25C8];
    ItemNode nodes[64];
    ItemNode *head;
} ItemListState;

/* One of four 4-byte effects at 0x12 of a 0x46-byte row: a flag index below
 * 0x600 or a counter index from 0x600 up, an operation (1 add, 2 subtract,
 * 3 set) and its signed operand. */
typedef struct {
    u16 index;
    u8 operation;
    s8 operand;
} __attribute__((packed)) ItemEffect;

typedef struct {
    u8 unknown_00[0x12];
    ItemEffect effects[4];
    u8 unknown_22[0x24];
} __attribute__((packed)) ItemMetadata;

/* The 6-byte entry as src/08044158.c declares it (every caller passes an
 * element of that file's entries[] at 0x224), except bits 23..31, which that
 * file leaves as `u8 unknown_17 : 1; u8 unknown_03_byte;` and which are
 * declared here as src/080445DC.c declares them. */
typedef struct {
    u8 category : 3;
    u8 unknown_03 : 5;
    u8 unknown_08 : 7;
    u8 disabled : 1;
    u8 selection : 5;
    u8 primary : 1;
    u8 secondary : 1;
    u8 resource : 8;
    u8 unknown_1f : 1;
    u16 id : 9;
    u16 unknown_29 : 7;
} __attribute__((packed)) ActionEntry;

extern ItemListState g_state_02000000;
extern const ItemMetadata g_table_0855AE4C[];
extern void (*g_callbacks_0836D4B8[])(void *, u32);
extern u8 func_080C9540(u16 bitIndex);
extern void func_080C9574(u16 bitIndex, u16 enabled);
extern u8 func_080C95A8(u16 index);
extern void func_080C95C0(u16 index, u32 value);
extern void func_080CFA48(u8 index);
extern u8 func_08036330(u8 selector);

/* An inlined copy of func_080D2DE0 (src/080D2DE0.c). */
static inline Item *inlined_080D2DE0(u16 id)
{
    ItemNode *head = g_state_02000000.head;
    ItemNode *node;

    if (head == 0)
        return 0;
    for (node = head; node != 0; node = node->next) {
        Item *item = node->item;

        if (item->id == id)
            return item;
    }
    return 0;
}

void func_080D0F74(ActionEntry *entry)
{
    if (entry->unknown_1f) {
        entry->unknown_1f = 0;
        if (entry->id != 0) {
            const ItemMetadata *metadata = &g_table_0855AE4C[entry->id];
            s32 i;

            if (entry->unknown_29 == 100)
                func_080C9574(entry->id + 0x2FF, 1);
            for (i = 0; i < 2; i++) {
                s32 offset;
                u16 index;
                u16 value;

                if (entry->unknown_29 != 0)
                    offset = 0;
                else
                    offset = 2;
                index = metadata->effects[i + offset].index;

                switch (metadata->effects[i + offset].operation) {
                case 1:
                    if (index > 0x5FF) {
                        index -= 0x600;
                        value = func_080C95A8(index) + metadata->effects[i + offset].operand;
                        if (value > 0xFF)
                            value = 0xFF;
                        func_080C95C0(index, (u8)value);
                    }
                    break;
                case 2:
                    if (index > 0x5FF) {
                        index -= 0x600;
                        value = func_080C95A8(index);
                        if (value > metadata->effects[i + offset].operand)
                            value -= metadata->effects[i + offset].operand;
                        else
                            value = 0;
                        func_080C95C0(index, (u8)value);
                    }
                    break;
                case 3:
                    if (index > 0x5FF) {
                        index -= 0x600;
                        func_080C95C0(index, (u8)metadata->effects[i + offset].operand);
                    } else {
                        if (metadata->effects[i + offset].operand != 0)
                            func_080C9574(index, 1);
                        else
                            func_080C9574(index, 0);
                        if (index >= 0x587 && index <= 0x59E && !func_080C9540(index))
                            func_080CFA48(index + 0x80);
                    }
                    break;
                }
            }
            if (entry->id == 0x6E) {
                if (func_080C95A8(0x81) <= 3)
                    func_080C9574(0x582, 1);
                else
                    func_080C9574(0x583, 1);
                func_080C95C0(0x81, 0);
            } else if (entry->id == 0x2E) {
                func_080C9574(0x36D, 0);
            }
        }
        entry->secondary = 0;
        entry->primary = 1;
        entry->disabled = 1;
        if (entry->id != 0)
            inlined_080D2DE0(entry->id)->status = 0;
        entry->unknown_29 = 0x78;
        entry->selection = func_08036330(g_table_08563A70[entry->resource].unknown_00);
    } else {
        g_callbacks_0836D4B8[0](entry, sizeof(*entry));
    }
}
