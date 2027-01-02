#include "abi/upstream/shubshub/headers-bad4d0d19d61/ffta.h" /* Imported from https://github.com/shubshub/fftadecomp; commit e1149cf7e771448e8d531abeded13923916237fc; src/080D2BF4.c; SHA256 d76fd4d50bc7d8ce21f5c6734fcc97c2e97058277e4514b21ae4d0dff39d172c; upstream contributors; original notices retained; no additional license grant inferred. Local adaptation: hex dump removed from a comment. */

typedef struct {
    u16 id : 10;
    u16 flags : 6;
    u8 unknown_02[2];
    u8 first;
    u8 second;
} __attribute__((packed)) Item;

typedef struct ItemNode {
    Item *item;
    u32 unknown_04;
    struct ItemNode *next;
} ItemNode;

typedef struct {
    u8 unknown_00[0x28C8];
    ItemNode *head;
    u8 unknown_28CC[0x135C];
    u16 field_3C28;
} ItemListState;

/* One 16-byte row.  This function reads field_09 to field_0C. */
typedef struct {
    u8 unknown_00[9];
    u8 field_09;
    u8 field_0A;
    u8 field_0B;
    u8 field_0C;
    u8 unknown_0D[3];
} Entry080D2BF4;

extern ItemListState g_state_02000000;
extern const Entry080D2BF4 g_table_08521214[];

/* An inlined copy of func_080D2DE0 (src/080D2DE0.c). */
static inline Item *find_item(u16 id)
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

/* Complete [0x080D2BF4, 0x080D2CC2): 206 bytes, 92 instructions,
 * including pools.
 */
u8 func_080D2BF4(u8 category)
{
    u8 total = 0;
    u16 id = g_state_02000000.field_3C28;

    if (id != 0) {
        Item *item = find_item(id);
        u8 first;
        u8 second;

        first = item->first;
        if (first) {
            const Entry080D2BF4 *entry = &g_table_08521214[first];

            switch (category) {
            case 10:
                total += entry->field_09;
                break;
            case 11:
                total += entry->field_0A;
                break;
            case 12:
                total += entry->field_0B;
                break;
            case 13:
                total += entry->field_0C;
                break;
            }
        }
        second = item->second;
        if (second) {
            const Entry080D2BF4 *entry = &g_table_08521214[second];

            switch (category) {
            case 10:
                total += entry->field_09;
                break;
            case 11:
                total += entry->field_0A;
                break;
            case 12:
                total += entry->field_0B;
                break;
            case 13:
                total += entry->field_0C;
                break;
            }
        }
    }
    return total;
}
