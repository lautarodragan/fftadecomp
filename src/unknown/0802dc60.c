#include "abi/upstream/shubshub/headers-bad4d0d19d61/ffta.h" /* Imported from https://github.com/shubshub/fftadecomp; commit e1149cf7e771448e8d531abeded13923916237fc; src/0802DC60.c; SHA256 4712f99e7e0b5849af113fa3e6b6b9a73f5f38633c5823550f083c559a22d0d5; upstream contributors; original notices retained; no additional license grant inferred. Local adaptation: hex dump removed from a comment. */

/* Complete [0x0802DC60, 0x0802DD58): 248 bytes, 117 instructions, including
 * the two-word literal pool at 0x0802DD28.
 */

typedef struct {
    u16 group : 4;
    u16 count : 7;
    u16 active : 1;
    u16 unknown_0C : 4;
    u16 unknown_10 : 3;
    u16 unknown_13 : 5;
    u8 unknown_03;
} __attribute__((packed)) GroupRecord;

typedef struct {
    u8 unknown_00[0xD];
    u8 unknown_0D;
    u8 unknown_0E[2];
} SelectionEntry;

typedef struct Unit Unit;

extern GroupRecord data_02003C3C[24];
extern const SelectionEntry g_table_08528F34[];

extern GroupRecord *func_0802DF50(void);
extern Unit *func_0802DE58(const GroupRecord *key);
extern u8 func_0802DF90(const Unit *unit);

void func_0802DC60(u8 id, u8 selector, u8 active)
{
    GroupRecord *record = func_0802DF50();
    GroupRecord *entry;
    Unit *unit;
    s32 matches;
    s32 i;

    if (record == 0 || id == 0xFF)
        return;

    entry = data_02003C3C;
    matches = 0;
    for (i = 0; i < 24; i++, entry++) {
        if (entry->count != 0 && entry->group == id)
            matches++;
    }
    if (matches > 1)
        return;

    record->group = id;
    record->count = selector;
    record->active = active != 0;
    record->unknown_0C = (g_table_08528F34 + selector)->unknown_0D;
    unit = func_0802DE58(record);
    if (unit == 0) {
        record->unknown_10 = 0;
        record->unknown_13 = 0;
        record->unknown_03 = 0;
    } else {
        record->unknown_10 = func_0802DF90(unit);
        record->unknown_13 = 0;
        record->unknown_03 = 0;
    }
}
