/* Method-local interface declarations from the frozen build. */
typedef unsigned char u8;typedef unsigned int u32;
struct Scene {u8 prefix,request,flags,gap3[3],substate,gap7[85];void *allocation;};
struct PackedMode {u8 value:2;u8 remaining:6;} __attribute__((packed));
struct GameContext {u8 prefix[179],saved_mode,gap180[0xEF2-180];struct PackedMode mode;};
extern struct Scene gTitleResult;
extern struct GameContext gTextContext;
extern void (*gCopyBytes)(void*,const void*,u32);
extern u8 gCopyScratch[];
extern void *AllocateModal(u32);
extern void ReleaseModal(void*),BeginTransition(void),StartOptionsOnMenuLayers(void*),RebuildBattleState(void),CallCopyViaR3(void*,const void*,u32,u32);
extern u8 TransitionReady(void),UpdateOptions(void);
extern const u8 *GetModeRecord(u8);

u32 AdvanceSavedModeSelection(void)
{
    switch (gTitleResult.substate) {
    case 0:
        gTitleResult.allocation=AllocateModal(0x1BD0);
        BeginTransition();
        gCopyBytes(gCopyScratch,GetModeRecord(12)+24,2);
        gTitleResult.substate=1;
        break;
    case 1:
        if (TransitionReady()) {
            gTextContext.saved_mode=gTextContext.mode.value;
            StartOptionsOnMenuLayers(gTitleResult.allocation);
            gTitleResult.substate=2;
        }
        break;
    case 2:
        if (UpdateOptions()) {
            ReleaseModal(gTitleResult.allocation);
            gTitleResult.allocation=0;
            gTitleResult.substate=3;
        }
        break;
    case 3:
        if (gTextContext.saved_mode!=gTextContext.mode.value) RebuildBattleState();
        gTitleResult.flags=128;
        gTitleResult.request=0;
        return 1;
    }
    return 16;
}
