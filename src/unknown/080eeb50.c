#include "abi/upstream/shubshub/control_flags.h"
#define SHADOW g_control_flags_03000940

typedef struct TaskNode TaskNode;
struct SequenceEvent {u16 phase,unknown02;void *owner;u8 unknown08[12];s16 definition;u16 variant;u8 unknown18[4];};
struct SequenceWork {u16 timer;u8 variant,unknown03;s16 x,y;void *projection;TaskNode *auxiliary,*palette,*first_object,*second_object,*opening;void *owner;TaskNode *motion,*stage;};
extern TaskNode * CreateDefinitionEffectTask(void *,const void *,u32,u32,const void *,TaskNode *);
extern void FinishDefinitionSequence(void);
extern TaskNode * PollDefinitionEffectTask(TaskNode *);
extern void * GetDefinitionTargetRecord(void *,u32);
extern u32 CheckDefinitionOwnerReadiness(void *,u16);
extern void * ProjectActorWithDefaultTransition(void *,u16 *,u16 *,u16 *);
extern u32 ReadProjectedRecordFlag15(const void *);
extern TaskNode * CreateDefinitionMotionTask(void *,const void *,u8,u16,u16,TaskNode *,u16);
extern void ConfigureDefinitionRecordResource(const void *,u8,u8,s32,u16,u32);
extern TaskNode * CreateDefinitionAuxiliaryTask(const void *,TaskNode *);
extern TaskNode * CreateDefinitionPaletteTask(const void *,TaskNode *);
extern TaskNode * CreateDefinitionObjectTask(u8,u8,u8,TaskNode *);
extern void SetDefinitionObjectTaskPosition(TaskNode *,s16,s16,u16);
extern u32 ReadDisplayLowMaskWord(u8);
extern TaskNode * CreateDefinitionOverlayTask(u8,u16,u8,u8,const void *,TaskNode *);
extern TaskNode * CreateDefinitionStageTask(const void *,u8,u16,u8,TaskNode *);
extern TaskNode * PollDefinitionPalette(TaskNode *);
extern TaskNode * PollDefinitionAuxiliary(TaskNode *);
extern u32 ReadDisplayHighMaskWord(u8);
extern TaskNode * PollAndReleaseDefinitionMotion(TaskNode *);
extern TaskNode * PollDefinitionObjectTask(TaskNode *);
extern const u8 gOpeningSequence[],gMotionRow[],gResourceRecord[],gAuxiliarySequence[],gPaletteSequence[],gObjectSequence[],gStageSequence[];

typedef char WorkSize[sizeof(struct SequenceWork)==44?1:-1];
s32 AdvanceAuthoredOwnerCoordinateWindowSequence(TaskNode *,struct SequenceEvent *,struct SequenceWork *) __asm__("OriginalActionCallback_000EEB50");
s32 AdvanceAuthoredOwnerCoordinateWindowSequence(TaskNode *parent,struct SequenceEvent *event,struct SequenceWork *work)
{
 switch(event->phase) {
 case 0: {
  u32 count;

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
 case 256: {
  void *record;

  work->opening=PollDefinitionEffectTask(work->opening);
  if(work->opening!=0) break;
  if((u8)CheckDefinitionOwnerReadiness(work->owner,0)==0) {event->phase=2;break;}
  record=GetDefinitionTargetRecord(work->owner,0);
  work->projection=ProjectActorWithDefaultTransition(record,(u16 *)&work->x,(u16 *)&work->y,0);
  if((u8)ReadProjectedRecordFlag15(work->projection)!=0) work->y-=8;
  work->motion=CreateDefinitionMotionTask(record,gMotionRow,12,60,10,parent,60);
  ConfigureDefinitionRecordResource(gResourceRecord,0,2,work->x,160,0);
  work->auxiliary=CreateDefinitionAuxiliaryTask(gAuxiliarySequence,parent);
  work->palette=CreateDefinitionPaletteTask(gPaletteSequence,parent);
  work->first_object=CreateDefinitionObjectTask(0,0,0,parent);
  SetDefinitionObjectTaskPosition(work->first_object,work->x,work->y,32);
  SHADOW.winin_lo=63;
  SHADOW.winout_lo=63&~ReadDisplayLowMaskWord(2);
  SHADOW.win0h_hi=0;
  SHADOW.win0h_lo=0;
  SHADOW.win0v_hi=0;
  SHADOW.win0v_lo=255;
  SHADOW.display|=0x2000;
  work->second_object=CreateDefinitionOverlayTask(2,0,1,1,gObjectSequence,parent);
  work->stage=CreateDefinitionStageTask(gStageSequence,1,4,0,parent);
  work->timer=72;
  ++event->phase;
  break;
 }
 case 257:
  if(--work->timer==0) ++event->phase;
  break;
 case 258:
  work->palette=PollDefinitionPalette(work->palette);
  if(work->palette!=0) break;
  work->auxiliary=PollDefinitionAuxiliary(work->auxiliary);
  if(work->auxiliary!=0) break;
  SHADOW.display&=~ReadDisplayHighMaskWord(2);
  SHADOW.display&=0xdfff;
  work->motion=PollAndReleaseDefinitionMotion(work->motion);
  if(work->motion!=0) break;
  work->first_object=PollDefinitionObjectTask(work->first_object);
  if(work->first_object!=0) break;
  work->second_object=PollDefinitionObjectTask(work->second_object);
  if(work->second_object==0) event->phase=2;
  break;
 }
 return 0;
}
