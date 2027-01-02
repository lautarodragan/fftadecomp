#include "ffta/unsigned_types.h"
struct MissionHead {
    void *mission_object;
    void *data;
    u8 unknown_08[4];
    u16 mission_id;
    u8 unknown_0e[2];
    u8 record;
    u8 mode;
    u8 action;
    u8 unknown_13;
};
struct GameImage {
    u8 unknown_0000[0x20d0];
    struct MissionHead head;
    u8 unknown_20e4[0x2184-0x20e4];
    u8 mission_context;
    u8 unknown_2185[0x2fc4-0x2185];
    u8 units[0x3c28-0x2fc4];
    u16 pending_mission;
    u8 context;
};
struct MissionMenu {
    u8 unknown_00;
    u8 active;
    u8 flags;
    u8 unknown_03[3];
    u8 phase;
    u8 unknown_07[85];
    u8 *dialog;
};
struct ContextRule {
    u8 unknown_00[8];
    u16 flags;
    u8 unknown_0a[2];
};
extern struct MissionMenu MissionMenu;
extern struct GameImage GameState;
extern struct MissionHead MissionHead;
extern const struct ContextRule ContextRules[];
extern void (*const ClearBytes)(void *,u32);
extern void (*const CopyBytes)(void *,const void *,u32);
extern void *GetConsumerContext(void);
extern void SetRegistryFlagFromZero(void *,u32);
extern void BeginTransition(void);
extern u32 TransitionReady(void);
extern const u8 *GetSelectionPalette(u8);
extern u8 ReadSaveByte(u16);
extern void *FindLiveMissionRecord(u16);
extern void *FindUnitPoolRecordById(u16);
extern void BeginMissionModal(u32);
extern void *AllocatePoolBytes(u32);
extern void ReleasePoolAllocation(void *);
extern void InitializeDialog(void *,u8,u32,void *,void *,u16,u16,u8,u8,u16);
extern void SetPairCursor(void *,const void *,short,short);
extern u32 PollDialog(void);
extern u32 PollMissionChoice(void);
extern void DrawMissionIndicators(void);
extern void FinishMissionModal(void);
extern void ChangeSceneMode(u32);
extern u8 TileLayer[];
extern u8 TextLayer[];
extern u8 ChoiceCursorFirst[];
extern u8 ChoiceCursorSecond[];
extern u8 PaletteDestination[];
u32 SceneRegisteredRoot_00023AF4(void)
{
    switch(MissionMenu.phase) {
    case 0:
        SetRegistryFlagFromZero(GetConsumerContext(),0);
        BeginTransition();
        MissionMenu.phase=1;
        break;
    case 1: {
        const struct ContextRule *rule;
        struct MissionHead *head;
        u16 automatic;

        if (!(u8)TransitionReady()) break;
        CopyBytes(PaletteDestination,GetSelectionPalette(12)+24,2);
        rule=&ContextRules[GameState.context];
        automatic=rule->flags & 8;
        if (automatic) {
            struct MissionHead *head=&GameState.head;
            head->mission_object=0;
            GameState.mission_context=GameState.context;
            head->mode=1;
            head->data=GameState.units;
        } else {
            if (GameState.pending_mission) {
                if (ReadSaveByte(13)==1) {
                    struct MissionHead *head=&GameState.head;
                    head->mission_id=GameState.pending_mission;
                    head->mode=4;
                    head->mission_object=0;
                    GameState.mission_context=0;
                } else {
                    void *mission=FindLiveMissionRecord(GameState.pending_mission);

                    struct MissionHead *head=&GameState.head;
                    head->mission_object=mission;
                    head->mode=5;
                    head->mission_id=0;
                    GameState.mission_context=0;
                }
                if (GameState.context==8) {
                    void *unit=FindUnitPoolRecordById(10);

                    struct MissionHead *head=&GameState.head;
                    head->data=unit;
                } else {
                    struct MissionHead *head=&GameState.head;
                    head->data=GameState.units;
                }
            } else {
                struct MissionHead *head=&GameState.head;
                head->mission_object=0;
                GameState.mission_context=GameState.context;
                head->mode=1;
                head->data=GameState.units;
            }
        }
        MissionHead.record=0;
        MissionHead.action=4;
        BeginMissionModal(1);
        MissionMenu.phase=2;
        break;
    }
    case 2: {
        u8 *dialog=AllocatePoolBytes(1976);

        MissionMenu.dialog=dialog;
        ClearBytes(dialog,1976);
        InitializeDialog(dialog+4,9,MissionHead.record,TileLayer,TextLayer,
                         2,1,24,16,224);
        SetPairCursor(dialog+1944,ChoiceCursorFirst,216,14);
        SetPairCursor(dialog+1960,ChoiceCursorSecond,24,14);
        MissionMenu.phase=3;
        break;
    }
    case 3: {
        u8 *dialog=MissionMenu.dialog;

        if ((u16)PollDialog()) {
            if (dialog[1]&1) {
                MissionMenu.phase=5;
            } else {
                if (MissionHead.mode>1) dialog[0]=1;
                MissionMenu.phase=4;
            }
        }
        DrawMissionIndicators();
        break;
    }
    case 4:
        if ((u8)PollMissionChoice()) MissionMenu.phase=3;
        DrawMissionIndicators();
        break;
    case 5:
        MissionHead.mission_object=0;
        MissionHead.mission_id=0;
        *((u8 *)&MissionHead+180)=0;
        MissionHead.mode=0;
        MissionHead.data=0;
        ReleasePoolAllocation(MissionMenu.dialog);
        MissionMenu.dialog=0;
        FinishMissionModal();
        ChangeSceneMode(5);
        MissionMenu.flags=128;
        SetRegistryFlagFromZero(GetConsumerContext(),1);
        MissionMenu.active=0;
        return 1;
    }
    return 21;
}
