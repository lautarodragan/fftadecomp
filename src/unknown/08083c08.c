/* Related upstream reuse/adaptation, not same-address upstream source.
 * https://github.com/shubshub/fftadecomp
 * commit aac1e1343862fc1cfc96148120ca2c6e1336334b, src/080846B0.c
 * Git blob f2ceffd7ade328371890719cb98e51d1516cb16e, upstream contributors.
 * The proven 204B record/input/page source is adapted to the full original
 * asm/core_frontier_27_34/CoreScene34_00083C08.s. Target-specific preview,
 * direct commands, helper routes and snapshots follow that original ASM.
 */
#include "ffta.h"

typedef struct {
    u16 id;
    u16 flags;
    u8 unknown_04[8];
    u16 value;
    u8 kind;
    u8 unknown_0F;
    u8 preview_kind;
    u8 unknown_11[3];
} MenuEntry;

typedef struct {
    u8 unknown_00[0x18];
    MenuEntry *entries;
} EntryTable;

typedef struct {
    u8 unknown_00[0x16];
    u8 page_size;
    u8 unknown_17;
    u16 count;
    u16 offset;
    u8 unknown_1C[4];
} MenuList;

typedef struct {
    u8 unknown_00[0x11];
    u8 row;
    u8 unknown_12[2];
} MenuCursor;

typedef struct {
    u8 unknown_00[0x36];
    u8 cancel;
    u8 unknown_37;
    u16 value;
    u8 flag;
    u8 unknown_3B[3];
    u16 action;
    u16 selected_id;
    u8 unknown_42[6];
    EntryTable *primary;
    u8 panel[0x2C];
    MenuList list;
    MenuCursor cursor;
    u8 settings[0x14];
    u8 unknown_C0[8];
    EntryTable *secondary;
} MenuRecord;

typedef struct {
    u8 unknown_0000[0x42B];
    u8 delay;
    u8 unknown_042C[0x95D - 0x42C];
    u8 preview_enabled;
    u8 unknown_095E[0x2C88 - 0x95E];
    MenuRecord records[0];
} MenuState;

typedef struct {
    u16 held;
    u16 pressed;
    u16 repeated;
} InputState;

extern InputState data_03000000;
extern MenuState *data_03002818;
extern u16 GetListIndex(MenuList *list, u32 row);
extern u16 CountVisibleListRows(MenuList *list);
extern u8 CanScrollList(MenuList *list, u16 direction);
extern void func_08080F68(MenuList *list, s8 row, u8 mode, u8 style);
extern void func_0807BCD8(u8 kind);
extern void UpdateScrollArrowFlags(void *control);
extern void func_08141540(u16 song_id);
extern void func_080837AC(u32 index, u8 direction, s8 row, u8 refresh);

/* One owner's view of the state: its 204-byte record starts at 0x2C88. */
typedef struct {
    u8 unknown_0000[0x2C88];
    MenuRecord record;
} MenuSlot;

static inline u8 CursorRow(MenuCursor *cursor) { return cursor->row; }
/* A separate signed load of the same byte, as in the original. */
static inline s32 SignedCursorRow(MenuCursor *cursor) { return *(s8 *)&cursor->row; }

u8 CoreScene34_00083C08(u32 index)
{
    u8 old_row;
    u8 next;
    MenuCursor *cursor;

    if (data_03002818->delay) {
        data_03002818->delay--;
        return 6;
    }
    if (data_03000000.pressed == 4) {
        u16 selected = GetListIndex(&data_03002818->records[index].list,
            SignedCursorRow(&data_03002818->records[index].cursor));
        MenuSlot *slot = (MenuSlot *)((u8 *)data_03002818 + index * sizeof(MenuRecord));
        EntryTable *table = data_03002818->records[index].primary;
        s32 position = (s8)selected;
        MenuEntry *entries = table->entries;
        MenuEntry *entry = (MenuEntry *)(position * sizeof(MenuEntry) + (u32)entries);
        slot->record.value = entry->value;
        if (entry->value == 0) {
            func_08141540(106);
            return 6;
        }
        return 10;
    }
    if (data_03000000.pressed == 1) {
        data_03002818->records[index].action = 1;
    } else if (data_03000000.pressed == 2) {
        data_03002818->records[index].action = 2;
    } else if (data_03000000.repeated == 128) {
        MenuSlot *slot = (MenuSlot *)(index * sizeof(MenuRecord) + (u32)data_03002818);
        cursor = &slot->record.cursor; old_row = CursorRow(cursor);
        next = SignedCursorRow(cursor) + 1;
        if (data_03000000.held & 512) {
            u16 page, offset, count;
            s16 row;
            /* The one-trip loop weights the page read, so the page and the
             * slot base are allocated ahead of the offset. */
            do { page = slot->record.list.page_size; } while (0);
            offset = slot->record.list.offset;
            count = slot->record.list.count;
            row = slot->record.cursor.row;

            if (offset + row < count - 1) {
                if (offset + page < count) {
                    if (offset + page * 2 < count)
                        slot->record.list.offset = offset + page;
                    else
                        slot->record.list.offset = offset + page - (offset + page * 2 - count);
                    func_08141540(109);
                    UpdateScrollArrowFlags(data_03002818->records[index].settings);
                    return 4;
                } else {
                    if (page > count)
                        next = count - 1;
                    else
                        next = page - 1;
                }
            }
        }
        if (data_03002818->preview_enabled) {
            EntryTable *table = data_03002818->records[index].secondary;
            u16 selected = GetListIndex(&data_03002818->records[index].list, (s8)next);
            func_0807BCD8(table->entries[selected].preview_kind);
        }
        if ((s8)next < CountVisibleListRows(&data_03002818->records[index].list)) {
            func_08141540(109);
            func_08080F68(&data_03002818->records[index].list, (s8)old_row, 12, 11);
            func_080837AC(index, 128, (s8)next, 0);
        } else if (CanScrollList(&data_03002818->records[index].list, 128)) {
            func_08141540(109);
            func_08080F68(&data_03002818->records[index].list, (s8)old_row, 12, 11);
            func_080837AC(index, 128, (s8)next, 1);
            return 7;
        }
    } else if (data_03000000.repeated == 64) {
        MenuSlot *slot = (MenuSlot *)(index * sizeof(MenuRecord) + (u32)data_03002818);
        cursor = &slot->record.cursor; old_row = CursorRow(cursor);
        next = SignedCursorRow(cursor) - 1;
        if (data_03000000.held & 512) {
            u16 page, offset, row; /* same lever as above */
            do { page = slot->record.list.page_size; } while (0);
            offset = slot->record.list.offset;
            row = slot->record.cursor.row;

            if (offset == 0) {
                if (row != 0)
                    next = 0;
            } else {
                if (offset - page >= 0)
                    slot->record.list.offset = offset - page;
                else
                    slot->record.list.offset = 0;
                func_08141540(109);
                UpdateScrollArrowFlags(data_03002818->records[index].settings);
                return 4;
            }
        }
        if (data_03002818->preview_enabled) {
            EntryTable *table = data_03002818->records[index].secondary;
            u16 selected = GetListIndex(&data_03002818->records[index].list, (s8)next);
            func_0807BCD8(table->entries[selected].preview_kind);
        }
        if ((s8)next >= 0) {
            func_08141540(109);
            func_08080F68(&data_03002818->records[index].list, (s8)old_row, 12, 11);
            func_080837AC(index, 64, (s8)next, 0);
        } else if (CanScrollList(&data_03002818->records[index].list, 64)) {
            func_08141540(109);
            func_08080F68(&data_03002818->records[index].list, (s8)old_row, 12, 11);
            func_080837AC(index, 64, (s8)next, 1);
            return 7;
        }
    } else if (data_03000000.pressed == 32) {
        data_03002818->records[index].action = 32;
    } else if (data_03000000.pressed == 16) {
        data_03002818->records[index].action = 16;
    }
    return 6;
}
