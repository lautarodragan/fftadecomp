#include "abi/upstream/shubshub/headers-abf21d825bd8/script_entry.h" /* Imported from https://github.com/shubshub/fftadecomp, commit ce9961e68f9b1895829cf0e982d911f5959c1cd2; src/080D1218.c; SHA256 98e62e145b55f00528b0c898adbc306fb620b45643971008dd3d4c6c0f0bf1bb; original notices retained. Local adaptation: hex dump removed from a comment. */

/* Complete [0x080D1218, 0x080D17C4): 1452 bytes, 630 instructions, forty
 * literal words in ten pools and three alignment halfwords.
 * Copies up to capacity listed items into output: first the eligible items
 * of the low kinds 4 and 5 (bit 7 of the result records that one was
 * found), then those of 2 and 3.  When room is left and the category's
 * counter is running, a new item is built in the scratch record at
 * 0x03002850 and appended to the list, replacing an item of the 0x150
 * range or one that func_080CEF78 picks when no item is free.  Returns the
 * number written plus that bit.
 */

/* The 16-byte item as src/080CFCD0.c declares it. */
typedef struct {
    u16 id : 10;
    u16 countdown : 8;
    u8 status : 3;
    u8 unknown_15 : 3;
    u8 unknown_03;
    u8 unknown_04[2];
    u16 field_06;
    u16 unknown_08;
    u16 unknown_0A;
    u16 unknown_0C;
    u16 unknown_0E;
} __attribute__((packed)) Item;

/* One 0x46-byte row: byte 2 as src/080D29D4.c declares it and the halfword
 * at 0x41 as src/080D0590.c declares it (read a byte at a time at
 * 0x080D128A-0x080D1298). */
typedef struct {
    u8 unknown_00[2];
    u8 unknown_02_low : 3;
    u8 kind : 3;
    u8 unknown_02_high : 2;
    u8 unknown_03[0x3E];
    u16 flags;
    u8 unknown_43[2];
    u8 unknown_45;
} __attribute__((packed)) ItemMetadata;

typedef struct ItemNode ItemNode;

struct ItemNode {
    Item *item;
    ItemNode *previous;
    ItemNode *next;
};

/* The 12-byte record as src/080D2FD8.c declares it. */
typedef struct {
    u8 unknown_00;
    u8 flags;
    u8 value;
    u8 unknown_03[9];
} Record080D2FD8;

/* A 38-byte row as src/080CFAD4.c declares it, with the halfword at +4
 * that this function reads a byte at a time (0x080D13CA-0x080D13D0). */
typedef struct {
    u8 unknown_00;
    u8 base;
    u16 duration;
    u16 item_id;
    u8 unknown_06;
    u8 chance[31];
} __attribute__((packed)) CounterDefinition;

/* The counters at 0x2CB4 are the records src/080CFA48.c reads through
 * g_state_02002CB4; 32 of them end at 0x2E34, where the records of
 * src/080D17C4.c begin.  They are a member of the same object as head
 * here: the ROM reads head as the counter base less 0x3EC (0x080D141A). */
typedef struct {
    u8 unknown_00[0x21C8];
    Item items[64];
    ItemNode nodes[64];
    ItemNode *head;
    u8 unknown_28CC[0x3E8];
    Record080D2FD8 counters[32];
} ItemListState;

extern ItemListState g_state_02000000;
extern Item data_03002850;
extern const ItemMetadata g_table_0855AE4C[];
extern const CounterDefinition g_table_085653F0[];
extern void (*g_callbacks_0836D4B8[])(void *, u32);
extern void (*data_0836D4BC)(void *destination, const void *source, u32 size);
extern u32 func_08002804(void);
extern u8 func_080C95A8(u16 index);
extern ItemNode *func_080CEF78(u8 mode, u16 status);

/* An inlined copy of func_080D2FB8 (src/080D2FB8.c). */
static inline u32 inlined_080D2FB8(u16 id)
{
    u16 relative = id - 0x150;

    if (relative <= 0x16) {
        return 1;
    }
    return 0;
}

/* The list walk of func_080D2DE0 (src/080D2DE0.c), returning the first node
 * whose item is in the 0x150 range; the ROM tests its zero result at
 * 0x080D147C-0x080D147E. */
static inline ItemNode *find_excluded_node(void)
{
    ItemNode *head = g_state_02000000.head;
    ItemNode *node;

    if (head == 0)
        return 0;
    for (node = head; node != 0; node = node->next) {
        if (inlined_080D2FB8(node->item->id))
            return node;
    }
    return 0;
}

/* find_free_item, find_node, remove_item and append_item are the text of
 * src/080CFCD0.c; the ROM has the removal three times (clears at
 * 0x080D14D6, 0x080D163A, 0x080D171A) and the append four times (copies at
 * 0x080D1506, 0x080D158A, 0x080D166A, 0x080D174A). */
static inline Item *find_free_item(void)
{
    Item *item;
    s32 i;

    for (i = 0, item = g_state_02000000.items; i < 64; i++, item++) {
        if (item->id == 0)
            return item;
    }
    return 0;
}

static inline ItemNode *find_node(Item *item)
{
    ItemNode *node;
    s32 i;

    for (i = 0, node = g_state_02000000.nodes; i < 64; i++, node++) {
        if (node->item == item)
            return node;
    }
    return 0;
}

static inline void remove_item(Item *item)
{
    ItemNode *node = find_node(item);
    ItemNode *previous = node->previous;
    ItemNode *next;

    if (previous != 0) {
        next = node->next;
        previous->next = next;
        if (next != 0)
            next->previous = previous;
    } else {
        next = node->next;
        if (next != 0)
            next->previous = previous;
        g_state_02000000.head = next;
    }
    g_callbacks_0836D4B8[0](node->item, sizeof(*node->item));
    node->item = 0;
}

static inline void append_item(Item *free_item, const Item *source)
{
    ItemNode *free_node;
    ItemNode *node;

    data_0836D4BC(free_item, source, sizeof(*free_item));
    free_node = find_node(0);
    node = g_state_02000000.head;
    if (node != 0) {
        for (; node->next != 0; node = node->next)
            ;
        node->next = free_node;
        free_node->item = free_item;
        free_node->next = 0;
        free_node->previous = node;
    } else {
        g_state_02000000.head = free_node;
        free_node->item = free_item;
        free_node->next = 0;
        free_node->previous = 0;
    }
}

u8 func_080D1218(Item **output, u32 capacity, u32 category)
{
    u32 remaining = capacity;
    u8 result = 0;
    ItemNode *cursor;
    Item *item;
    const ItemMetadata *metadata;
    const ScriptEntry *entry;
    Record080D2FD8 *counter;
    const CounterDefinition *definition;

    if (remaining == 0)
        return 0;
    if (g_state_02000000.head == 0)
        return 0;
    /* First the items of the low kinds 4 and 5; the list walk and the
     * script-entry pointer are written as src/080D17C4.c writes them. */
    for (cursor = g_state_02000000.head; cursor != 0; cursor = cursor->next) {
        item = cursor->item;
        metadata = &g_table_0855AE4C[item->id];
        if (inlined_080D2FB8(item->id))
            continue;
        if (item->status != 0)
            continue;
        if ((metadata->flags & 0x400) != 0)
            continue;
        if (metadata->unknown_02_low != 4 && metadata->unknown_02_low != 5)
            continue;
        entry = &g_table_08563A70[metadata->unknown_45];
        if (entry->unknown_00 != category)
            continue;
        *output++ = item;
        result = 0x80;
        remaining--;
        if (remaining == 0)
            break;
    }
    if (remaining == 0) {
        result += capacity - remaining;
        return result;
    }
    for (cursor = g_state_02000000.head; cursor != 0; cursor = cursor->next) {
        item = cursor->item;
        metadata = &g_table_0855AE4C[item->id];
        if (inlined_080D2FB8(item->id))
            continue;
        if (item->status != 0)
            continue;
        if ((metadata->flags & 0x400) != 0)
            continue;
        if (metadata->unknown_02_low != 2 && metadata->unknown_02_low != 3)
            continue;
        entry = &g_table_08563A70[metadata->unknown_45];
        if (entry->unknown_00 != category)
            continue;
        *output++ = item;
        remaining--;
        if (remaining == 0)
            break;
    }
    if (remaining == 0) {
        result += capacity - remaining;
        return result;
    }
    /* Room is left: if the category's counter runs (flag 8, as in
     * src/080CFAD4.c), build its item and add it to the list.  The record
     * and the row are taken in the order of src/080CFA48.c. */
    counter = &g_state_02000000.counters[category];
    definition = &g_table_085653F0[category];
    if (counter->flags & 8) {
        Item *created = &data_03002850;
        Item *free_item;
        ItemNode *node;

        g_callbacks_0836D4B8[0](created, sizeof(*created));
        created->id = definition->item_id;
        created->countdown = 0;
        created->status = 0;
        created->unknown_03 = func_080C95A8(category + 0x14);
        created->field_06 = (s16)func_08002804() % 310;
        node = find_excluded_node();
        /* No item is placed yet.  On the empty-list path the ROM still sets
         * the search result to null (movs r0, #0 at 0x080D1424) before it
         * branches to 0x080D155E. */
        free_item = 0;
        if (node != 0) {
            remove_item(node->item);
            free_item = find_free_item();
            append_item(free_item, created);
        } else {
            free_item = find_free_item();
            if (free_item != 0) {
                append_item(free_item, created);
            } else {
                node = func_080CEF78(2, 2);
                if (node != 0) {
                    remove_item(node->item);
                    free_item = find_free_item();
                    append_item(free_item, created);
                } else {
                    node = func_080CEF78(0, 3);
                    if (node != 0) {
                        remove_item(node->item);
                        free_item = find_free_item();
                        append_item(free_item, created);
                    }
                }
            }
        }
        if (free_item != 0) {
            *output = free_item;
            remaining--;
        }
    }
    result += capacity - remaining;
    return result;
}
