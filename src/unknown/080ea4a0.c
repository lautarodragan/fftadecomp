#include "abi/upstream/shubshub/control_flags.h"
#define SHADOW g_control_flags_03000940

typedef struct TaskNode TaskNode;
struct SequenceEvent {u16 phase,unknown02;void *owner;u8 unknown08[12];u16 definition,variant;u8 unknown18[4];};
struct SequenceWork {TaskNode *child;u8 variant,unknown05[3];u16 timer,unknown0a;void *owner;TaskNode *positioned;u8 output[32];TaskNode *auxiliary,*palette,*control,*opening,*followup,*stage,*fade;};
extern TaskNode * CreateDefinitionEffectTask(void *,const void *,u8,u32,const void *,TaskNode *);
extern void FinishDefinitionSequence(void);
extern TaskNode * PollDefinitionEffectTask(TaskNode *);
extern TaskNode * CreateDefinitionFadeTask(u8,u16,TaskNode *);
extern TaskNode * PollDefinitionFadeTask(TaskNode *);
extern void PlaceDefinitionResource(const void *,u32,u32,s32,s32,u32);
extern TaskNode * CreatePositionedDefinitionTask(s32,s32,s32,u8,u32,void *,const void *,TaskNode *);
extern TaskNode * CreateDefinitionAuxiliaryTask(const void *,TaskNode *);
extern TaskNode * CreateDefinitionPaletteTask(const void *,TaskNode *);
extern TaskNode * CreateDefinitionControlTask(u8,u8,u8,const void *,TaskNode *);
extern void SetDefinitionControlPair(TaskNode *,u8,u8,u8);
extern TaskNode * CreateDefinitionTask(const void *,u16,const void *,TaskNode *);
extern TaskNode * CreateDefinitionStageTask(const void *,u8,u16,u8,TaskNode *);
extern void ClearRelatedRecordFlags(void *);
extern TaskNode * PollAndReleasePositionedDefinitionTask(TaskNode *);
extern TaskNode * PollDefinitionAuxiliary(TaskNode *);
extern TaskNode * PollDefinitionPalette(TaskNode *);
extern void BeginDefinitionControlRelease(TaskNode *);
extern u32 ReadDisplayHighMaskWord(u8);
extern void RemoveCurrentGroupTask(TaskNode *);
extern void RemoveDefinitionControlTask(TaskNode *);
extern u32 CountDefinitionTargets(void *,u16);
extern TaskNode * CreateActionEffectChild(void *,u8,TaskNode *);
extern TaskNode * PollAndReleaseActionEffectChild(TaskNode *);
extern const u8 gOpeningSequence[],gResource[],gPositionSequence[],gAuxiliarySequence[],gPaletteSequence[],gControlSequence[],gChildEntry[],gStageSequence[];

typedef char WorkSize[sizeof(struct SequenceWork)==80?1:-1];
s32 AdvanceAuthoredTimedOwnerFlagSequence(TaskNode *,struct SequenceEvent *,struct SequenceWork *) __asm__("OriginalActionCallback_000EA4A0");
s32 AdvanceAuthoredTimedOwnerFlagSequence(TaskNode *parent,struct SequenceEvent *event,struct SequenceWork *work)
{
 u8 child_event[28];

 switch(event->phase) {
 case 0:
  work->variant=event->variant;
  work->owner=event->owner;
  if(work->variant!=0) break;
  work->opening=CreateDefinitionEffectTask(work->owner,gOpeningSequence,4,4,0,parent);
  break;
 case 1:
  FinishDefinitionSequence();
  break;
 case 256:
  if(work->variant!=0) {
   work->opening=PollDefinitionEffectTask(work->opening);
   if(work->opening!=0) break;
   event->phase=260;
  } else {
   work->fade=CreateDefinitionFadeTask(1,30,parent);
   ++event->phase;
  }
  break;
 case 257:
  work->opening=PollDefinitionEffectTask(work->opening);
  if(work->opening!=0) break;
  work->fade=PollDefinitionFadeTask(work->fade);
  if(work->fade!=0) break;
  PlaceDefinitionResource(gResource,0,2,0,0,0);
  work->positioned=CreatePositionedDefinitionTask(0,0,0,0,8,work->output,gPositionSequence,parent);
  work->auxiliary=CreateDefinitionAuxiliaryTask(gAuxiliarySequence,parent);
  work->palette=CreateDefinitionPaletteTask(gPaletteSequence,parent);
  work->control=CreateDefinitionControlTask(1,2,0,gControlSequence,parent);
  SetDefinitionControlPair(work->control,0,4,155);
  SetDefinitionControlPair(work->control,1,64,111);
  work->child=CreateDefinitionTask(gChildEntry,8,child_event,parent);
  work->stage=CreateDefinitionStageTask(gStageSequence,10,4,0,parent);
  work->timer=301;
  ++event->phase;
  break;
 case 258: {
  u32 ready=1;

  if(work->timer!=0 && --work->timer==0) {
   work->fade=CreateDefinitionFadeTask(0,30,parent);
   ClearRelatedRecordFlags(work->owner);
  }
  work->positioned=PollAndReleasePositionedDefinitionTask(work->positioned);
  if(work->positioned!=0) ready=0;
  work->auxiliary=PollDefinitionAuxiliary(work->auxiliary);
  if(work->auxiliary!=0) ready=0;
  work->palette=PollDefinitionPalette(work->palette);
  if(work->palette!=0) ready=0;
  if(ready==0) break;
  BeginDefinitionControlRelease(work->control);
  SHADOW.display&=~ReadDisplayHighMaskWord(2);
  RemoveCurrentGroupTask(work->child);
  work->child=0;
  ++event->phase;
  break;
 }
 case 259:
  work->fade=PollDefinitionFadeTask(work->fade);
  if(work->fade!=0) break;
  RemoveDefinitionControlTask(work->control);
  if((u8)CountDefinitionTargets(work->owner,0)==0) event->phase=2;
  else ++event->phase;
  break;
 case 260:
  work->followup=CreateActionEffectChild(work->owner,0,parent);
  ++event->phase;
  break;
 case 261:
  work->followup=PollAndReleaseActionEffectChild(work->followup);
  if(work->followup==0) event->phase=2;
  break;
 }
 return 0;
}
