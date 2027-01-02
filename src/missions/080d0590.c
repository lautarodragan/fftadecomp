#include "abi/upstream/shubshub/headers-bad4d0d19d61/script_entry.h" /* Imported from https://github.com/shubshub/fftadecomp; commit e1149cf7e771448e8d531abeded13923916237fc; src/080D0590.c; SHA256 11866a7cebdab9592512582a23ee5ff2a58b14d0dd67404cf2e6af9b996256a1; upstream contributors; original notices retained; no additional license grant inferred. Local adaptation: hex dump removed from a comment. */

/* Complete [0x080D0590, 0x080D0AB0): 1312 bytes, 592 instructions, twenty-six
 * literal words in seven pools.
 */

typedef struct {
    u16 mission_id : 10;
    u16 unknown_0A : 6;
    u8 unknown_flags_low : 2;
    u8 status : 3;
    u8 unknown_flags_high : 3;
    u8 unknown_03;
    u8 unknown_04[12];
} __attribute__((packed)) MissionRecordView;

/* One 0x46-byte row.  Byte 2 is declared as src/080D29D4.c declares it and
 * the halfword at 0x41 as src/080D2D54.c declares it.  The three-bit filter
 * straddles bytes 3 and 4; a row with a non-zero filter is only eligible for
 * a caller that passes the same value. */
typedef struct {
    u8 unknown_00[2];
    u8 behavior_code : 3;
    u8 icon_group : 3;
    u8 unknown_02_high : 2;
    u16 unknown_03_low : 7;
    u16 filter : 3;
    u16 unknown_04_high : 6;
    u8 unknown_05[0x3C];
    u16 flags;
    u8 unknown_43[2];
    u8 unknown_45;
} __attribute__((packed)) MissionDefinitionRuleView;

typedef struct MissionRecordNode {
    MissionRecordView *mission;
    struct MissionRecordNode *previous;
    struct MissionRecordNode *next;
} MissionRecordNode;

/* The 6-byte record as src/080D0F74.c declares it; the state holds five of
 * them at 0x2E34. */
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

typedef struct {
    u8 unknown_00[0x25C8];
    MissionRecordNode nodes[64];
    MissionRecordNode *head;
    u8 unknown_28CC[0x568];
    ActionEntry records[5];
} MissionRecordListState;

extern MissionRecordListState gMissionRecordList __asm__("g_state_02000000");
extern const MissionDefinitionRuleView gMissionDefinitionRules[] __asm__("g_table_0855AE4C");
extern void (*g_callbacks_0836D4B8[])(void *, u32);
extern u8 func_080C9540(u16 bitIndex);
extern u8 func_08036330(u8 selector);

/* An inlined copy of func_080D2FB8 (src/080D2FB8.c). */
static inline u32 inlined_080D2FB8(u16 id)
{
    u16 relative = id - 0x150;

    if (relative <= 0x16) {
        return 1;
    }
    return 0;
}

/* Whether the zero-terminated pointer list already holds the item.  The scan
 * is expanded five times below; the ROM has no out-of-line copy of it. */
static inline u32 contains(MissionRecordView **records, MissionRecordView *mission)
{
    while (*records != 0) {
        if (*records++ == mission)
            return 1;
    }
    return 0;
}

/* Fills output with up to capacity eligible items and returns how many were
 * written.  The list is cleared first and stays zero-terminated, which is
 * what contains() relies on.  Items with status 0 outside the 0x150 range
 * each take one place without being written.  Then come the rows whose low
 * field is 3 or 5 (and item 0xF), then one row of kind 2 unless a status-0
 * item of that kind was seen, then rows of kind 1 and kind 0 in turn until
 * two searches in a row find nothing.  A row whose low field is 1 also needs
 * one of the five records with category 0.  Selected items get status 1;
 * when the list did not fill up, the status-1 items left out get status 2. */
u32 SelectMissionRecordsForListing(MissionRecordView **output, u32 capacity, u32 filter) __asm__("func_080D0590");
u32 SelectMissionRecordsForListing(MissionRecordView **output, u32 capacity, u32 filter)
{
    MissionRecordView **start = output;
    u32 remaining = capacity;
    u32 count = 0;
    MissionRecordNode *node;
    MissionRecordView *mission;
    const MissionDefinitionRuleView *metadata;
    u8 unused;
    /* In the first three walks, whether a status-0 item of kind 2 was seen.
     * In the alternating search after them, its state: kind 1 is wanted
     * while the low seven bits are zero and kind 0 otherwise, and bit 7 is
     * set after a search that found nothing.  One variable, r10 throughout. */
    u8 flag;
    s32 i;

    g_callbacks_0836D4B8[0](output, capacity * sizeof(*output));
    if (gMissionRecordList.head == 0)
        return 0;
    unused = 0;
    for (i = 0; i < 5; i++) {
        ActionEntry *record = &gMissionRecordList.records[i];

        if (record->category == 0)
            unused++;
    }
    flag = 0;
    for (node = gMissionRecordList.head; node != 0; node = node->next) {
        mission = node->mission;
        metadata = &gMissionDefinitionRules[mission->mission_id];
        if (inlined_080D2FB8(mission->mission_id))
            continue;
        if (mission->status != 0)
            continue;
        if (contains(start, mission))
            continue;
        if (metadata->icon_group == 2)
            flag = 1;
        remaining--;
        if (remaining == 0)
            return count;
    }
    for (node = gMissionRecordList.head; node != 0; node = node->next) {
        mission = node->mission;
        metadata = &gMissionDefinitionRules[mission->mission_id];
        if (metadata->unknown_45 != 0 &&
            !func_08036330(g_table_08563A70[metadata->unknown_45].unknown_00))
            continue;
        if (metadata->behavior_code != 3 && metadata->behavior_code != 5 &&
            mission->mission_id != 0xF)
            continue;
        if (mission->status == 0)
            continue;
        if (mission->status > 2)
            continue;
        if (metadata->filter != 0 && metadata->filter != filter)
            continue;
        if ((metadata->flags & 0x400) != 0)
            continue;
        if (contains(start, mission))
            continue;
        if (metadata->behavior_code == 1) {
            if (unused == 0)
                continue;
            unused--;
        }
        *output++ = mission;
        count++;
        if (mission->status != 0)
            mission->status = 1;
        remaining--;
        if (remaining == 0)
            return count;
    }
    if (flag == 0) {
        for (node = gMissionRecordList.head; node != 0; node = node->next) {
            mission = node->mission;
            metadata = &gMissionDefinitionRules[mission->mission_id];
            if (inlined_080D2FB8(mission->mission_id))
                continue;
            if (metadata->unknown_45 != 0 &&
                !func_08036330(g_table_08563A70[metadata->unknown_45].unknown_00))
                continue;
            if (metadata->icon_group != 2)
                continue;
            if (mission->status == 0)
                continue;
            if (mission->status > 2)
                continue;
            if (metadata->filter != 0 && metadata->filter != filter)
                continue;
            if (contains(start, mission))
                continue;
            if (metadata->behavior_code == 1) {
                if (unused == 0)
                    continue;
                unused--;
            }
            *output++ = mission;
            count++;
            if (mission->status != 0)
                mission->status = 1;
            remaining--;
            if (remaining == 0)
                return count;
            break;
        }
    }
    flag = 0;
    do {
        for (node = gMissionRecordList.head; node != 0; node = node->next) {
            u32 wanted;

            mission = node->mission;
            metadata = &gMissionDefinitionRules[mission->mission_id];
            if (metadata->unknown_45 != 0 &&
                !func_08036330(g_table_08563A70[metadata->unknown_45].unknown_00))
                continue;
            if (inlined_080D2FB8(mission->mission_id))
                continue;
            wanted = (flag & 0x7F) == 0;
            if (metadata->icon_group != wanted)
                continue;
            if (mission->mission_id == 0x17F &&
                (func_080C9540(0x258) || func_080C9540(0x259) ||
                 func_080C9540(0x25A) || func_080C9540(0x25B) ||
                 func_080C9540(0x25C)))
                continue;
            if (mission->status == 0)
                continue;
            if (mission->status > 2)
                continue;
            if (metadata->filter != 0 && metadata->filter != filter)
                continue;
            if (contains(start, mission))
                continue;
            if (metadata->behavior_code == 1) {
                if (unused == 0)
                    continue;
                unused--;
            }
            *output++ = mission;
            count++;
            if (mission->status != 0)
                mission->status = 1;
            remaining--;
            if (remaining == 0)
                return count;
            flag = (flag & 0x7F) == 0;
            break;
        }
        if (node == 0) {
            if ((flag & 0x80) != 0)
                break;
            flag = (flag & 0x7F) == 0;
            flag |= 0x80;
        }
    } while (remaining != 0);
    for (node = gMissionRecordList.head; node != 0; node = node->next) {
        mission = node->mission;
        if (mission->status == 1 && !contains(start, mission))
            mission->status = 2;
    }
    return count;
}
