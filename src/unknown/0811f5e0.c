#define ADDRESS_03003940 0x03003940
#define ADDRESS_083A73F8 0x083A73F8
#define ADDRESS_085088B4 0x085088B4
#define ADDRESS_088F66E0 0x088F66E0
#define ADDRESS_088F68CC 0x088F68CC
#define ADDRESS_0894D018 0x0894D018
#define ADDRESS_0894DEDC 0x0894DEDC

#include "abi/upstream/shubshub/control_flags.h"
#define SHADOW g_control_flags_03000940
typedef struct SceneTransformDefinition {
    s16 first_start, first_end, second_start, second_end, angle_start, angle_end;
    u16 duration, opaque14;
} SceneTransformDefinition;
typedef struct SceneTransformRow {
    u16 tick;
    u8 mode, opaque03;
    SceneTransformDefinition definition;
} SceneTransformRow;
typedef struct SceneEvent {
    u16 state, opaque02;
    const SceneTransformDefinition *definition;
    void **objects;
    u8 opaque12[8];
    u16 mode, skip_background;
    u8 opaque24[4];
} SceneEvent;
typedef struct SecondStageWork {
    u16 flags;
    u16 tick;
    u8 opaque04[4];
    u8 ordinal;
    u8 opaque09[3];
    void *child, *sprite, *background, *sequence;
    void *windows[2];
    void *prelude;
    u8 opaque40[4];
} SecondStageWork;
typedef s32 (*SceneCallback)(void *,SceneEvent *,void *);
extern const s16 SecondStageScales[];
extern const SceneTransformRow SecondStageTimeline[];
extern void *StartPrelude(const void *,u32,void *) asm("RetailCall_080d7a70");
extern void *PollPrelude(void *) asm("RetailCall_080d7abc");
extern void CpuSet(const void *,void *,u32) asm("RetailCall_0814186c");
extern void StartStageResource(const void *,u32,u32,s32,s32,u32) asm("RetailCall_080d73ac");
extern void ApplyStageResource(const void *,u32,s32,s32,s32,s32,u32) asm("RetailCall_080d6e30");
extern void SetStageLayer(u32) asm("RetailCall_08003620");
extern u16 GetStageLayerMask(u32) asm("RetailCall_080035a8");
extern void *StartStageBackground(const void *,void *) asm("RetailCall_080d3e9c");
extern void *PollStageBackground(void *) asm("RetailCall_080d3f08");
extern void *CreateStageSprite(const void *,u32,s32,s32,u32,u32,u32,u32) asm("RetailCall_080d5cc0");
extern void *CreateStageWindow(u32,s32,s32,void *) asm("RetailCall_080dab84");
extern void SetStageWindowMode(void *,u32) asm("RetailCall_080d9ba8");
extern void ConfigureStageResourceA(const void *,u32,u32,u32,u32,u32) asm("RetailCall_080d7220");
extern void ConfigureStageResourceB(const void *,u32,u32,u32,u32,u32,u32) asm("RetailCall_080d72c8");
extern void *StartStageSequence(const void *,void *) asm("RetailCall_080d4704");
extern void StopSceneChild(void *) asm("RetailCall_08005b58");
extern void *CreateSceneChild(SceneCallback,u32,const SceneEvent *,void *) asm("RetailCall_08005b6c");
extern s32 PairedTransformChild(void *,SceneEvent *,void *) asm("StageChild_0811F28D");
extern void *PollStageSprite(void *) asm("RetailCall_08011484");
extern void *PollStageSequence(void *) asm("RetailCall_080d4774");
extern void *PollStageWindow(void *) asm("RetailCall_080d9b64");
s32 AdvanceAuthoredSecondStage(void *,SceneEvent *,SecondStageWork *) asm("RemainingBand43_0011F5E0");
s32 AdvanceAuthoredSecondStage(void *parent,SceneEvent *event,SecondStageWork *work)
{
    u16 zero;
    const s16 *scale;

    if (work->flags & 0x8000) return 0;
    switch (event->state) {
    case 0:
        work->prelude = StartPrelude((const void *)ADDRESS_083A73F8,6,parent);
        zero = 0;
        CpuSet(&zero,(void *)ADDRESS_03003940,0x01000010);
        break;
    case 1:
        break;
    case 256:
        work->prelude = PollPrelude(work->prelude);
        if (!work->prelude) {
            work->flags |= 1;
            event->state++;
        }
        break;
    case 257:
        StartStageResource((const void *)ADDRESS_088F66E0,0,2,120,80,0);
        scale = SecondStageScales;
        ApplyStageResource((const void *)ADDRESS_088F66E0,2,120,80,*scale,*scale,0);
        SetStageLayer(1);
        SHADOW.display |= GetStageLayerMask(2);
        work->background = StartStageBackground((const void *)ADDRESS_0894DEDC,parent);
        event->state++;
        break;
    case 258:
        if (work->tick <= 19)
            ApplyStageResource((const void *)ADDRESS_088F66E0,2,120,80,
                SecondStageScales[work->tick],SecondStageScales[work->tick],0);
        if (++work->tick > 19) {
            work->background = PollStageBackground(work->background);
            if (!work->background) {
                work->tick = 20;
                event->state++;
            }
        }
        break;
    case 259:
        if (--work->tick != 0) break;
        SHADOW.display &= ~GetStageLayerMask(2);
        SetStageLayer(0);
        work->sprite = CreateStageSprite((const void *)ADDRESS_085088B4,0,120,80,664,8,0,0);
        SHADOW.winin_lo = 31;
        SHADOW.winin_hi = 63;
        SHADOW.winout_lo = 31;
        SHADOW.win0h_hi = 0;
        SHADOW.win0h_lo = 0;
        SHADOW.win0v_hi = 0;
        SHADOW.win0v_lo = 255;
        SHADOW.win1h_hi = 0;
        SHADOW.win1h_lo = 0;
        SHADOW.win1v_hi = 0;
        SHADOW.win1v_lo = 255;
        SHADOW.display |= 0x6000;
        work->windows[0] = CreateStageWindow(1,0,0,parent);
        work->windows[1] = CreateStageWindow(0,0,0,parent);
        SetStageWindowMode(work->windows[0],1);
        SetStageWindowMode(work->windows[1],1);
        ConfigureStageResourceA((const void *)ADDRESS_088F68CC,1,3,0,0,0);
        ConfigureStageResourceB((const void *)ADDRESS_088F68CC,1,3,0,0,0,1);
        work->sequence = StartStageSequence((const void *)ADDRESS_0894D018,parent);
        event->state++;
        break;
    case 260: {
        SceneEvent child_event;

        if (work->tick == SecondStageTimeline[work->ordinal].tick) {
            if (work->child) StopSceneChild(work->child);
            child_event.mode = SecondStageTimeline[work->ordinal].mode;
            child_event.skip_background = 0;
            child_event.definition = &SecondStageTimeline[work->ordinal].definition;
            child_event.objects = &work->windows[0];
            work->child = CreateSceneChild(PairedTransformChild,60,&child_event,parent);
            work->ordinal++;
        }
        work->tick++;
        if (work->ordinal > 6) {
            work->sprite = PollStageSprite(work->sprite);
            if (!work->sprite) {
                work->tick = 12;
                event->state++;
            }
        }
        break;
    }
    case 261:
        if (work->tick != 0) {
            if (--work->tick != 0) break;
            work->flags |= 2;
        }
        if (work->child) {
            StopSceneChild(work->child);
            work->child = 0;
        }
        SHADOW.display &= 0x9FFF;
        work->sequence = PollStageSequence(work->sequence);
        if (work->sequence) break;
        work->windows[0] = PollStageWindow(work->windows[0]);
        if (work->windows[0]) break;
        work->windows[1] = PollStageWindow(work->windows[1]);
        if (work->windows[1]) break;
        event->state = 2;
        break;
    }
    return 0;
}
typedef char EventSize[(sizeof(SceneEvent)==28)?1:-1];
typedef char WorkSize[(sizeof(SecondStageWork)==44)?1:-1];
typedef char TimelineStride[(sizeof(SceneTransformRow)==20)?1:-1];
