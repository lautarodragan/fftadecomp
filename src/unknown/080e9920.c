#include "abi/upstream/shubshub/control_flags.h"
#define SHADOW g_control_flags_03000940

typedef struct TaskNode TaskNode;
struct SequenceEvent {u16 phase,unknown02;void *record;u32 parameter;u8 unknown0c[8];s16 definition;u16 variant;u8 unknown18[4];};
struct ChildEvent {u32 unknown00;void *record;u8 unknown08[12];u16 ordinal,direct;u8 unknown18[4];};
struct SequenceWork {
 u8 kind,count,ordinal,delay,direct,variant;u16 unknown06;
 TaskNode *children[2],*palettes[3],*flagged_palette,*auxiliary,*opening;
 void *owner;TaskNode *stage;void **records;u16 list_count,unknown36;
};
typedef char WorkSize[sizeof(struct SequenceWork)==56?1:-1];
typedef char EventSize[sizeof(struct SequenceEvent)==28?1:-1];
typedef char ChildSize[sizeof(struct ChildEvent)==28?1:-1];
extern TaskNode *CreateDefinitionEffectTask(void *,const void *,u8,u32,const void *,TaskNode *);
extern void FinishDefinitionSequence(void);
extern TaskNode *PollDefinitionEffectTask(TaskNode *);
extern u32 QueryDefinitionTargets(void *,u16,u16,TaskNode *);
extern void PlaceDefinitionResource(const void *,u32,u32,s32,s32,u32);
extern u16 ReadDisplayHighMaskWord(u8);
extern TaskNode *CreateDefinitionPaletteTask(const void *,TaskNode *);
extern TaskNode *CreateFlaggedDefinitionPaletteTask(const void *,TaskNode *,u16);
extern TaskNode *CreateDefinitionAuxiliaryTask(const void *,TaskNode *);
extern TaskNode *CreateDefinitionStageTask(const void *,u8,u16,u8,TaskNode *);
extern u32 PollDefinitionTaskArray(TaskNode **,u16);
/* Physical caller word is the already zero-extended byte; callee retains LOW8 consumption. */
extern void *GetDefinitionTargetRecord(void *,u32);
extern TaskNode *CreateDefinitionTask(const void *,u16,const void *,TaskNode *);
extern u32 TestEquipmentRecordFlag7(const void *);
extern TaskNode *PollDefinitionAuxiliary(TaskNode *);
extern u32 PollDefinitionPaletteArray(TaskNode **,u16);
extern TaskNode *PollDefinitionPalette(TaskNode *);
extern const u8 gOpeningCounts[],gModelResource[],gPalette0[],gPalette1[],gPalette2[],gFlaggedPalette[],gAuxiliarySequence[],gStageSequence[],gChildEntry[];
extern const void *const gOpeningSequences[];

s32 AdvanceAuthoredVariantTargetRecordSequence(TaskNode *,struct SequenceEvent *,struct SequenceWork *) __asm__("OriginalActionCallback_000E9920");
static inline u32 IsTaskActive(TaskNode *task)
{
 if(task) return 1;
 return 0;
}

s32 AdvanceAuthoredVariantTargetRecordSequence(TaskNode *parent,struct SequenceEvent *event,struct SequenceWork *work)
{
 struct ChildEvent child;

 switch(event->phase) {
 case 0: {
  u8 count;

  work->kind=0;
  if(event->definition==409) {
   work->kind=1;
   work->direct=1;
   work->records=event->record;
   work->list_count=event->parameter;
  } else {
   if(event->definition==313) work->kind=1;
   work->variant=event->variant;
   work->owner=event->record;
  }
  count=gOpeningCounts[work->kind];
  if(work->variant!=0) count=0;
  if(work->direct==0)
   work->opening=CreateDefinitionEffectTask(work->owner,gOpeningSequences[work->kind],count,1,0,parent);
  else
   work->opening=CreateDefinitionEffectTask(work->owner,gOpeningSequences[work->kind],count,7,0,parent);
  break;
 }
 case 1:
  FinishDefinitionSequence();
  break;
 case 256:
  work->opening=PollDefinitionEffectTask(work->opening);
  if(work->opening!=0) break;
  if(work->variant!=0) {
   work->delay=1;
   work->count=QueryDefinitionTargets(work->owner,0,170,parent);
   if(work->count==0) event->phase=259;
   else event->phase=258;
  } else ++event->phase;
  break;
 case 257:
  PlaceDefinitionResource(gModelResource,0,2,120,96,0);
  SHADOW.display|=ReadDisplayHighMaskWord(2);
  work->palettes[0]=CreateDefinitionPaletteTask(gPalette0,parent);
  work->palettes[1]=CreateDefinitionPaletteTask(gPalette1,parent);
  work->palettes[2]=CreateDefinitionPaletteTask(gPalette2,parent);
  work->flagged_palette=CreateFlaggedDefinitionPaletteTask(gFlaggedPalette,parent,135);
  work->auxiliary=CreateDefinitionAuxiliaryTask(gAuxiliarySequence,parent);
  work->delay=150;
  if(work->direct!=0) work->count=work->list_count;
  else work->count=QueryDefinitionTargets(work->owner,0,170,parent);
  work->stage=CreateDefinitionStageTask(gStageSequence,1,4,0,parent);
  if(work->count==0) event->phase=259;
  else ++event->phase;
  break;
 case 258: {
  u32 slot;

  PollDefinitionTaskArray(work->children,2);
  if(--work->delay!=0) break;
  slot=IsTaskActive(work->children[0]);
  child.ordinal=work->ordinal;
  child.direct=work->direct;
  if(work->direct!=0) child.record=work->records[work->ordinal];
  else child.record=GetDefinitionTargetRecord(work->owner,work->ordinal);
  work->children[slot]=CreateDefinitionTask(gChildEntry,36,&child,parent);
  work->delay=50;
  if(work->direct==0 && (u8)TestEquipmentRecordFlag7(child.record)==0) work->delay-=10;
  work->ordinal++;
  if(work->ordinal==work->count) ++event->phase;
  break;
 }
 case 259:
  work->auxiliary=PollDefinitionAuxiliary(work->auxiliary);
  if(work->auxiliary!=0) break;
  if((u8)PollDefinitionPaletteArray(work->palettes,3)==0) break;
  work->flagged_palette=PollDefinitionPalette(work->flagged_palette);
  if(work->flagged_palette!=0) break;
  SHADOW.display&=~ReadDisplayHighMaskWord(2);
  if((u8)PollDefinitionTaskArray(work->children,2)==0) break;
  SHADOW.display&=~ReadDisplayHighMaskWord(2);
  event->phase=2;
  break;
 }
 return 0;
}
