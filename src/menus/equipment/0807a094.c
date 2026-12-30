/* CoreScene34_0007A094: [0x0807A094, 0x0807A6CC), 1592 bytes.  Builds the
 * item rows of an equipment list: the five mode arms scan the inventory and
 * the extra bank for one category range, then either every collected item
 * becomes a row (unavailable when used up or refused by func_080CB48C) or,
 * with save flag 2, refused items are skipped.  Written from the matched
 * sibling src/menus/equipment/080799c0.c (same scans and output loops; no
 * list header, no selected-row output).
 *
 * Three source facts (lane 13; patterns.md):
 * - The save flags are read inside five nested `do { } while (0)`.  This is
 *   an allocation-priority lever, not a known source shape: flow weights the
 *   reference by loop depth, which lifts the save base (CSE derives it from
 *   the inventory pointer as `inventory - 0x1940`) above GCSE's hoisted
 *   copy of g_table_0851D180, so the base gets sl as in the original (fewer
 *   than five levels: 36 bytes short, the table pointer keeps sl).  Found
 *   with a per-pseudo LA_REFS probe of a diagnostic agbcc.
 * - The skip test of the filtered loop is `skip = 1; skip &= r;` (regmove
 *   ties the AND to the constant's register, `ands r1, r0`), as the
 *   unfiltered loop's availability test.
 * - Each output loop has its own row cursor and the filtered loop reads
 *   equipped/quantity straight from the item: the stores through a
 *   block-local cursor do not kill the item loads, so CSE keeps the loaded
 *   bytes (quantity as a QImode copy, spilled with strb).
 * Upstream type reuse: shubshub/fftadecomp
 * aac1e1343862fc1cfc96148120ca2c6e1336334b, Parked/080799C0/080799C0.c.
 */
#include "abi/upstream/shubshub/pin-f6df61ff/ffta.h"

typedef struct {
    u16 id;
    u8 quantity;
    u8 equipped;
} ItemStock;

typedef struct {
    u16 name;
    u16 description;
    u8 unknown_04[4];
    u8 category;
    u8 unknown_09[0x17];
} ItemDefinition;

typedef struct {
    u8 unknown_0000[0x1940];
    ItemStock inventory[361];
    ItemStock extra[14];
    u8 unknown_1F1C[0x2FC1 - 0x1F1C];
    u8 flags;
} SaveInventory;

typedef struct {
    u8 unknown_000[0xC1F];
    u8 slot;
    u8 unknown_C20[0x1D0C - 0xC20];
    void *unit;
} EquipmentState;

typedef struct {
    u16 position;
    u16 unavailable;
    u16 id;
    u16 unknown_06;
    u32 name;
    u16 description;
    u8 equipped;
    u8 quantity;
    u8 bank;
    u8 unknown_11;
    u16 slot;
} EquipmentRow;

typedef struct EquipmentList {
    s32 count;
    const u8 *const *strings;
    u32 unknown_08;
    u8 x, y, width, height;
    u16 tile;
    u8 style, unknown_13;
    u16 first_row;
    u8 row_height, unknown_17;
    EquipmentRow *rows;
    u8 unknown_1C[0x230 - 0x1C];
    EquipmentRow entries[0];
} EquipmentList;

extern SaveInventory g_state_02000000;
extern const u8 *const g_table_08526680[];
extern const ItemDefinition g_table_0851D180[];
extern EquipmentState *data_03002818;
extern u32 func_080CB48C(void *object, u16 entry, u8 slot);

static inline u8 collect(const ItemStock *stock, s32 length, s32 low, s32 high,
                         ItemStock *items, u16 *indices)
{
    s32 count = 0;
    s32 i;

    for (i = 0; i < length; i++) {
        s32 category = g_table_0851D180[stock[i].id].category;
        if (category >= low && category < high && stock[i].quantity) {
            indices[count] = i;
            items[count] = stock[i];
            count++;
        }
    }
    return count;
}

static inline void set_item(EquipmentRow *row, const ItemStock *item,
                            const ItemDefinition *definitions)
{
    row->id = item->id;
    row->name = definitions[item->id].name;
    row->description = definitions[item->id].description;
    row->equipped = item->equipped;
    row->quantity = item->quantity;
}

s32 CoreScene34_0007A094(u16 mode, EquipmentList *list)
{
    ItemStock items[256];
    u16 indices[256];
    EquipmentRow *initial_rows;
    s32 count;
    u8 inventory_count;
    s32 extra_count;
    s32 total, i;
    u16 first;
    u8 flags;

    initial_rows = list->entries;
    list->rows = initial_rows;

    if (mode == 0) {
        inventory_count = collect(g_state_02000000.inventory, 361, 21, 24, items, indices);
        total = inventory_count;
        extra_count = collect(g_state_02000000.extra, 14, 21, 24,
                              items + total, indices + total);
        total += extra_count;
    } else if (mode == 1) {
        inventory_count = collect(g_state_02000000.inventory, 361, 24, 27, items, indices);
        total = inventory_count;
        extra_count = collect(g_state_02000000.extra, 14, 24, 27,
                              items + total, indices + total);
        total += extra_count;
    } else if (mode == 2) {
        inventory_count = collect(g_state_02000000.inventory, 361, 1, 20, items, indices);
        total = inventory_count;
        extra_count = collect(g_state_02000000.extra, 14, 1, 20,
                              items + total, indices + total);
        total += extra_count;
    } else if (mode == 3) {
        inventory_count = collect(g_state_02000000.inventory, 361, 20, 21, items, indices);
        total = inventory_count;
        extra_count = collect(g_state_02000000.extra, 14, 20, 21,
                              items + total, indices + total);
        total += extra_count;
    } else {
        inventory_count = collect(g_state_02000000.inventory, 361, 27, 30, items, indices);
        total = inventory_count;
        extra_count = collect(g_state_02000000.extra, 14, 27, 30,
                              items + total, indices + total);
        total += extra_count;
    }
    count = 0;
    /* The bank tests compare the scan ordinal with each scan count alone. */
    do {
        do {
            do {
                do {
                    do {
                        flags = g_state_02000000.flags & 2;
                    } while (0);
                } while (0);
            } while (0);
        } while (0);
    } while (0);
    if (!flags) {
        first = 0xFFFF;
        i = 0;
        if (i < total) {
            const ItemDefinition *definitions = g_table_0851D180;
            u16 *index_cursor;
            ItemStock *item_cursor;
            EquipmentRow *rows;
            EquipmentRow *row;
            index_cursor = indices;
            item_cursor = items;
            rows = initial_rows;
            row = rows;
            do {
                s32 unavailable;
                if (item_cursor->equipped >= item_cursor->quantity)
                    unavailable = 1;
                else {
                    u32 r = func_080CB48C(data_03002818->unit, item_cursor->id, data_03002818->slot);
                    unavailable = 1;
                    unavailable &= r;
                }
                if (!unavailable && first == 0xFFFF)
                    first = count;
                row->unavailable = unavailable;
                row->position = i;
                row->id = item_cursor->id;
                row->name = definitions[item_cursor->id].name;
                row->description = definitions[item_cursor->id].description;
                row->equipped = item_cursor->equipped;
                row->quantity = item_cursor->quantity;
                if (i < inventory_count) {
                    row->bank = 0;
                    row->slot = *index_cursor;
                } else if (i < extra_count) {
                    rows[count].bank = 1;
                    rows[count].slot = *index_cursor;
                } else {
                    rows[count].bank = 2;
                    rows[count].slot = *index_cursor;
                }
                row++;
                count++;
                index_cursor++;
                item_cursor++;
                i++;
            } while (i < total);
        }
    } else {
        i = 0;
        if (i < total) {
            u16 *index_cursor = indices;
            ItemStock *item_cursor = items;
            EquipmentRow *rows = initial_rows;
            EquipmentRow *row = rows;
            do {
                s32 unavailable = 0;
                {
                    u32 r = func_080CB48C(data_03002818->unit, item_cursor->id, data_03002818->slot);
                    u32 skip = 1;
                    skip &= r;
                    if (skip)
                        goto next_item;
                }
                if (item_cursor->equipped >= item_cursor->quantity)
                    unavailable = 1;
                row->unavailable = unavailable;
                row->position = count;
                row->id = item_cursor->id;
                row->name = g_table_0851D180[item_cursor->id].name;
                row->description = g_table_0851D180[item_cursor->id].description;
                row->equipped = item_cursor->equipped;
                row->quantity = item_cursor->quantity;
                if (i < inventory_count) {
                    row->bank = 0;
                    row->slot = *index_cursor;
                } else if (i < extra_count) {
                    rows[count].bank = 1;
                    rows[count].slot = *index_cursor;
                } else {
                    rows[count].bank = 2;
                    rows[count].slot = *index_cursor;
                }
                row++;
                count++;
    next_item:
                index_cursor++;
                item_cursor++;
                i++;
            } while (i < total);
        }
    }

    list->count = count;
    return count;
}
