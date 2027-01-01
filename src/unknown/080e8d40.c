#include "abi/upstream/shubshub/control_flags.h"
#define SHADOW g_control_flags_03000940

typedef struct TaskNode TaskNode;
struct SequenceEvent {u16 phase,unknown02;void *actor;u8 unknown08[14];u16 variant;u8 unknown18[4];};
struct SequenceWork {
 u16 timer;u8 variant,unknown03;s16 x,y;void *projected;
 u8 positioned_output[8];TaskNode *positioned,*palette,*auxiliary,*stage,*opening;
 void *actor;TaskNode *motion,*sequence;
};
typedef char EventSize[sizeof(struct SequenceEvent)==28?1:-1];
typedef char WorkSize[sizeof(struct SequenceWork)==52?1:-1];
extern TaskNode *CreateDefinitionEffectTask(void *,const void *,u8,u8,const void *,TaskNode *);
extern void FinishDefinitionSequence(void);
extern TaskNode *PollDefinitionEffectTask(TaskNode *);
extern u32 CountDefinitionTargets(void *,u16);
extern void *GetDefinitionTargetRecord(void *,u8);
extern void *ProjectDefinitionRecord(void *,s16 *,s16 *,s16 *);
extern void PlaceDefinitionResource(const void *,u32,u32,s32,s32,u32);
extern TaskNode *CreateDefinitionPaletteTask(const void *,TaskNode *);
extern void ConfigureDefinitionPalette(TaskNode *,u8);
extern TaskNode *CreateDefinitionAuxiliaryTask(const void *,TaskNode *);
extern TaskNode *CreateDefinitionStage(u8,u8,u8,const void *,TaskNode *);
extern void ConfigureDefinitionStage(TaskNode *,u8,u8,u8);
extern TaskNode *CreateDefinitionMotion(void *,const void *,u8,u16,u32,TaskNode *,u16);
extern TaskNode *CreateDefinitionSequence(const void *,u8,u16,u16,TaskNode *);
extern u32 TestDefinitionRecord(void *);
extern TaskNode *CreatePositionedDefinitionTask(s32,s32,s32,u8,u32,void *,const void *,TaskNode *);
extern TaskNode *PollDefinitionAuxiliary(TaskNode *);
extern u32 ReadDisplayHighMaskWord(u8);
extern TaskNode *PollDefinitionStage(TaskNode *);
extern void ReleaseDefinitionPalette(TaskNode *);
extern TaskNode *PollPositionedDefinitionTask(TaskNode *);
extern TaskNode *PollDefinitionMotion(TaskNode *);
extern const u8 gOpeningSequence[],gModelResource[],gPaletteSequence[],gAuxiliarySequence[],gStageParameters[],gMotionSequence[],gInitialSequence[],gPositionedSequence[],gDelayedSequence[];

s32 AdvanceAuthoredRecordCoordinateSequence(TaskNode *,struct SequenceEvent *,struct SequenceWork *) __asm__("OriginalActionCallback_000E8D40");
s32 AdvanceAuthoredRecordCoordinateSequence(TaskNode *parent,struct SequenceEvent *event,struct SequenceWork *work)
{
 switch(event->phase) {
 case 0: {
  u8 count;

  work->variant=event->variant;
  work->actor=event->actor;
  count=5;
  if(work->variant!=0) count=0;
  work->opening=CreateDefinitionEffectTask(work->actor,gOpeningSequence,count,1,0,parent);
  break;
 }
 case 1:
  FinishDefinitionSequence();
  break;
 case 256: {
  void *record;

  work->opening=PollDefinitionEffectTask(work->opening);
  if(work->opening!=0) break;
  if((u8)CountDefinitionTargets(work->actor,0)==0) {event->phase=2;break;}
  record=GetDefinitionTargetRecord(work->actor,0);
  work->projected=ProjectDefinitionRecord(record,&work->x,&work->y,0);
  PlaceDefinitionResource(gModelResource,0,2,work->x,work->y,0);
  work->palette=CreateDefinitionPaletteTask(gPaletteSequence,parent);
  ConfigureDefinitionPalette(work->palette,1);
  work->auxiliary=CreateDefinitionAuxiliaryTask(gAuxiliarySequence,parent);
  work->stage=CreateDefinitionStage(0,2,0,gStageParameters,parent);
  ConfigureDefinitionStage(work->stage,0,work->y-64,work->y);
  work->motion=CreateDefinitionMotion(record,gMotionSequence,12,160,4,parent,150);
  work->timer=150;
  work->sequence=CreateDefinitionSequence(gInitialSequence,1,4,0,parent);
  if((u8)TestDefinitionRecord(record)!=0) ++event->phase;
  else event->phase=258;
  break;
 }
 case 257:
  if(--work->timer!=0) break;
  work->positioned=CreatePositionedDefinitionTask(work->x,work->y,0,1,2,work->positioned_output,gPositionedSequence,parent);
  work->sequence=CreateDefinitionSequence(gDelayedSequence,1,4,0,parent);
  ++event->phase;
  break;
 case 258:
  work->auxiliary=PollDefinitionAuxiliary(work->auxiliary);
  if(work->auxiliary!=0) break;
  SHADOW.display&=~ReadDisplayHighMaskWord(2);
  work->stage=PollDefinitionStage(work->stage);
  if(work->stage!=0) break;
  if(work->palette!=0) {
   ReleaseDefinitionPalette(work->palette);
   work->palette=0;
  }
  work->positioned=PollPositionedDefinitionTask(work->positioned);
  if(work->positioned!=0) break;
  work->motion=PollDefinitionMotion(work->motion);
  if(work->motion!=0) break;
  event->phase=2;
  break;
 }
 return 0;
}
