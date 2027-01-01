#include "abi/upstream/shubshub/control_flags.h"
#define SHADOW g_control_flags_03000940
typedef struct TaskNode TaskNode;
struct SequenceEvent {u16 phase,unknown02;void *owner;u8 unknown08[12];u16 definition,variant;u8 unknown18[4];};
struct CoordinateCurve {union {u32 word;u16 halves[2];} initial;u8 unknown04[40];};
struct SequenceWork {u16 timer;u8 variant,unknown03;TaskNode *child,*auxiliary,*palettes[3],*control;struct CoordinateCurve first_curve,second_curve;void *owner;TaskNode *opening,*followup,*stage,*fade;};
extern TaskNode * CreateDefinitionEffectTask(void *,const void *,u8,u32,const void *,TaskNode *);
extern void FinishDefinitionSequence(void);
extern TaskNode * PollDefinitionEffectTask(TaskNode *);
extern TaskNode * CreateDefinitionFadeTask(u8,u16,TaskNode *);
extern TaskNode * PollDefinitionFadeTask(TaskNode *);
extern void PlaceDefinitionResource(const void *,u32,u32,s32,s32,u32);
extern TaskNode * CreateDefinitionAuxiliaryTask(const void *,TaskNode *);
extern void CreateDefinitionPaletteSet(const void *,TaskNode **,u16,TaskNode *);
extern void SetDefinitionPaletteMode(TaskNode *,u8);
extern void RemoveDefinitionPaletteSet(TaskNode **,u16);
extern TaskNode * CreateDefinitionObjectTask(u8,u8,u8,TaskNode *);
extern u32 ReadDefinitionObjectDataWord(TaskNode *);
extern void UpdateDefinitionObjectShape(TaskNode *,u32,u32,u32,u16);
extern void CommitDefinitionObjectUpdate(TaskNode *);
extern void InitializeCoordinateCurve(struct CoordinateCurve *,s32,s32,s32,s32);
extern void AdvanceCoordinateCurve(struct CoordinateCurve *);
extern u32 IsCoordinateCurveComplete(const struct CoordinateCurve *);
extern u32 ReadDisplayLowMaskByte(u8);
extern u32 IsTaskStateTwo(const TaskNode *);
extern TaskNode * CreateDefinitionTask(const void *,u16,const void *,TaskNode *);
extern TaskNode * CreateDefinitionStageTask(const void *,u8,u16,u8,TaskNode *);
extern void ClearRelatedRecordFlags(void *);
extern TaskNode * PollDefinitionAuxiliary(TaskNode *);
extern void BeginDefinitionControlRelease(TaskNode *);
extern u32 ReadDisplayHighMaskWord(u8);
extern void RemoveCurrentGroupTask(TaskNode *);
extern void RemoveDefinitionControlTask(TaskNode *);
extern u32 CountDefinitionTargets(void *,u16);
extern TaskNode * CreateActionEffectChild(void *,u8,TaskNode *);
extern TaskNode * PollAndReleaseActionEffectChild(TaskNode *);
extern const u8 gOpeningSequence[],gResource[],gPaletteSet[],gStageSequence[],gChildEntry[],gAuxiliarySequence[];
typedef char WorkSize[sizeof(struct SequenceWork)==136?1:-1];
typedef char CurveSize[sizeof(struct CoordinateCurve)==44?1:-1];
s32 AdvanceAuthoredCurvedOwnerFlagSequence(TaskNode *,struct SequenceEvent *,struct SequenceWork *) __asm__("OriginalActionCallback_000EB740");
s32 AdvanceAuthoredCurvedOwnerFlagSequence(TaskNode *parent,struct SequenceEvent *event,struct SequenceWork *work)
{
 u8 child_event[28];

 switch(event->phase) {
 case 0:
  work->variant=event->variant;
  work->owner=event->owner;
  if(work->variant!=0) break;
  work->opening=CreateDefinitionEffectTask(work->owner,gOpeningSequence,5,4,0,parent);
  break;
 case 1:
  FinishDefinitionSequence();
  break;
 case 256:
  if(work->variant!=0) {
   work->opening=PollDefinitionEffectTask(work->opening);
   if(work->opening!=0) break;
   event->phase=262;
  } else {
   work->fade=CreateDefinitionFadeTask(1,30,parent);
   ++event->phase;
  }
  break;
 case 257: {
  u8 index;

  work->opening=PollDefinitionEffectTask(work->opening);
  if(work->opening!=0) break;
  work->fade=PollDefinitionFadeTask(work->fade);
  if(work->fade!=0) break;
  PlaceDefinitionResource(gResource,0,2,0,0,0);
  CreateDefinitionPaletteSet(gPaletteSet,work->palettes,3,parent);
  for(index=0;index<3;index++) SetDefinitionPaletteMode(work->palettes[index],1);
  work->control=CreateDefinitionObjectTask(0,0,0,parent);
  ReadDefinitionObjectDataWord(work->control);
  InitializeCoordinateCurve(&work->first_curve,0,0,120,89);
  InitializeCoordinateCurve(&work->second_curve,0,0,80,89);
  UpdateDefinitionObjectShape(work->control,120,80,work->first_curve.initial.halves[0],(u16)work->second_curve.initial.word);
  SHADOW.winin_lo=63;
  SHADOW.winout_lo=63&~ReadDisplayLowMaskByte(2);
  SHADOW.win0h_hi=0;
  SHADOW.win0h_lo=0;
  SHADOW.win0v_hi=0;
  SHADOW.win0v_lo=255;
  SHADOW.display|=0x2000;
  work->stage=CreateDefinitionStageTask(gStageSequence,1,4,0,parent);
  ++event->phase;
  break;
 }
 case 258:
  AdvanceCoordinateCurve(&work->first_curve);
  AdvanceCoordinateCurve(&work->second_curve);
  UpdateDefinitionObjectShape(work->control,120,80,work->first_curve.initial.halves[0],(u16)work->second_curve.initial.word);
  CommitDefinitionObjectUpdate(work->control);
  if(IsCoordinateCurveComplete(&work->first_curve)==0) break;
  if(IsCoordinateCurveComplete(&work->second_curve)==0) break;
  work->child=CreateDefinitionTask(gChildEntry,1228,child_event,parent);
  work->timer=250;
  ++event->phase;
  break;
 case 259:
  if(--work->timer!=0) break;
  work->auxiliary=CreateDefinitionAuxiliaryTask(gAuxiliarySequence,parent);
  work->timer=30;
  ++event->phase;
  break;
 case 260:
  if(--work->timer!=0) break;
  if(work->child!=0 && IsTaskStateTwo(work->child)!=0) {
   RemoveCurrentGroupTask(work->child);
   work->child=0;
  }
  RemoveDefinitionPaletteSet(work->palettes,3);
  BeginDefinitionControlRelease(work->control);
  SHADOW.display&=~ReadDisplayHighMaskWord(2);
  SHADOW.display&=0xdfff;
  work->fade=CreateDefinitionFadeTask(0,30,parent);
  ClearRelatedRecordFlags(work->owner);
  ++event->phase;
  break;
 case 261:
  work->auxiliary=PollDefinitionAuxiliary(work->auxiliary);
  if(work->auxiliary!=0) break;
  work->fade=PollDefinitionFadeTask(work->fade);
  if(work->fade!=0) break;
  RemoveDefinitionControlTask(work->control);
  if((u8)CountDefinitionTargets(work->owner,0)==0) event->phase=2;
  else ++event->phase;
  break;
 case 262:
  work->followup=CreateActionEffectChild(work->owner,4,parent);
  ++event->phase;
  break;
 case 263:
  work->followup=PollAndReleaseActionEffectChild(work->followup);
  if(work->followup==0) event->phase=2;
  break;
 }
 return 0;
}
