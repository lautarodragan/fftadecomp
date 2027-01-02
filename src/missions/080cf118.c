#include "abi/upstream/shubshub/headers-bad4d0d19d61/ffta.h" /* Imported from https://github.com/shubshub/fftadecomp; commit e1149cf7e771448e8d531abeded13923916237fc; src/080CF118.c; SHA256 97c42ad8de0ccfcce77a1912090d815b25882093e8729e3fb0ac1ad986941a86; upstream contributors; original notices retained; no additional license grant inferred. Local adaptation: hex dump removed from a comment. */

/* Complete target: [0x080CF118, 0x080CF310), 504 bytes, 234 instructions,
 * seven literal words in two pools.
 */

enum MissionReferenceCount {
    MISSION_REFERENCE_SLOT_COUNT = 64,
    MISSION_UNIT_RECORD_COUNT = 24,
    MISSION_ACTION_RECORD_COUNT = 5
};

typedef struct {
    u16 mission_id : 10;
    u16 unknown_0A : 6;
    u8 unknown_flags_low : 2;
    u8 status : 3;
    u8 unknown_flags_high : 3;
    u8 unknown_03;
    u8 unknown_04[12];
} __attribute__((packed)) MissionRecordReferenceView;

/* One 0x46-byte row.  Byte 2 is declared as src/080D29D4.c declares it and the
 * halfword at 0x41 as src/080D2D54.c declares it; this function also reads
 * the bytes at 0x36 and 0x37. */
typedef struct {
    u8 unknown_00[2];
    u8 unknown_02_low : 3;
    u8 kind : 3;
    u8 unknown_02_high : 2;
    u8 unknown_03[0x33];
    u8 encoded_requirement_36;
    u8 encoded_requirement_37;
    u8 unknown_38[9];
    u16 flags;
    u8 unknown_43[3];
} __attribute__((packed)) MissionDefinitionReferenceView;

/* The four-byte requirement slot matches 080CEECC's item/flags/reference view.
 * Clear its mission reference after matching the requirement code and mission. */
typedef struct {
    u8 requirement_code;
    u8 flags;
    u16 mission_id;
} RequirementReferenceSlot;

typedef struct {
    u8 unknown_00[0x16];
    u16 mission_id;
    u8 unknown_18[0x10];
    u16 flags;
    u8 unknown_2A[0xDE];
} MissionAssignedUnitView;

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
    u16 mission_id : 9;
    u16 unknown_29 : 7;
} __attribute__((packed)) MissionActionEntry;

typedef struct {
    u8 unknown_00[0x2B08];
    RequirementReferenceSlot entries[MISSION_REFERENCE_SLOT_COUNT];
    u8 unknown_2C08[0x22C];
    MissionActionEntry records[MISSION_ACTION_RECORD_COUNT];
} MissionReferenceState;

extern MissionReferenceState gMissionReferenceState __asm__("g_state_02000000");
extern const MissionDefinitionReferenceView gMissionDefinitionRules[] __asm__("g_table_0855AE4C");
extern MissionAssignedUnitView gMissionAssignedUnits[MISSION_UNIT_RECORD_COUNT] __asm__("g_state_02000080");
extern void (*gMissionReferenceClearCallbacks[])(void *, u32) __asm__("g_callbacks_0836D4B8");

void ClearMissionRecordReferences(MissionRecordReferenceView *mission, u8 enabled) __asm__("func_080CF118");
void ClearMissionRecordReferences(MissionRecordReferenceView *mission, u8 enabled)
{
    u8 cleared = 0;
    const MissionDefinitionReferenceView *metadata = &gMissionDefinitionRules[mission->mission_id];
    s32 i;
    s32 j;

    for (i = 0; i < 2; i++) {
        if (mission->unknown_04[i] != 0) {
            for (j = 0; j < MISSION_REFERENCE_SLOT_COUNT; j++) {
                RequirementReferenceSlot *entry = &gMissionReferenceState.entries[j];

                if (entry->requirement_code == mission->unknown_04[i] && entry->mission_id == mission->mission_id) {
                    entry->mission_id = 0;
                    entry->flags = 0;
                    if (enabled) {
                        if (metadata->encoded_requirement_36 == entry->requirement_code && (metadata->flags & 0x10) &&
                            !(cleared & 0x0F)) {
                            gMissionReferenceClearCallbacks[0](entry, sizeof(*entry));
                            cleared |= 0x0F;
                        }
                        if (metadata->encoded_requirement_37 == entry->requirement_code && (metadata->flags & 0x20) &&
                            !(cleared & 0xF0)) {
                            gMissionReferenceClearCallbacks[0](entry, sizeof(*entry));
                            cleared |= 0xF0;
                        }
                    }
                    break;
                }
            }
        }
    }
    mission->unknown_04[1] = 0;
    mission->unknown_04[0] = 0;

    for (i = 0; i < MISSION_UNIT_RECORD_COUNT; i++) {
        MissionAssignedUnitView *unit = &gMissionAssignedUnits[i];

        if (unit->mission_id == mission->mission_id) {
            unit->mission_id = 0;
            unit->flags &= ~4;
        }
    }
    if (metadata->unknown_02_low == 1) {
        MissionActionEntry *record;
        s32 k;

        /* When no record carries the mission_id the search ends on the last record,
         * which is then used; the ROM has no not-found path. */
        for (k = 0; k < MISSION_ACTION_RECORD_COUNT; k++) {
            record = &gMissionReferenceState.records[k];
            if (record->mission_id == mission->mission_id)
                break;
        }
        record->secondary = 1;
        record->mission_id = 0;
        if (record->primary)
            gMissionReferenceClearCallbacks[0](record, sizeof(*record));
    }
}
