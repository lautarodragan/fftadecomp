#include "ffta/unsigned_types.h"
struct gTextContext {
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
    struct gTextContext head;
    u8 unknown_20e4[0x2184-0x20e4];
    u8 mission_context;
    u8 unknown_2185[0x2fc4-0x2185];
    u8 units[0x3c28-0x2fc4];
    u16 pending_mission;
    u8 context;
};
struct gTitleResult {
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
extern struct gTitleResult gTitleResult;
extern struct GameImage GameState;
extern struct gTextContext gTextContext;
extern const struct ContextRule ContextRules[];
extern void (*const gClearBytes)(void *,u32);
extern void (*const gCopyBytes)(void *,const void *,u32);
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
extern void StartDialog(void *,u8,u32,void *,void *,u16,u16,u8,u8,u16);
extern void SetCursorSprite(void *,const void *,short,short);
extern u32 UpdateDialog(void);
extern u32 PollMissionChoice(void);
extern void DrawMissionIndicators(void);
extern void FinishMissionModal(void);
extern void ChangeSceneMode(u32);
extern u8 gBackground2[];
extern u8 gBackground3[];
extern u8 ChoiceCursorFirst[];
extern u8 ChoiceCursorSecond[];
extern u8 PaletteDestination[];
u32 SceneRegisteredRoot_00023AF4(void)
{
    switch(gTitleResult.phase) {
    case 0:
        SetRegistryFlagFromZero(GetConsumerContext(),0);
        BeginTransition();
        gTitleResult.phase=1;
        break;
    case 1: {
        const struct ContextRule *rule;
        struct gTextContext *head;
        u16 automatic;

        if (!(u8)TransitionReady()) break;
        gCopyBytes(PaletteDestination,GetSelectionPalette(12)+24,2);
        rule=&ContextRules[GameState.context];
        automatic=rule->flags & 8;
        if (automatic) {
            struct gTextContext *head=&GameState.head;
            head->mission_object=0;
            GameState.mission_context=GameState.context;
            head->mode=1;
            head->data=GameState.units;
        } else {
            if (GameState.pending_mission) {
                if (ReadSaveByte(13)==1) {
                    struct gTextContext *head=&GameState.head;
                    head->mission_id=GameState.pending_mission;
                    head->mode=4;
                    head->mission_object=0;
                    GameState.mission_context=0;
                } else {
                    void *mission=FindLiveMissionRecord(GameState.pending_mission);

                    struct gTextContext *head=&GameState.head;
                    head->mission_object=mission;
                    head->mode=5;
                    head->mission_id=0;
                    GameState.mission_context=0;
                }
                if (GameState.context==8) {
                    void *unit=FindUnitPoolRecordById(10);

                    struct gTextContext *head=&GameState.head;
                    head->data=unit;
                } else {
                    struct gTextContext *head=&GameState.head;
                    head->data=GameState.units;
                }
            } else {
                struct gTextContext *head=&GameState.head;
                head->mission_object=0;
                GameState.mission_context=GameState.context;
                head->mode=1;
                head->data=GameState.units;
            }
        }
        gTextContext.record=0;
        gTextContext.action=4;
        BeginMissionModal(1);
        gTitleResult.phase=2;
        break;
    }
    case 2: {
        u8 *dialog=AllocatePoolBytes(1976);

        gTitleResult.dialog=dialog;
        gClearBytes(dialog,1976);
        StartDialog(dialog+4,9,gTextContext.record,gBackground2,gBackground3,
                         2,1,24,16,224);
        SetCursorSprite(dialog+1944,ChoiceCursorFirst,216,14);
        SetCursorSprite(dialog+1960,ChoiceCursorSecond,24,14);
        gTitleResult.phase=3;
        break;
    }
    case 3: {
        u8 *dialog=gTitleResult.dialog;

        if ((u16)UpdateDialog()) {
            if (dialog[1]&1) {
                gTitleResult.phase=5;
            } else {
                if (gTextContext.mode>1) dialog[0]=1;
                gTitleResult.phase=4;
            }
        }
        DrawMissionIndicators();
        break;
    }
    case 4:
        if ((u8)PollMissionChoice()) gTitleResult.phase=3;
        DrawMissionIndicators();
        break;
    case 5:
        gTextContext.mission_object=0;
        gTextContext.mission_id=0;
        *((u8 *)&gTextContext+180)=0;
        gTextContext.mode=0;
        gTextContext.data=0;
        ReleasePoolAllocation(gTitleResult.dialog);
        gTitleResult.dialog=0;
        FinishMissionModal();
        ChangeSceneMode(5);
        gTitleResult.flags=128;
        SetRegistryFlagFromZero(GetConsumerContext(),1);
        gTitleResult.active=0;
        return 1;
    }
    return 21;
}
