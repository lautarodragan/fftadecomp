/* AdvanceMultiActorScene, 0x0811CDCC (976 bytes). Plain C. */
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed int s32;
struct SceneContext {u16 state;u8 unknown02[2];const u32 *ids;u32 count;u8 unknown12[8];u8 definition;};
struct SceneRamp {u16 value;u8 unknown02[10];};
struct SceneEvent {u32 unknown00;void *record;u8 unknown08[12];u16 parameter20,parameter22,parameter24;u8 unknown26[2];};
struct MultiActorScene {
    u8 variant,unknown01;u16 counter;u8 delay,threshold,next,unknown07;
    u32 unknown08;void *primary,*stage;u8 count,unknown21[3];
    const u32 *ids;void *actors[12];u8 planes[12];void *tasks[2];
    void *prelude,*window;struct SceneRamp ramp;void *overlay;
};
struct SceneDisplay {u16 control;u8 unknown02[64];volatile u8 byte66:8;u8 unknown67;volatile u8 byte68;u8 unknown69[5];volatile u8 byte74,byte75,byte76,byte77;};
extern struct SceneDisplay gDisplayRegisters;
extern const u8 gSceneResource[],gSceneOverlay[],gActorDelays[];
extern void SceneStageCallback(void) asm("SceneStageCallbackSymbol");
extern void SceneActorCallback(void) asm("SceneActorCallbackSymbol");
extern void *ResolveSceneRecord(u32) asm("RetailCall_080DD34C");
extern void SetActorSequence(void*,u32) asm("RetailCall_080DE10C");
extern void SetSceneResource(const void*,u32,u32,u32,u32) asm("RetailCall_080D45D0");
extern void ResumeScene(void) asm("RetailCall_080D35D8");
extern void *CreateTask(void(*)(void),u32,const struct SceneEvent*,void*);
extern void *PollSceneTask(void*) asm("RetailCall_080E051C");
extern void *StartScenePrelude(u8,void*) asm("RetailCall_0811ECD0");
extern void *PollScenePrelude(void*) asm("RetailCall_0811ED14");
extern void *CreateSceneWindow(void*) asm("RetailCall_0811EC30");
extern u32 GetFirstBlendTargetBit2(u32);
extern void ChangeRecordFlag(void*,u8) asm("RetailCall_080DBEB4");
extern void SetActorWindowState(void*,u32,u32) asm("RetailCall_080DD7B0");
extern void CollectActorPlanes(void**,u8*,u8) asm("RetailCall_0811CC9C");
extern void InitializeRamp(struct SceneRamp*,s32,s32,s32) asm("RetailCall_080E0608");
extern void *StartSceneOverlay(const void*,u32,u32,u32,void*) asm("RetailCall_080DFD8C");
extern void AdvanceRamp(struct SceneRamp*) asm("RetailCall_080E064C");
extern void ApplySceneWindow(void*,u32,u32,u16) asm("RetailCall_080DAC40");
extern u8 RampDone(struct SceneRamp*) asm("RetailCall_080E0690");
extern void GetMapBackgrounds(u8*,u8*);
extern u32 GetFirstBlendTargetBit(u32);
extern void PrepareSceneWindowEnd(void*) asm("RetailCall_080DADFC");
extern void memcpy(void*,const void*,u32);
extern u8 PollSceneTasks(void**,u32) asm("RetailCall_080E0570");
extern void PrepareSceneActor(void*) asm("RetailCall_080DE390");
extern u32 GetBackgroundDisplayBit(u32);
extern void *DeleteSceneWindow(void*) asm("RetailCall_080D9B64");
typedef char WorkSize[(sizeof(struct MultiActorScene)==120)?1:-1];
typedef char EventSize[(sizeof(struct SceneEvent)==28)?1:-1];
typedef char RampSize[(sizeof(struct SceneRamp)==12)?1:-1];
static inline u32 IsTaskActive(void *task)
{
    if(task) return 1;
    return 0;
}
u32 AdvanceMultiActorScene(void*,struct SceneContext*,struct MultiActorScene*) asm("OriginalSceneDefinitionQuestion_0011CDCC");
u32 AdvanceMultiActorScene(void *owner,struct SceneContext *context,struct MultiActorScene *work)
{
    switch(context->state) {
    case 0: {
        const u32 *ids=context->ids;
        u16 index;
        work->variant=context->definition+126;
        work->primary=ResolveSceneRecord(*ids++);
        work->ids=ids;
        work->count=context->count-1;
        for(index=0;index<work->count;index++) {
            work->actors[index]=ResolveSceneRecord(work->ids[index]);
            SetActorSequence(work->actors[index],12);
        }
        SetSceneResource(gSceneResource,6,0,0,1);
        break;
    }
    case 1:
        ResumeScene();
        break;
    case 256: {
        struct SceneEvent stage_event;
        stage_event.parameter20=0x159;
        stage_event.parameter22=0x402;
        stage_event.parameter24=386+work->variant;
        stage_event.record=work->primary;
        work->stage=CreateTask(SceneStageCallback,40,&stage_event,owner);
        context->state++;
        break;
    }
    case 257:
        work->stage=PollSceneTask(work->stage);
        if(work->stage) break;
        work->prelude=StartScenePrelude(1,owner);
        context->state++;
        break;
    case 258: {
        u8 index;
        work->prelude=PollScenePrelude(work->prelude);
        if(work->prelude) break;
        work->window=CreateSceneWindow(owner);
        gDisplayRegisters.byte66&=0xDF;
        gDisplayRegisters.byte74=0;
        gDisplayRegisters.byte75=63&~(GetFirstBlendTargetBit2(2)|GetFirstBlendTargetBit2(3));
        gDisplayRegisters.byte76=0;
        gDisplayRegisters.byte77=16;
        for(index=0;index<work->count;index++) {
            ChangeRecordFlag(work->actors[index],1);
            SetActorWindowState(work->actors[index],1,1);
        }
        CollectActorPlanes(work->actors,work->planes,work->count);
        InitializeRamp(&work->ramp,0,159,90);
        work->overlay=StartSceneOverlay(gSceneOverlay,1,4,0,owner);
        context->state++;
        break;
    }
    case 259: {
        u8 layer_a,layer_b;
        u8 index;
        AdvanceRamp(&work->ramp);
        ApplySceneWindow(work->window,120,56,work->ramp.value);
        if(!RampDone(&work->ramp)) break;
        GetMapBackgrounds(&layer_a,&layer_b);
        {
            u32 mask_a=GetFirstBlendTargetBit(2);
            u32 mask_b=GetFirstBlendTargetBit(3);
            gDisplayRegisters.byte66=63&~(mask_a|mask_b|32);
        }
        {
            u32 mask_a=GetFirstBlendTargetBit(layer_a);
            u32 mask_b=GetFirstBlendTargetBit(layer_b);
            gDisplayRegisters.byte68=63&~(mask_a|mask_b);
        }
        PrepareSceneWindowEnd(work->window);
        for(index=0;index<work->count;index++)
            SetActorWindowState(work->actors[index],0,1);
        InitializeRamp(&work->ramp,0,159,40);
        work->delay=50;
        context->state++;
        break;
    }
    case 260: {
        u8 delays[8];
        struct SceneEvent actor_event;
        memcpy(delays,gActorDelays,8);
        if(work->delay && --work->delay) break;
        PollSceneTasks(work->tasks,2);
        if(work->next<work->count && work->counter==work->threshold) {
            u32 slot;
            PrepareSceneActor(work->actors[work->next]);
            slot=IsTaskActive(work->tasks[0]);
            actor_event.parameter20=work->planes[work->next];
            actor_event.parameter22=slot+10;
            actor_event.record=work->actors[work->next];
            work->tasks[slot]=CreateTask(SceneActorCallback,12,&actor_event,owner);
            work->threshold+=delays[work->next];
            work->next++;
        }
        AdvanceRamp(&work->ramp);
        work->counter++;
        ApplySceneWindow(work->window,120,56,work->ramp.value);
        if(!RampDone(&work->ramp) || work->next<work->count) break;
        gDisplayRegisters.control&=~GetBackgroundDisplayBit(2);
        gDisplayRegisters.control&=~GetBackgroundDisplayBit(3);
        gDisplayRegisters.control&=0xDFFF;
        context->state++;
        break;
    }
    case 261:
        work->window=DeleteSceneWindow(work->window);
        if(work->window) break;
        if(!PollSceneTasks(work->tasks,2)) break;
        context->state=2;
        break;
    }
    return 0;
}
