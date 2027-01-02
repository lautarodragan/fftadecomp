#include "abi/upstream/shubshub/headers-bad4d0d19d61/ffta.h" /* Imported from https://github.com/shubshub/fftadecomp; commit e1149cf7e771448e8d531abeded13923916237fc; src/080CF690.c; SHA256 23d150c99fa766576af70d4cdb43a28c173e8360d09aa34e07a8f53b27936c50; upstream contributors; original notices retained; no additional license grant inferred. Local adaptation: hex dump removed from a comment. */

/* Complete target: [0x080CF690, 0x080CF7F4), 356 bytes, 173 instructions,
 * two literal words in two pools.
 */

/* The 6-byte record as src/080D0F74.c declares it, except bits 3..7, of which
 * this function tests bits 4..5: unknown_03 and mode are as src/080445DC.c
 * declares them.  The state holds five of them at 0x2E34, which is entries[5]
 * at 0x224 of the block at 0x02002C10 in src/08044158.c. */
enum MissionActionRecordCount { MISSION_ACTION_RECORD_COUNT = 5 };

typedef struct {
    u8 category : 3;
    u8 unknown_03 : 1;
    u8 mode : 2;
    u8 unknown_06 : 2;
    u8 unknown_08 : 7;
    u8 disabled : 1;
    u8 selection : 5;
    u8 primary : 1;
    u8 secondary : 1;
    u8 resource : 8;
    u8 unknown_1f : 1;
    u16 mission_id : 9;
    u16 unknown_29 : 7;
} __attribute__((packed)) MissionActionEntry;

typedef struct {
    u8 unknown_00[0x2E34];
    MissionActionEntry records[MISSION_ACTION_RECORD_COUNT];
} MissionActionState;

extern MissionActionState gMissionActionState __asm__("g_state_02000000");
extern u32 TestSceneSelectorState(u8 value, u32 mode) __asm__("func_08036440");

void UpdateMissionActionRecordStates(void) __asm__("func_080CF690");
void UpdateMissionActionRecordStates(void)
{
    MissionActionEntry *record;
    /* The number of occupied records in the first two loops, then the index
     * of the selected record, -1 for none: one variable, r7 throughout. */
    s32 n = 0;
    s32 i;
    s32 minimum;

    for (i = 0; i < MISSION_ACTION_RECORD_COUNT; i++) {
        record = &gMissionActionState.records[i];
        if (record->category && record->disabled && !TestSceneSelectorState(record->selection, 0)) {
            record->disabled = 0;
            break;
        }
        if (record->category)
            n++;
    }
    for (i = 0; i < MISSION_ACTION_RECORD_COUNT; i++) {
        record = &gMissionActionState.records[i];
        if (record->category && !record->primary && !record->disabled) {
            if (record->unknown_29 != 0 && record->unknown_29 != 0x78)
                record->unknown_29--;
            if (record->unknown_29 == 0) {
                record->secondary = 1;
                record->primary = 0;
                n = 0;
            }
        }
    }
    if (n == MISSION_ACTION_RECORD_COUNT) {
        minimum = 7;
        n = -1;
        for (i = 0; i < MISSION_ACTION_RECORD_COUNT; i++) {
            record = &gMissionActionState.records[i];
            if (record->secondary) {
                n = -1;
                break;
            }
            if (record->category && !record->disabled && !record->mode
                && record->unknown_29 < minimum) {
                minimum = record->unknown_29;
                n = i;
            }
        }
        if (n != -1) {
            record = &gMissionActionState.records[n];
            record->secondary = 1;
        }
    }
}
