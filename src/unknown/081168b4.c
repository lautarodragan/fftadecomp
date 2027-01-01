#include "abi/upstream/shubshub/control_flags.h"
#define SHADOW g_control_flags_03000940

typedef struct TaskNode TaskNode;typedef void (*TaskCallback)(TaskNode *,void *,void *);
struct SequenceEvent {u16 phase,unknown02;void *owner;u8 unknown08[12];s16 definition;u16 variant;u8 unknown18[4];};
struct PartialEvent {u8 untouched[28];};
struct SequenceWork {u16 timer;u8 ordinal,count,variant;u8 untouched05[7];TaskNode *child;u32 untouched16;void *record;TaskNode *auxiliary,*palette,*opening;void *owner;TaskNode *motions[4],*stage;};
extern TaskNode * CreateDefinitionEffectTask(void *,const void *,u32,u32,const void *,TaskNode *);
extern u32 ReadDefinitionTargetRowCount(const void *);
extern void * GetSelectedDefinitionRecord(void *,u32);
extern void RefreshActorCurrentDirection(void *);
extern void FinishDefinitionSequence(void);
extern TaskNode * PollDefinitionEffectTask(TaskNode *);
extern void ConfigureDefinitionRecordResource(const void *,u8,u8,s32,u32,u32);
extern TaskNode * CreateDefinitionAuxiliaryTask(const void *,TaskNode *);
extern TaskNode * CreateDefinitionPaletteTask(const void *,TaskNode *);
extern TaskNode * CreateDefinitionStageTask(const void *,u8,u16,u8,TaskNode *);
extern TaskNode * CreateTaskInCurrentGroup(TaskCallback,u16,const void *,TaskNode *);
extern TaskNode * PollDefinitionAuxiliary(TaskNode *);
extern u32 ReadDisplayHighMaskWord(u8);
extern TaskNode * PollDefinitionPalette(TaskNode *);
extern TaskNode * PollAndReleaseDefinitionChild(TaskNode *);
extern void * GetDefinitionTargetRecord(void *,u32);
extern void * ReadOptionalDefinitionObjectCell(const void *);
extern u32 ApplyDefinitionCoordinateRectangle(const void *);
extern u32 ReadDefinitionReadiness(void);
extern u32 PollAndReleaseChildArray(TaskNode **,u32);
extern TaskNode * CreateDefinitionMotionTask(void *,const void *,u8,u16,u32,TaskNode *,u16);
extern const u8 gOpeningSequence[],gResourceRecord[],gAuxiliarySequence[],gPaletteSequence[],gStageSequence[],gMotionRow[];
extern void AdvanceUninitializedPartialChild(TaskNode *,void *,void *);

typedef char WorkSize[sizeof(struct SequenceWork)==60?1:-1];
typedef char PartialEventSize[sizeof(struct PartialEvent)==28?1:-1];
s32 AdvanceAuthoredIteratedTargetMotionSequence(TaskNode *,struct SequenceEvent *,struct SequenceWork *) __asm__("OriginalActionCallback_001168B4");
s32 AdvanceAuthoredIteratedTargetMotionSequence(TaskNode *parent,struct SequenceEvent *event,struct SequenceWork *work)
{
 struct PartialEvent partial;

 switch(event->phase) {
 case 0: {
  u32 count;
  u8 ordinal;

  work->variant=event->variant;
  work->owner=event->owner;
  count=4;
  if(work->variant!=0) count=0;
  work->opening=CreateDefinitionEffectTask(work->owner,gOpeningSequence,count,7,0,parent);
  work->count=ReadDefinitionTargetRowCount(work->owner);
  for(ordinal=0;ordinal<work->count;ordinal++)
   RefreshActorCurrentDirection(GetSelectedDefinitionRecord(work->owner,ordinal));
  break;
 }
 case 1:
  FinishDefinitionSequence();
  break;
 case 256:
  work->opening=PollDefinitionEffectTask(work->opening);
  if(work->opening!=0) break;
  ConfigureDefinitionRecordResource(gResourceRecord,0,2,0,0,0);
  work->auxiliary=CreateDefinitionAuxiliaryTask(gAuxiliarySequence,parent);
  work->palette=CreateDefinitionPaletteTask(gPaletteSequence,parent);
  work->stage=CreateDefinitionStageTask(gStageSequence,2,4,0,parent);
  work->timer=60;
  ++event->phase;
  break;
 case 257:
  if(--work->timer!=0) break;
  work->child=CreateTaskInCurrentGroup(AdvanceUninitializedPartialChild,364,&partial,parent);
  ++event->phase;
  break;
 case 258:
  work->auxiliary=PollDefinitionAuxiliary(work->auxiliary);
  if(work->auxiliary!=0) break;
  SHADOW.display&=~ReadDisplayHighMaskWord(2);
  work->palette=PollDefinitionPalette(work->palette);
  if(work->palette!=0) break;
  work->child=PollAndReleaseDefinitionChild(work->child);
  if(work->child!=0) break;
  work->timer=1;
  ++event->phase;
  break;
 case 259:
  if(--work->timer!=0) break;
  work->record=GetDefinitionTargetRecord(work->owner,work->ordinal);
  ApplyDefinitionCoordinateRectangle(ReadOptionalDefinitionObjectCell(work->record));
  ++event->phase;
 case 260: {
  u32 flags;
  u32 odd;

  if((u8)ReadDefinitionReadiness()!=0) break;
  PollAndReleaseChildArray(work->motions,4);
  odd=work->ordinal&1;
  flags=2;
  if(odd) flags=4;
  work->motions[work->ordinal&3]=CreateDefinitionMotionTask(work->record,gMotionRow,12-(work->ordinal&6),10,flags|8,parent,10);
  work->ordinal++;
  if(work->ordinal==work->count) ++event->phase;
  else {
   work->timer=40;
   event->phase=259;
  }
  break;
 }
 case 261:
  if((u8)PollAndReleaseChildArray(work->motions,4)!=0) event->phase=2;
  break;
 }
 return 0;
}
