
#include "abi/upstream/shubshub/control_flags.h"
#define SHADOW gDisplayRegisters
typedef struct TaskNode TaskNode;
typedef void (*TaskCallback)(TaskNode *,u16 *,void *);
struct OffsetQueueEvent {u16 phase,unknown02;void *actor;u8 unknown08[12];s16 definition_id;u16 variant;u8 unknown18[4];};
struct SequenceRamp {u16 value;s16 remaining,error;u16 step,period,magnitude;};
struct OffsetQueueWork {
 u8 variant,count,cursor_or_delay,repeat_delay;
 TaskNode *children[5];
 void *resource;TaskNode *auxiliary,*palettes[2],*opening;void *actor;
 TaskNode *objects[2];struct SequenceRamp ramp;TaskNode *sequence;
};
struct TargetOffsetEvent {u32 unknown00;void *target;u8 unknown08[12];u16 ordinal,unknown16,unknown18,unknown1a;};
struct OffsetPair {u8 first,second;} __attribute__((packed));
struct OffsetTable {u16 count;struct OffsetPair entries[1];} __attribute__((packed));
struct ObjectFieldPair {volatile u8 low,high;} __attribute__((packed));
typedef char ObjectPairSize[sizeof(struct ObjectFieldPair)==2?1:-1];
typedef char WorkSize[sizeof(struct OffsetQueueWork)==72?1:-1];
typedef char EventSize[sizeof(struct OffsetQueueEvent)==28?1:-1];
typedef char ChildSize[sizeof(struct TargetOffsetEvent)==28?1:-1];
extern const u8 gOpening[],gResource[],gCoordinateResource[],gAuxiliary[],gPaletteA[],gPaletteB[],gStage[];
extern struct OffsetTable gOffsetsA,gOffsetsB;
extern TaskNode *CreateDefinitionEffectTask(void *,const void *,u8,u8,const s16 *,TaskNode *);
extern void CleanupDefinitionInputs(void);
extern TaskNode *PollDefinitionEffect(TaskNode *);
extern u32 QueryDefinitionTargets(void *,u16,u16,TaskNode *);
extern void ConfigureResourceCoordinates(u8,u8,u16,s16,s16);
extern void *CreateResource(u8,const void *,u16,u8);
extern u16 GetBackgroundDisplayBit(u8);
extern void LoadCoordinateResource(const void *,u8,u8,s32,s32,u32);
extern TaskNode *CreateAuxiliary(const void *,TaskNode *);
extern TaskNode *CreatePaletteSequence(const void *,TaskNode *);
extern TaskNode *CreateDefinitionObject(u8,u8,u8,TaskNode *);
extern u32 GetFirstBlendTargetBit(u8);
extern struct ObjectFieldPair *GetDefinitionObjectData(TaskNode *);
extern void UpdateDefinitionObject(TaskNode *);
extern TaskNode *CreateSequenceStage(const void *,u8,u16,u16,TaskNode *);
extern void InitializeRamp(struct SequenceRamp *,u16,u16,u16);
extern void AdvanceRamp(struct SequenceRamp *);
extern void UpdateCoordinateResource(const void *,u8,s32,s32);
extern u32 QueryDefinitionTargetAvailability(void *,u16);
extern u32 PollDefinitionTaskArray(TaskNode **,u16);
extern void *GetDefinitionTarget(void *,u8);
extern TaskNode *CreateTask(TaskCallback,u16,const void *,TaskNode *);
extern void RunAuthoredTargetOffsetChild(TaskNode *,u16 *,void *);
extern TaskNode *PollAuxiliary(TaskNode *);
extern void *PollResource(void *,u8);
extern u32 PollPaletteArray(TaskNode **,u32);
extern TaskNode *PollDefinitionObject(TaskNode *);
s32 AdvanceAuthoredTargetOffsetQueue(TaskNode *,struct OffsetQueueEvent *,struct OffsetQueueWork *) __asm__("OriginalActionCallback_00119D74");
s32 AdvanceAuthoredTargetOffsetQueue(TaskNode *parent,struct OffsetQueueEvent *event,struct OffsetQueueWork *work)
{
 switch(event->phase) {
 case 0: {
  u8 count;

  work->variant=event->variant;
  work->actor=event->actor;
  count=5;
  if(work->variant!=0) count=0;
  work->opening=CreateDefinitionEffectTask(work->actor,gOpening,count,1,0,parent);
  break;
 }
 case 1:
  CleanupDefinitionInputs();
  break;
 case 256: {
  struct ObjectFieldPair *data;
  const struct OffsetTable *table;
  TaskNode **objects;
  u16 index;
  u32 margin,first_line;

  work->opening=PollDefinitionEffect(work->opening);
  if(work->opening!=0) break;
  if(work->variant!=0) {
   work->repeat_delay=1;
   work->count=QueryDefinitionTargets(work->actor,0,60,parent);
   if(work->count==0) event->phase=259;
   else event->phase=258;
   break;
  }
  ConfigureResourceCoordinates(0,2,0,120,32);
  work->resource=CreateResource(0,gResource,1002,7);
  SHADOW.display|=GetBackgroundDisplayBit(2);
  LoadCoordinateResource(gCoordinateResource,1,3,0,32,0);
  work->auxiliary=CreateAuxiliary(gAuxiliary,parent);
  work->palettes[0]=CreatePaletteSequence(gPaletteA,parent);
  work->palettes[1]=CreatePaletteSequence(gPaletteB,parent);
  objects=work->objects;
  objects[0]=CreateDefinitionObject(1,0,0,parent);
  objects[1]=CreateDefinitionObject(0,0,0,parent);
  SHADOW.win0h_hi=0;
  SHADOW.win0h_lo=0;
  SHADOW.win0v_hi=0;
  SHADOW.win0v_lo=160;
  SHADOW.win1h_hi=0;
  SHADOW.win1h_lo=0;
  SHADOW.win1v_hi=0;
  SHADOW.win1v_lo=160;
  SHADOW.winin_lo=63&~GetFirstBlendTargetBit(2);
  SHADOW.winin_hi=63&~GetFirstBlendTargetBit(2);
  SHADOW.winout_lo=63&~GetFirstBlendTargetBit(3);
  SHADOW.display|=0x6000;
  table=&gOffsetsA;
  data=GetDefinitionObjectData(objects[0]);
  margin=88; /* narrowed inside the loop, like first_line below */
  for(index=0;index<table->count;index++) {
   s16 offset=margin;
   u32 line=index+32;

   data[line].high=table->entries[index].first+offset;
   data[line].low=table->entries[index].second+offset;
  }
  table=&gOffsetsB;
  data=GetDefinitionObjectData(objects[1]);
  first_line=32;
  for(index=0;index<table->count;index++) {
   s16 first=first_line;
   u32 line=index+first;

   data[line].high=table->entries[index].first+120;
   data[line].low=table->entries[index].second+120;
  }
  UpdateDefinitionObject(objects[0]);
  UpdateDefinitionObject(objects[1]);
  work->sequence=CreateSequenceStage(gStage,1,4,0,parent);
  InitializeRamp(&work->ramp,0,30,90);
  work->cursor_or_delay=60;
  ++event->phase;
  break;
 }
 case 257:
  AdvanceRamp(&work->ramp);
  UpdateCoordinateResource(gCoordinateResource,3,(s16)(0-work->ramp.value),32);
  if(--work->cursor_or_delay!=0) break;
  work->count=QueryDefinitionTargetAvailability(work->actor,0);
  if(work->count==0) {event->phase=259;break;}
  work->repeat_delay=1;
  ++event->phase;
  break;
 case 258: {
  struct TargetOffsetEvent data;

  AdvanceRamp(&work->ramp);
  UpdateCoordinateResource(gCoordinateResource,3,(s16)(0-work->ramp.value),32);
  PollDefinitionTaskArray(work->children,5);
  if(--work->repeat_delay!=0) break;
  data.ordinal=work->cursor_or_delay;
  data.target=GetDefinitionTarget(work->actor,work->cursor_or_delay);
  work->children[work->cursor_or_delay]=CreateTask(RunAuthoredTargetOffsetChild,32,&data,parent);
  work->repeat_delay=40;
  ++work->cursor_or_delay;
  if(work->cursor_or_delay==work->count) ++event->phase;
  break;
 }
 case 259:
  AdvanceRamp(&work->ramp);
  UpdateCoordinateResource(gCoordinateResource,3,(s16)(0-work->ramp.value),32);
  work->auxiliary=PollAuxiliary(work->auxiliary);
  if(work->auxiliary!=0) break;
  work->resource=PollResource(work->resource,0);
  if(work->resource!=0) break;
  if((u8)PollPaletteArray(work->palettes,2)==0) break;
  SHADOW.display&=~GetBackgroundDisplayBit(2);
  SHADOW.display&=~GetBackgroundDisplayBit(3);
  SHADOW.display&=0x9fff;
  work->objects[0]=PollDefinitionObject(work->objects[0]);
  if(work->objects[0]!=0) break;
  work->objects[1]=PollDefinitionObject(work->objects[1]);
  if(work->objects[1]!=0) break;
  if((u8)PollDefinitionTaskArray(work->children,5)==0) break;
  event->phase=2;
  break;
 }
 return 0;
}
