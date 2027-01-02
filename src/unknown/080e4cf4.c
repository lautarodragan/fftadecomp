#include "abi/upstream/shubshub/control_flags.h"
typedef struct TaskNode TaskNode;
struct SequenceEvent {u16 phase,unknown02;void *actor;u8 unknown08[12];short definition;u16 variant;u8 unknown18[4];};
struct ChildEvent {u16 phase,unknown02;void *record;u8 unknown08[12];u16 ordinal,flags;u8 unknown18[4];};
struct SequenceWork {u8 count,ordinal,delay,child_variant,variant,unknown05[3];TaskNode *auxiliary;void *actor;TaskNode *children[2],*opening;};
typedef char EventSize[sizeof(struct SequenceEvent)==28?1:-1];
typedef char ChildEventSize[sizeof(struct ChildEvent)==28?1:-1];
typedef char WorkSize[sizeof(struct SequenceWork)==28?1:-1];
extern TaskNode *CreateDefinitionEffectTask(void *,const void *,u8,u8,const void *,TaskNode *);
extern void FinishDefinitionSequence(void);
extern TaskNode *PollDefinitionEffectTask(TaskNode *);
extern u32 CountDefinitionTargets(void *,u16);
extern u32 PollDefinitionTaskArray(TaskNode **,u16);
extern void *GetDefinitionTargetRecord(void *,u8);
extern TaskNode *CreateDefinitionTask(const void *,u16,const void *,TaskNode *);
extern const u8 gOpeningSequence[],gChildEntry[],gAuxiliarySequence[],gModelResource[];
extern TaskNode *CreateDefinitionAuxiliaryTask(const void *,TaskNode *);
extern void ConfigureDefinitionAuxiliary(TaskNode *,u8,u8);
extern TaskNode *PollDefinitionAuxiliary(TaskNode *);
extern void PlaceDefinitionResource(const void *,u32,u32,s32,s32,u32);
extern u32 ReadDisplayLowMaskWord(u8);
extern u32 ReadDisplayHighMaskWord(u8);

static inline u32 IsActive(const void *task)
{
 if(task) return 1;
 return 0;
}

s32 OriginalActionCallback_000E4CF4(TaskNode *parent,struct SequenceEvent *event,struct SequenceWork *work)
{
 switch(event->phase) {
 case 0: {
  u8 count;
  work->variant=event->variant;
  work->actor=event->actor;
  if(event->definition==11) work->child_variant=0;
  else work->child_variant=1;
  count=5;
  if(work->variant!=0) count=0;
  work->opening=CreateDefinitionEffectTask(work->actor,gOpeningSequence,count,1,0,parent);
  break;
 }
 case 1:
  FinishDefinitionSequence();
  break;
 case 256:
  work->opening=PollDefinitionEffectTask(work->opening);
  if(work->opening!=0) break;
  work->count=CountDefinitionTargets(work->actor,0);
  if(work->count==0) {
   event->phase=2;
   break;
  }
  work->delay=1;
  work->auxiliary=CreateDefinitionAuxiliaryTask(gAuxiliarySequence,parent);
  ConfigureDefinitionAuxiliary(work->auxiliary,12,255);
  PlaceDefinitionResource(gModelResource,1,3,0,0,0);
  g_control_flags_03000940.winout_lo=63&~ReadDisplayLowMaskWord(3);
  g_control_flags_03000940.winout_hi=63;
  g_control_flags_03000940.display|=0x8000;
  ++event->phase;
  break;
 case 257: {
  struct ChildEvent child;
  u32 slot;
  work->auxiliary=PollDefinitionAuxiliary(work->auxiliary);
  PollDefinitionTaskArray(work->children,2);
  work->delay--;
  if(work->delay!=0) break;
  slot=IsActive(work->children[0]);
  child.ordinal=work->ordinal;
  child.flags=work->child_variant;
  child.record=GetDefinitionTargetRecord(work->actor,work->ordinal);
  work->children[slot]=CreateDefinitionTask(gChildEntry,44,&child,parent);
  work->delay=64;
  work->ordinal++;
  if(work->ordinal==work->count) ++event->phase;
  break;
 }
 case 258: {
  u32 mask,display;
  work->auxiliary=PollDefinitionAuxiliary(work->auxiliary);
  if(work->auxiliary!=0) break;
  if((u8)PollDefinitionTaskArray(work->children,2)==0) break;
  mask=ReadDisplayHighMaskWord(3);
  display=g_control_flags_03000940.display;
  display&=~mask;
  display&=0x7fff;
  g_control_flags_03000940.display=display;
  event->phase=2;
  break;
 }
 }
 return 0;
}
