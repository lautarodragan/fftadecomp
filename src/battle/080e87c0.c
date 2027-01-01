#include "abi/upstream/shubshub/control_flags.h"
#define SHADOW g_control_flags_03000940
typedef struct TaskNode TaskNode;
struct SequenceEvent {u16 phase,unknown02;void *actor;u8 unknown08[12];s16 definition;u16 variant;u8 unknown18[4];};
struct ChildEvent {u32 unknown00;void *record;u8 unknown08[12];u16 selector,ordinal;u8 unknown18[4];};
struct SequenceWork {u8 selector,variant,count,ordinal,delay,special,ready,unknown07;void *record;TaskNode *motion;void *actor;TaskNode *children[2],*opening;};
typedef char EventSize[sizeof(struct SequenceEvent)==28?1:-1];
typedef char ChildSize[sizeof(struct ChildEvent)==28?1:-1];
typedef char WorkSize[sizeof(struct SequenceWork)==32?1:-1];
/* The fourth incoming word is physically full width; the callee consumes LOW8.
 * The two source branches define its only actual values, 0 and 1. */
extern TaskNode *CreateDefinitionEffectTask(void *,const void *,u8,u32,const void *,TaskNode *);
extern void FinishDefinitionSequence(void);
extern TaskNode *PollDefinitionEffectTask(TaskNode *);
extern void PlaceDefinitionResource(const void *,u32,u32,s32,s32,u32);
extern u32 ReadDisplayLowMaskWord(u8);
extern u32 TestDefinitionActor(void *);
extern TaskNode *CreateRecordMotion(void *,void **,u16,u8,u8 *,const void *,u16,u32,TaskNode *);
extern u32 QueryRecordBoundary(void *);
extern u32 QueryDefinitionReadiness(void);
extern u32 CountDefinitionTargets(void *,u16);
extern u32 PollDefinitionTaskArray(TaskNode **,u16);
extern void *GetDefinitionTargetRecord(void *,u8);
extern TaskNode *CreateDefinitionTask(const void *,u16,const void *,TaskNode *);
extern u32 PollDefinitionRecord(void *);
extern u32 ReadDisplayHighMaskWord(u8);
extern const u8 gOpeningCounts[],gModelResource[],gMotionSequence[],gSpawnDelays[],gChildEntry[];
extern const void *const gOpeningSequences[];
s32 AdvanceAuthoredSpecialRecordTargetSequence(TaskNode *,struct SequenceEvent *,struct SequenceWork *) __asm__("OriginalActionCallback_000E87C0");
static inline u32 IsTaskActive(TaskNode *task)
{
 if(task) return 1;
 return 0;
}

s32 AdvanceAuthoredSpecialRecordTargetSequence(TaskNode *parent,struct SequenceEvent *event,struct SequenceWork *work)
{
 struct ChildEvent child;

 switch(event->phase) {
 case 0: {
  u32 mode;
  u8 count;

  if(event->definition!=233) {
   work->selector=event->definition-30;
   work->special=0;
   mode=1;
  } else {
   work->selector=0;
   work->special=1;
   mode=0;
  }
  work->variant=event->variant;
  work->actor=event->actor;
  count=gOpeningCounts[work->selector];
  if(work->variant!=0) count=0;
  work->opening=CreateDefinitionEffectTask(work->actor,gOpeningSequences[work->selector],count,mode,0,parent);
  break;
 }
 case 1:
  FinishDefinitionSequence();
  break;
 case 256:
  work->opening=PollDefinitionEffectTask(work->opening);
  if(work->opening!=0) break;
  PlaceDefinitionResource(gModelResource,1,3,0,0,0);
  SHADOW.winout_lo=63&~ReadDisplayLowMaskWord(3);
  SHADOW.winout_hi=63;
  SHADOW.display|=0x8000;
  if(work->special!=0) {
   if((u8)TestDefinitionActor(work->actor)!=0) {event->phase=2;break;}
   work->motion=CreateRecordMotion(work->actor,&work->record,0x8007,2,&work->ready,gMotionSequence,5,0,parent);
   ++event->phase;
  } else event->phase=259;
  break;
 case 257:
  if(work->ready==0) break;
  QueryRecordBoundary(work->actor);
  work->ordinal=4;
  ++event->phase;
  break;
 case 258:
  if(work->ordinal!=0 && --work->ordinal!=0) break;
  if((u8)QueryDefinitionReadiness()!=0) break;
  ++event->phase;
  break;
 case 259:
  work->count=CountDefinitionTargets(work->actor,0);
  if(work->count==0) event->phase=2;
  else {
   work->delay=1;
   ++event->phase;
  }
  break;
 case 260: {
  u32 slot;

  PollDefinitionTaskArray(work->children,2);
  if(--work->delay!=0) break;
  slot=IsTaskActive(work->children[0]);
  child.selector=work->selector;
  child.ordinal=work->ordinal;
  child.record=GetDefinitionTargetRecord(work->actor,work->ordinal);
  work->children[slot]=CreateDefinitionTask(gChildEntry,52,&child,parent);
  work->delay=gSpawnDelays[work->selector];
  work->ordinal++;
  if(work->ordinal==work->count) ++event->phase;
  break;
 }
 case 261:
  if(work->special!=0 && (u8)PollDefinitionRecord(work->record)==0) break;
  if((u8)PollDefinitionTaskArray(work->children,2)==0) break;
  SHADOW.display&=~ReadDisplayHighMaskWord(3);
  SHADOW.display&=0x7fff;
  event->phase=2;
  break;
 }
 return 0;
}
