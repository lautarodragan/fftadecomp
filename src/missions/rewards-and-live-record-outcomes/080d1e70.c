#include "abi/upstream/shubshub/headers-bad4d0d19d61/ffta.h" /* Imported from https://github.com/shubshub/fftadecomp; commit e1149cf7e771448e8d531abeded13923916237fc; src/080D1E70.c; SHA256 8dac228066a3490c8cd638135bdd43831e48761556a528540cd4c0b7d98a3712; upstream contributors; original notices retained; no additional license grant inferred. Local adaptation: hex dump removed from a comment. */

/* Complete [0x080D1E70, 0x080D2114): 676 bytes, 280 instructions, eighteen
 * literal words in ten pools.
 */

enum MissionOutcomeEffectOperation {
    MISSION_OUTCOME_EFFECT_ADD = 1,
    MISSION_OUTCOME_EFFECT_SUBTRACT = 2,
    MISSION_OUTCOME_EFFECT_SET = 3
};
enum { MISSION_RECORD_RETAINED_STATUS = 3, MISSION_RECORD_NODE_COUNT = 64 };

typedef struct {
    u16 mission_id : 10;
    u16 unknown_0A : 6;
    u8 unknown_flags_low : 2;
    u8 status : 3;
    u8 unknown_flags_high : 3;
    u8 unknown_03;
    u8 unknown_04[12];
} __attribute__((packed)) MissionOutcomeRecordView;

typedef struct MissionOutcomeRecordNode {
    MissionOutcomeRecordView *mission;
    struct MissionOutcomeRecordNode *previous;
    struct MissionOutcomeRecordNode *next;
} MissionOutcomeRecordNode;

typedef struct {
    u8 unknown_00[0x25C8];
    MissionOutcomeRecordNode nodes[MISSION_RECORD_NODE_COUNT];
    MissionOutcomeRecordNode *head;
} MissionOutcomeListState;

/* One of four 4-byte effects at 0x12 of a 0x46-byte row: a flag index below
 * 0x600 or a counter index from 0x600 up, an operation (1 add, 2 subtract,
 * 3 set) and its signed operand. */
typedef struct {
    u16 index;
    u8 operation;
    s8 operand;
} __attribute__((packed)) MissionOutcomeEffect;

/* One 0x46-byte row.  The enabled path reads the byte at 0x3F and the other
 * path the byte at 0x40, which is the one func_080D0ED4 reads. */
typedef struct {
    u8 unknown_00[0x12];
    MissionOutcomeEffect effects[4];
    u8 unknown_22[0x1D];
    u8 enabled_retention_value;
    u8 disabled_retention_value;
    u8 unknown_41[5];
} __attribute__((packed)) MissionOutcomeDefinitionView;

extern MissionOutcomeListState gMissionOutcomeRecordList __asm__("g_state_02000000");
extern const MissionOutcomeDefinitionView gMissionOutcomeDefinitions[] __asm__("g_table_0855AE4C");
extern void (*gMissionOutcomeClearCallbacks[])(void *, u32) __asm__("g_callbacks_0836D4B8");
extern u8 GetGameFlag(u16 bitIndex) __asm__("func_080C9540");
extern void SetGameFlag(u16 bitIndex, u16 enabled) __asm__("func_080C9574");
extern u8 ReadSaveByte(u16 index) __asm__("func_080C95A8");
extern void WriteSaveByte(u16 index, u32 value) __asm__("func_080C95C0");
extern void UpdateMissionProgressionSlot(u8 index) __asm__("func_080CFA48");
extern void ClearMissionRecordReferences(MissionOutcomeRecordView *mission, u8 enabled) __asm__("func_080CF118");

/* The node search of func_080D0ED4 (src/080D0ED4.c); the unlink that follows
 * each call below is that function's as well. */
static inline MissionOutcomeRecordNode *FindMissionOutcomeNode(MissionOutcomeRecordView *mission)
{
    MissionOutcomeRecordNode *node;
    s32 i;

    for (i = 0, node = gMissionOutcomeRecordList.nodes; i < MISSION_RECORD_NODE_COUNT; i++, node++) {
        if (node->mission == mission)
            return node;
    }
    return 0;
}

void ApplyMissionOutcomeAndFinalizeRecord(MissionOutcomeRecordView *mission, u16 enabled) __asm__("func_080D1E70");
void ApplyMissionOutcomeAndFinalizeRecord(MissionOutcomeRecordView *mission, u16 enabled)
{
    const MissionOutcomeDefinitionView *metadata = &gMissionOutcomeDefinitions[mission->mission_id];
    s32 i;

    if (enabled)
        SetGameFlag(mission->mission_id + 0x2FF, 1);
    for (i = 0; i < 2; i++) {
        s32 offset;
        u16 index;
        u16 value;

        if (enabled != 0)
            offset = 0;
        else
            offset = 2;
        index = metadata->effects[i + offset].index;

        switch (metadata->effects[i + offset].operation) {
        case MISSION_OUTCOME_EFFECT_ADD:
            if (index > 0x5FF) {
                index -= 0x600;
                value = ReadSaveByte(index) + metadata->effects[i + offset].operand;
                if (value > 0xFF)
                    value = 0xFF;
                WriteSaveByte(index, (u8)value);
            }
            break;
        case MISSION_OUTCOME_EFFECT_SUBTRACT:
            if (index > 0x5FF) {
                index -= 0x600;
                value = ReadSaveByte(index);
                if (value > metadata->effects[i + offset].operand)
                    value -= metadata->effects[i + offset].operand;
                else
                    value = 0;
                WriteSaveByte(index, (u8)value);
            }
            break;
        case MISSION_OUTCOME_EFFECT_SET:
            if (index > 0x5FF) {
                index -= 0x600;
                WriteSaveByte(index, (u8)metadata->effects[i + offset].operand);
            } else {
                if (metadata->effects[i + offset].operand != 0)
                    SetGameFlag(index, 1);
                else
                    SetGameFlag(index, 0);
                if (index >= 0x587 && index <= 0x59E && !GetGameFlag(index))
                    UpdateMissionProgressionSlot(index + 0x80);
            }
            break;
        }
    }
    if (mission->mission_id == 0x6E) {
        if (ReadSaveByte(0x81) <= 3)
            SetGameFlag(0x582, 1);
        else
            SetGameFlag(0x583, 1);
        WriteSaveByte(0x81, 0);
    } else if (mission->mission_id == 0x2E) {
        SetGameFlag(0x36D, 0);
    }
    ClearMissionRecordReferences(mission, enabled);
    if (enabled) {
        if (metadata->enabled_retention_value != 0) {
            mission->status = MISSION_RECORD_RETAINED_STATUS;
            mission->unknown_03 = metadata->enabled_retention_value;
        } else {
            MissionOutcomeRecordNode *node = FindMissionOutcomeNode(mission);
            MissionOutcomeRecordNode *previous = node->previous;
            MissionOutcomeRecordNode *next;

            if (previous != 0) {
                next = node->next;
                previous->next = next;
                if (next != 0)
                    next->previous = previous;
            } else {
                next = node->next;
                if (next != 0)
                    next->previous = previous;
                gMissionOutcomeRecordList.head = next;
            }
            gMissionOutcomeClearCallbacks[0](node->mission, sizeof(*node->mission));
            node->mission = 0;
        }
    } else {
        if (metadata->disabled_retention_value != 0) {
            mission->status = MISSION_RECORD_RETAINED_STATUS;
            mission->unknown_03 = metadata->disabled_retention_value;
        } else {
            MissionOutcomeRecordNode *node = FindMissionOutcomeNode(mission);
            MissionOutcomeRecordNode *previous = node->previous;
            MissionOutcomeRecordNode *next;

            if (previous != 0) {
                next = node->next;
                previous->next = next;
                if (next != 0)
                    next->previous = previous;
            } else {
                next = node->next;
                if (next != 0)
                    next->previous = previous;
                gMissionOutcomeRecordList.head = next;
            }
            gMissionOutcomeClearCallbacks[0](node->mission, sizeof(*node->mission));
            node->mission = 0;
        }
    }
}
