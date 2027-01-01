#include "abi/upstream/shubshub/control_flags.h"
#define SHADOW g_control_flags_03000940

typedef struct TaskNode TaskNode;
struct SequenceEvent {u16 phase,unknown02;void *owner;u8 unknown08[12];u16 definition,variant;u8 unknown18[4];};
struct SequenceWork {u16 timer;u8 variant,unknown03;TaskNode *child,*second_child,*auxiliary,*palette,*control;void *owner;TaskNode *followup,*opening,*stage,*fade;};
extern TaskNode * CreateDefinitionEffectTask(void *,const void *,u8,u32,const void *,TaskNode *);
extern void FinishDefinitionSequence(void);
extern TaskNode * PollDefinitionEffectTask(TaskNode *);
extern TaskNode * CreateDefinitionFadeTask(u8,u16,TaskNode *);
extern TaskNode * PollDefinitionFadeTask(TaskNode *);
extern void PlaceDefinitionResource(const void *,u32,u32,s32,s32,u32);
extern TaskNode * CreateDefinitionAuxiliaryTask(const void *,TaskNode *);
extern TaskNode * CreateDefinitionPaletteTask(const void *,TaskNode *);
extern TaskNode * CreateDefinitionControlTask(u8,u16,u16,u16,const void *,TaskNode *);
extern TaskNode * CreateDefinitionTask(const void *,u16,const void *,TaskNode *);
extern TaskNode * CreateDefinitionStageTask(const void *,u8,u16,u8,TaskNode *);
extern void ClearRelatedRecordFlags(void *);
extern TaskNode * PollDefinitionAuxiliary(TaskNode *);
extern TaskNode * PollDefinitionPalette(TaskNode *);
extern void BeginDefinitionControlRelease(TaskNode *);
extern u32 ReadDisplayHighMaskWord(u8);
extern void RemoveCurrentGroupTask(TaskNode *);
extern void RemoveDefinitionControlTask(TaskNode *);
extern u32 CountDefinitionTargets(void *,u16);
extern TaskNode * CreateActionEffectChild(void *,u8,TaskNode *);
extern TaskNode * PollAndReleaseActionEffectChild(TaskNode *);
extern const u8 gOpeningSequence[],gStageSequence[],gFirstChildEntry[],gSecondChildEntry[],gResource[],gPaletteSequence[],gAuxiliarySequence[],gControlSequence[];

typedef char WorkSize[sizeof(struct SequenceWork)==44?1:-1];
s32 AdvanceAuthoredPairedChildOwnerFlags(TaskNode *,struct SequenceEvent *,struct SequenceWork *) __asm__("OriginalActionCallback_000EAD88");
s32 AdvanceAuthoredPairedChildOwnerFlags(TaskNode *parent,struct SequenceEvent *event,struct SequenceWork *work)
{
 u8 child_event[28];

 switch(event->phase) {
 case 0:
  work->variant=event->variant;
  work->owner=event->owner;
  if(work->variant!=0) break;
  work->opening=CreateDefinitionEffectTask(work->owner,gOpeningSequence,6,4,0,parent);
  break;
 case 1:
  FinishDefinitionSequence();
  break;
 case 256:
  if(work->variant!=0) {
   work->opening=PollDefinitionEffectTask(work->opening);
   if(work->opening!=0) break;
   event->phase=261;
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
  work->stage=CreateDefinitionStageTask(gStageSequence,2,4,0,parent);
  work->child=CreateDefinitionTask(gFirstChildEntry,20,child_event,parent);
  work->second_child=CreateDefinitionTask(gSecondChildEntry,728,child_event,parent);
  work->timer=120;
  ++event->phase;
  break;
 case 258:
  if(--work->timer!=0) break;
  PlaceDefinitionResource(gResource,0,2,0,0,0);
  work->palette=CreateDefinitionPaletteTask(gPaletteSequence,parent);
  work->auxiliary=CreateDefinitionAuxiliaryTask(gAuxiliarySequence,parent);
  work->control=CreateDefinitionControlTask(2,0,0,0,gControlSequence,parent);
  work->timer=240;
  ++event->phase;
  break;
 case 259:
  if(work->timer!=0) {
   if(--work->timer==0) {
    SHADOW.display&=~ReadDisplayHighMaskWord(3);
    RemoveCurrentGroupTask(work->child);
    work->child=0;
    RemoveCurrentGroupTask(work->second_child);
    work->second_child=0;
    work->fade=CreateDefinitionFadeTask(0,30,parent);
    ClearRelatedRecordFlags(work->owner);
   }
  }
  work->auxiliary=PollDefinitionAuxiliary(work->auxiliary);
  if(work->auxiliary!=0) break;
  work->palette=PollDefinitionPalette(work->palette);
  if(work->palette!=0) break;
  BeginDefinitionControlRelease(work->control);
  ++event->phase;
  break;
 case 260:
  work->fade=PollDefinitionFadeTask(work->fade);
  if(work->fade!=0) break;
  RemoveDefinitionControlTask(work->control);
  if((u8)CountDefinitionTargets(work->owner,0)==0) event->phase=2;
  else ++event->phase;
  break;
 case 261:
  work->followup=CreateActionEffectChild(work->owner,2,parent);
  ++event->phase;
  break;
 case 262:
  work->followup=PollAndReleaseActionEffectChild(work->followup);
  if(work->followup==0) event->phase=2;
  break;
 }
 return 0;
}
