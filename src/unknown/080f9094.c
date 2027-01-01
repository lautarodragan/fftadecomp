typedef unsigned char u8;typedef unsigned short u16;typedef signed short s16;typedef unsigned int u32;
typedef struct {u16 phase,pad;void *record;u8 pad8[12];u16 mode;} Event;
typedef struct {u8 mode,pad;s16 x,y;u16 pad6;void *record,*result;u32 output;void *child,*other;} Work;
extern void *Position(void*,s16*,s16*,int) __asm__("Position");
extern u32 Predicate(void*) __asm__("Predicate");
extern void *CreateChild(int,int,int,int,int,u32*,const void*,void*) __asm__("CreateChild");
extern void *CreateOther(void*,const void*,int,int,u32,void*,int) __asm__("CreateOther");
extern void *PollChild(void*) __asm__("PollChild");
extern void *PollOther(void*) __asm__("PollOther");
extern const u8 data_0839C410[];
extern const u8 data_0839C428[];

u32 RemainingBand43_000F9094(void *parent,Event *event,Work *work)
{
 switch(event->phase) {
 case 0:
  work->mode=event->mode;
  work->record=event->record;
  work->result=Position(work->record,&work->x,&work->y,0);
  break;
 case 1:
  break;
 case 256: {
  u32 flags;

  if((u8)Predicate(work->record))
   work->child=CreateChild(work->x,work->y,0,1,1,&work->output,data_0839C410,parent);
  flags=(work->mode&1)?4:2;
  work->other=CreateOther(work->record,data_0839C428,12,0,flags|8,parent,0);
  flags=(work->mode&1)?4:2; /* recomputed by the original, never used */
  ++event->phase;
  break;
 }
 case 257:
  work->child=PollChild(work->child);
  if(work->child) break;
  work->other=PollOther(work->other);
  if(work->other) break;
  event->phase=2;
  break;
 }
 return 0;
}
