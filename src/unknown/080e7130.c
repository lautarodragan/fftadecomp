#include "ffta/unsigned_types.h"
typedef signed short s16;
typedef struct Task Task;
typedef struct {u16 state,unused2;void *record;u8 unused8[12];u16 mode;} Event;
typedef struct {u8 mode,unused1;s16 x,y,z;void *record,*actor,*first,*second;Task *optional,*effect,*script;} Work;
extern const u8 ModelDefinition[],EffectSequences[][20],ScriptSequence[];
extern void *project(void *,s16 *,s16 *,s16 *);
extern void *model(const void *,unsigned,int,int,int,unsigned,unsigned);
extern void SetSpriteOrder(void *,int);
extern unsigned record_flag(void *,unsigned);
extern int record_value(void *);
extern Task *optional(void *,unsigned,Task *);
extern Task *create(void *,const void *,u8,u16,u32,Task *,u16);
extern Task *script(const void *,unsigned,unsigned,unsigned,Task *);
extern unsigned finish_models(void **,u16);
extern Task *poll(Task *);
u32 RemainingBand43_000E7130(Task *task,Event *event,Work *work)
{
 switch(event->state) {
 case 0:
  work->record=event->record;
  work->mode=event->mode;
  work->actor=project(work->record,&work->x,&work->y,&work->z);
  break;
 case 256: {
  u32 selected;
  u32 flags;
  u32 script_flags;
  u32 mirrored;
  u32 script_mirrored;

  work->first=model(ModelDefinition,4,work->x,work->y,work->z,0x34d,7);
  work->second=model(ModelDefinition,5,work->x,work->y,work->z,0x34d,7);
  SetSpriteOrder(work->first,-1);
  SetSpriteOrder(work->second,1);
  selected=0;
  if((u8)record_flag(work->record,0)) {
   work->optional=optional(work->actor,20,task);
   selected=1;
  } else if((s16)record_value(work->record)>0) {
   selected=2;
  }
  mirrored=work->mode&1;
  flags=2;
  if(mirrored) flags=4;
  work->effect=create(work->record,EffectSequences[selected],12,0,flags,task,30);
  script_mirrored=work->mode&1;
  script_flags=8;
  if(script_mirrored) script_flags=16;
  work->script=script(ScriptSequence,1,script_flags|4,0,task);
  event->state++;
  break;
 }
 case 257:
  if((u8)finish_models(&work->first,2)) event->state++;
  break;
 case 258:
  work->optional=poll(work->optional);
  if(work->optional==0) {
   work->effect=poll(work->effect);
   if(work->effect==0) event->state=2;
  }
  break;
 }
 return 0;
}
