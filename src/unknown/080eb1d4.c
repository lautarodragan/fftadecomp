typedef unsigned char u8;typedef unsigned short u16;typedef signed int s32;typedef unsigned int u32;typedef struct TaskNode TaskNode;
struct SequenceEvent {u16 phase,unknown02;void *owner;u8 unknown08[12];u16 definition,variant;u8 unknown18[4];};
struct SequenceWork {u16 timer;u8 variant,unknown03;TaskNode *child,*positioned;u8 output[8];TaskNode *auxiliary,*palette;void *owner;TaskNode *opening,*followup,*stage,*fade;};
extern TaskNode * CreateDefinitionEffectTask(void *,const void *,u8,u32,const void *,TaskNode *);
extern void FinishDefinitionSequence(void);
extern TaskNode * PollDefinitionEffectTask(TaskNode *);
extern TaskNode * CreateDefinitionFadeTask(u8,u16,TaskNode *);
extern TaskNode * PollDefinitionFadeTask(TaskNode *);
extern void PlaceDefinitionResource(const void *,u32,u32,s32,s32,u32);
extern TaskNode * CreatePositionedDefinitionTask(s32,s32,s32,u8,u32,void *,const void *,TaskNode *);
extern TaskNode * CreateDefinitionAuxiliaryTask(const void *,TaskNode *);
extern TaskNode * CreateDefinitionPaletteTask(const void *,TaskNode *);
extern u32 IsTaskStateTwo(const TaskNode *);
extern TaskNode * CreateDefinitionTask(const void *,u16,const void *,TaskNode *);
extern TaskNode * CreateDefinitionStageTask(const void *,u8,u16,u8,TaskNode *);
extern void ClearRelatedRecordFlags(void *);
extern TaskNode * PollAndReleasePositionedDefinitionTask(TaskNode *);
extern TaskNode * PollDefinitionAuxiliary(TaskNode *);
extern TaskNode * PollDefinitionPalette(TaskNode *);
extern void RemoveCurrentGroupTask(TaskNode *);
extern u32 CountDefinitionTargets(void *,u16);
extern TaskNode * CreateActionEffectChild(void *,u8,TaskNode *);
extern TaskNode * PollAndReleaseActionEffectChild(TaskNode *);
extern const u8 gOpeningSequence[],gChildEntry[],gStageSequence[],gPositionSequence[],gResource[],gAuxiliarySequence[],gPaletteSequence[];

typedef char WorkSize[sizeof(struct SequenceWork)==48?1:-1];
s32 AdvanceAuthoredOwnerChildAndTargetSequence(TaskNode *,struct SequenceEvent *,struct SequenceWork *) __asm__("OriginalActionCallback_000EB1D4");
s32 AdvanceAuthoredOwnerChildAndTargetSequence(TaskNode *parent,struct SequenceEvent *event,struct SequenceWork *work)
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
  work->child=CreateDefinitionTask(gChildEntry,100,child_event,parent);
  work->stage=CreateDefinitionStageTask(gStageSequence,3,4,0,parent);
  work->timer=64;
  ++event->phase;
  break;
 case 258:
  if(--work->timer!=0) break;
  work->positioned=CreatePositionedDefinitionTask(0,0,0,0,2,work->output,gPositionSequence,parent);
  work->timer=30;
  ++event->phase;
  break;
 case 259:
  if(work->child!=0 && IsTaskStateTwo(work->child)!=0) {
   RemoveCurrentGroupTask(work->child);
   work->child=0;
  }
  if(--work->timer!=0) break;
  PlaceDefinitionResource(gResource,0,2,120,80,0);
  work->auxiliary=CreateDefinitionAuxiliaryTask(gAuxiliarySequence,parent);
  work->palette=CreateDefinitionPaletteTask(gPaletteSequence,parent);
  work->timer=131;
  ++event->phase;
  break;
 case 260:
  if(work->timer!=0) {
   if(--work->timer!=0) break;
   work->fade=CreateDefinitionFadeTask(0,30,parent);
   ClearRelatedRecordFlags(work->owner);
  }
  work->positioned=PollAndReleasePositionedDefinitionTask(work->positioned);
  if(work->positioned!=0) break;
  work->auxiliary=PollDefinitionAuxiliary(work->auxiliary);
  if(work->auxiliary!=0) break;
  work->palette=PollDefinitionPalette(work->palette);
  if(work->palette!=0) break;
  work->fade=PollDefinitionFadeTask(work->fade);
  if(work->fade!=0) break;
  if((u8)CountDefinitionTargets(work->owner,0)==0) event->phase=2;
  else ++event->phase;
  break;
 case 261:
  work->followup=CreateActionEffectChild(work->owner,3,parent);
  ++event->phase;
  break;
 case 262:
  work->followup=PollAndReleaseActionEffectChild(work->followup);
  if(work->followup==0) event->phase=2;
  break;
 }
 return 0;
}
