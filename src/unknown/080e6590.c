#include "abi/upstream/shubshub/control_flags.h"

#define SHADOW g_control_flags_03000940
typedef struct TaskNode TaskNode;
struct SequenceEvent {u16 phase,unknown02;void *actor;u8 unknown08[12];short definition;u16 variant;u8 unknown18[4];};
struct ChildEvent {u16 phase,unknown02;void *record;u8 unknown08[12];u16 ordinal,unwritten22;u8 unknown18[4];};
struct SequenceWork {u8 count,ordinal,delay,variant;void *actor;TaskNode *children[2],*opening;};
typedef char EventSize[sizeof(struct SequenceEvent)==28?1:-1];
typedef char ChildEventSize[sizeof(struct ChildEvent)==28?1:-1];
typedef char WorkSize[sizeof(struct SequenceWork)==20?1:-1];
extern TaskNode *CreateDefinitionEffectTask(void *,const void *,u8,u8,const void *,TaskNode *);
extern void FinishDefinitionSequence(void);
extern TaskNode *PollDefinitionEffectTask(TaskNode *);
extern u32 CountDefinitionTargets(void *,u16);
extern u32 PollDefinitionTaskArray(TaskNode **,u16);
extern void *GetDefinitionTargetRecord(void *,u8);
extern TaskNode *CreateDefinitionTask(const void *,u16,const void *,TaskNode *);
extern const u8 gOpeningSequence[],gChildEntry[];
/* Physical full-R0 views: each selected getter ends in LDRH R0 and returns
 * that zero-extended word; the caller performs full-word bit operations. */
extern u32 ReadDisplayLowMaskWord(u8);
extern u32 ReadDisplayHighMaskWord(u8);


s32 AdvanceAuthoredMaskedTargetSequence(TaskNode *,struct SequenceEvent *,struct SequenceWork *) __asm__("OriginalActionCallback_000E6590");
static inline u32 IsTaskActive(TaskNode *task)
{
 if(task) return 1;
 return 0;
}

s32 AdvanceAuthoredMaskedTargetSequence(TaskNode *parent,struct SequenceEvent *event,struct SequenceWork *work)
{
 struct ChildEvent child;

 switch(event->phase) {
 case 0: {
  u8 count;

  work->variant=event->variant;
  work->actor=event->actor;
  count=6;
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
  if(work->count==0) {event->phase=2;break;}
  work->delay=1;
  SHADOW.winin_lo=63&~ReadDisplayLowMaskWord(3);
  SHADOW.winin_hi=63&~(ReadDisplayLowMaskWord(2)|ReadDisplayLowMaskWord(3));
  SHADOW.winout_lo=63&~ReadDisplayLowMaskWord(2);
  ++event->phase;
  break;
 case 257: {
  u32 slot;

  PollDefinitionTaskArray(work->children,2);
  if(--work->delay!=0) break;
  slot=IsTaskActive(work->children[0]);
  child.record=GetDefinitionTargetRecord(work->actor,work->ordinal);
  child.ordinal=work->ordinal;
  work->children[slot]=CreateDefinitionTask(gChildEntry,64,&child,parent);
  work->delay=68;
  work->ordinal++;
  if(work->ordinal==work->count) ++event->phase;
  break;
 }
 case 258:
  if((u8)PollDefinitionTaskArray(work->children,2)==0) break;
  SHADOW.display&=~ReadDisplayHighMaskWord(2);
  SHADOW.display&=~ReadDisplayHighMaskWord(3);
  SHADOW.display&=0x9fff;
  event->phase=2;
  break;
 }
 return 0;
}
