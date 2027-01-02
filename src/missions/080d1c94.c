#include "abi/upstream/shubshub/headers-bad4d0d19d61/ffta.h" /* Imported from https://github.com/shubshub/fftadecomp; commit e1149cf7e771448e8d531abeded13923916237fc; src/080D1C94.c; SHA256 1cda758f4fd9d27e2ad534403873d557918ce2b241337101af73ed0bd7404a87; upstream contributors; original notices retained; no additional license grant inferred. Local adaptation: hex dump removed from a comment. */

/* Complete [0x080D1C94, 0x080D1E70): 476 bytes, 222 instructions, six literal
 * words in two pools.
 */

/* The record layout of src/080D29D4.c.  The eight bits after the ten-bit mission_id,
 * straddling bytes 1 and 2, are that file's field_0A; this function counts
 * them down to zero. */
typedef struct {
    u16 mission_id : 10;
    u16 countdown : 8;
    u8 status : 3;
    u8 unknown_15 : 3;
    u8 unknown_03;
    u8 unknown_04[12];
} __attribute__((packed)) MissionCountdownRecordView;

/* One 0x46-byte row.  Byte 2 and field_10 are declared as src/080D29D4.c
 * declares them; this function tests the low three bits of byte 2 and switches
 * on bits 3..5 of byte 0x10, which that file leaves inside a six-bit unknown. */
typedef struct {
    u8 unknown_00[2];
    u8 unknown_02_low : 3;
    u8 kind : 3;
    u8 unknown_02_high : 2;
    u8 unknown_03[0xD];
    u16 unknown_10_low : 3;
    u16 mode : 3;
    u16 field_10 : 8;
    u16 unknown_11_high : 2;
    u8 unknown_12[0x34];
} __attribute__((packed)) MissionCountdownDefinitionView;

typedef struct MissionCountdownNode {
    MissionCountdownRecordView *mission;
    struct MissionCountdownNode *previous;
    struct MissionCountdownNode *next;
} MissionCountdownNode;

/* counter_3C2B is named as src/080A22F0.c names it. */
typedef struct {
    u8 unknown_00[0x25C8];
    MissionCountdownNode nodes[64];
    MissionCountdownNode *head;
    u8 unknown_28CC[0x135F];
    u8 counter_3C2B;
} MissionCountdownListState;

extern MissionCountdownListState gMissionCountdownState __asm__("g_state_02000000");
extern const MissionCountdownDefinitionView gMissionCountdownDefinitions[] __asm__("g_table_0855AE4C");
extern u8 GetGameFlag(u16 bitIndex) __asm__("func_080C9540");

/* An inlined copy of func_080D2FB8 (src/080D2FB8.c). */
static inline u32 MissionIdIs150Through166(u16 mission_id)
{
    u16 relative = mission_id - 0x150;

    if (relative <= 0x16) {
        return 1;
    }
    return 0;
}

enum MissionCountdownMode {
    MISSION_COUNTDOWN_BY_ARGUMENT = 1,
    MISSION_COUNTDOWN_BY_GAME_FLAG = 2,
    MISSION_COUNTDOWN_BY_BATTLE_COUNTER = 3
};
enum { MISSION_COUNTDOWN_GAME_FLAG = 0x45 };

/* Advance eligible mission countdowns and collect only records newly reaching zero.
 * Mode 1 uses advance; modes 2/3 use game flag 0x45. The output limit is
 * checked after each write, preserving the original zero-limit behavior. */
u32 AdvanceAndCollectExpiredMissionRecords(MissionCountdownRecordView **output, u32 limit, u8 advance) __asm__("func_080D1C94");
u32 AdvanceAndCollectExpiredMissionRecords(MissionCountdownRecordView **output, u32 limit, u8 advance)
{
    u32 count = 0;
    MissionCountdownNode *node;

    for (node = gMissionCountdownState.head; node != 0; node = node->next) {
        MissionCountdownRecordView *mission = node->mission;
        const MissionCountdownDefinitionView *metadata;
        u32 expired;

        if (MissionIdIs150Through166(mission->mission_id))
            continue;
        if (mission->status != 0)
            continue;
        metadata = &gMissionCountdownDefinitions[mission->mission_id];
        if (metadata->unknown_02_low != 0)
            continue;
        expired = 0;
        switch (metadata->mode) {
        case MISSION_COUNTDOWN_BY_ARGUMENT:
            if (advance != 0 && mission->countdown != 0) {
                mission->countdown--;
                if (mission->countdown == 0)
                    expired = 1;
            }
            break;
        case MISSION_COUNTDOWN_BY_GAME_FLAG:
            if (GetGameFlag(MISSION_COUNTDOWN_GAME_FLAG) && mission->countdown != 0) {
                mission->countdown--;
                if (mission->countdown == 0)
                    expired = 1;
            }
            break;
        case MISSION_COUNTDOWN_BY_BATTLE_COUNTER:
            if (GetGameFlag(MISSION_COUNTDOWN_GAME_FLAG) && mission->countdown != 0) {
                if (mission->countdown <= gMissionCountdownState.counter_3C2B) {
                    mission->countdown = 0;
                    expired = 1;
                } else {
                    mission->countdown -= gMissionCountdownState.counter_3C2B;
                }
            }
            break;
        }
        if (expired) {
            *output++ = mission;
            count++;
            if (count == limit)
                return count;
        }
    }
    return count;
}
