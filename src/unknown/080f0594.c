typedef unsigned char u8;typedef unsigned short u16;typedef signed short s16;typedef unsigned int u32;typedef signed int s32;typedef struct TaskNode TaskNode;
struct SequenceEvent {u16 phase,unknown02;void *owner;u8 unknown08[12];s16 definition;u16 variant;u8 unknown18[4];};
struct ChildEvent {u32 unknown00;void *record;u8 unknown08[12];u16 ordinal;u8 unknown16[6];};
struct SequenceWork {u8 count,ordinal,delay,variant;TaskNode *children[2],*opening;void *owner;};
extern TaskNode * CreateDefinitionEffectTask(void *,const void *,u8,u32,const void *,TaskNode *);
extern void FinishDefinitionSequence(void);
extern TaskNode * PollDefinitionEffectTask(TaskNode *);
extern u32 CountDefinitionTargets(void *,u16);
extern u32 PollDefinitionTaskArray(TaskNode **,u16);
extern void * GetDefinitionTargetRecord(void *,u32);
extern TaskNode * CreateDefinitionTask(const void *,u16,const void *,TaskNode *);
extern const u8 gOpeningSequence[],gChildEntry[];

typedef char WorkSize[sizeof(struct SequenceWork)==20?1:-1];
typedef char ChildSize[sizeof(struct ChildEvent)==28?1:-1];
s32 AdvanceAuthoredPairedTargetSequence(TaskNode *,struct SequenceEvent *,struct SequenceWork *) __asm__("OriginalActionCallback_000F0594");
static inline u32 IsTaskActive(TaskNode *task)
{
 if(task) return 1;
 return 0;
}

s32 AdvanceAuthoredPairedTargetSequence(TaskNode *parent,struct SequenceEvent *event,struct SequenceWork *work)
{
 struct ChildEvent child;

 switch(event->phase) {
 case 0: {
  u8 count;

  work->variant=event->variant;
  work->owner=event->owner;
  count=3;
  if(work->variant!=0) count=0;
  work->opening=CreateDefinitionEffectTask(work->owner,gOpeningSequence,count,1,0,parent);
  break;
 }
 case 1:
  FinishDefinitionSequence();
  break;
 case 256:
  work->opening=PollDefinitionEffectTask(work->opening);
  if(work->opening!=0) break;
  work->count=CountDefinitionTargets(work->owner,0);
  if(work->count==0) event->phase=2;
  else {
   work->delay=1;
   ++event->phase;
  }
  break;
 case 257: {
  u32 slot;

  PollDefinitionTaskArray(work->children,2);
  if(--work->delay!=0) break;
  slot=IsTaskActive(work->children[0]);
  child.ordinal=work->ordinal;
  child.record=GetDefinitionTargetRecord(work->owner,work->ordinal);
  work->children[slot]=CreateDefinitionTask(gChildEntry,44,&child,parent);
  work->delay=40;
  work->ordinal++;
  if(work->ordinal==work->count) ++event->phase;
  break;
 }
 case 258:
  if((u8)PollDefinitionTaskArray(work->children,2)!=0) event->phase=2;
  break;
 }
 return 0;
}
