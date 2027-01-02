#include "abi/upstream/shubshub/headers-bad4d0d19d61/ffta.h" /* Imported from https://github.com/shubshub/fftadecomp; commit e1149cf7e771448e8d531abeded13923916237fc; src/0805E5C0.c; SHA256 f2e6cf0b46f92c81d0c71ea1a56f04a88c965f13a6fa7208c9d37457d08c6026; upstream contributors; original notices retained; no additional license grant inferred. Local adaptation: hex dump removed from a comment. */

typedef struct {
    u8 unknown_0000[0x1199];
    u8 state;
    u8 continuation;
    u8 unknown_119B;
    u8 stage;
    u8 unknown_119D[6];
    u8 slot;
    u8 unknown_11A4[6];
    u8 candidate_count;
    u8 unknown_11AB[0x9D];
    void *records[130];
} MissionParticipantPanelFrame;

extern MissionParticipantPanelFrame *gMissionParticipantPanelState __asm__("data_0200F448");
extern u8 QueryMenuOutcome(void) __asm__("func_08060DD4");
extern s16 ReadNativeMenuSelection(void) __asm__("func_08060DC4");
extern void AssignMissionParticipant(u16 index) __asm__("func_0805DE30");
extern void PopulateNativePanelRecords(void *const *records, s32 count) __asm__("func_0805F540");
extern void SetMenuPanelContinuation(u8 kind, u16 value) __asm__("func_0805F59C");
extern u32 QueryNextMissionState(u8 option) __asm__("func_0805D1C0");
extern void InitializeKindHeader(void *context, u8 entry) __asm__("func_08061028");
extern void ApplyConfiguredProgressLimit(u16 value) __asm__("func_080133B0");
extern u8 QueryMenuSlotChoice(u8 index) __asm__("func_08060E0C");
extern void WriteParticipantPanelTilePattern(void) __asm__("func_080613D0");
extern void RouteMenuPanelState(u8 id, u8 mode) __asm__("func_0805F4D8");

/* Complete [0x0805E5C0, 0x0805E798): 472 bytes.
 */
enum MissionParticipantPanelOutcome {
    MISSION_PARTICIPANT_CANCEL = 1,
    MISSION_PARTICIPANT_CANCEL_VIA_CURSOR = 2,
    MISSION_PARTICIPANT_ACCEPT = 3,
    MISSION_PARTICIPANT_ACCEPT_VIA_CURSOR = 4
};

u8 HandleMissionParticipantPanelOutcome(void) __asm__("func_0805E5C0");
u8 HandleMissionParticipantPanelOutcome(void)
{
    switch (QueryMenuOutcome()) {
    case MISSION_PARTICIPANT_CANCEL:
    case MISSION_PARTICIPANT_CANCEL_VIA_CURSOR:
        if (gMissionParticipantPanelState->stage == 0) {
            InitializeKindHeader(gMissionParticipantPanelState, QueryNextMissionState(1));
            ApplyConfiguredProgressLimit(0x1000);
            gMissionParticipantPanelState->stage = 1;
            gMissionParticipantPanelState->continuation = 10;
            gMissionParticipantPanelState->state = 3;
        } else {
            u8 index;

            RouteMenuPanelState(5, 0);
            index = QueryMenuSlotChoice(5);
            if (index != 2) {
                void *entry = gMissionParticipantPanelState->records[gMissionParticipantPanelState->candidate_count + index];

                if (entry != 0)
                    WriteParticipantPanelTilePattern();
            }
            gMissionParticipantPanelState->stage = 0;
            gMissionParticipantPanelState->continuation = 10;
            gMissionParticipantPanelState->state = 1;
        }
        return 1;
    case MISSION_PARTICIPANT_ACCEPT:
    case MISSION_PARTICIPANT_ACCEPT_VIA_CURSOR:
        if (gMissionParticipantPanelState->stage == 0) {
            u8 index;

            AssignMissionParticipant(ReadNativeMenuSelection());
            PopulateNativePanelRecords(gMissionParticipantPanelState->records, gMissionParticipantPanelState->candidate_count + 2);
            SetMenuPanelContinuation(5, gMissionParticipantPanelState->slot);
            InitializeKindHeader(gMissionParticipantPanelState, QueryNextMissionState(1));
            ApplyConfiguredProgressLimit(0x1000);
            index = QueryMenuSlotChoice(5);
            if (index != 2) {
                void *entry = gMissionParticipantPanelState->records[gMissionParticipantPanelState->candidate_count + index];

                if (entry != 0)
                    WriteParticipantPanelTilePattern();
            }
            gMissionParticipantPanelState->stage = 1;
            gMissionParticipantPanelState->continuation = 10;
            gMissionParticipantPanelState->state = 3;
        } else {
            RouteMenuPanelState(5, 0);
            gMissionParticipantPanelState->stage = 0;
            gMissionParticipantPanelState->continuation = 10;
            gMissionParticipantPanelState->state = 1;
        }
        return 1;
    }
    return 0;
}
