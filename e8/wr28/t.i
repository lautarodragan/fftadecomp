typedef unsigned char u8;typedef signed char s8;typedef unsigned short u16;typedef signed short s16;typedef unsigned int u32;typedef signed int s32; enum { DURATION_BIAS_SHIFTED = 0x0c000000u };
typedef struct {u16 x,y,z;} Point;
typedef struct {u16 x,y,z;} __attribute__((aligned(4))) Point4;
typedef struct {u16 x,y,z, preserved;} StackPoint;
typedef union {StackPoint point; struct {u32 xy, z_and_padding;} words;} FirstPoint;
typedef struct {u16 c[3];} IndexedPoint;
typedef union {u8 bytes[12];u16 value;} Tween;
typedef struct {u16 x,z;} Offset;
typedef struct {u32 words[3];} OffsetCopyPrefix;typedef union {Offset values[4];struct {OffsetCopyPrefix first;u32 tail;} copy;} OffsetTable;
typedef struct {u16 phase,pad;void *record;u8 *shared;u8 reserved[8];u16 mode;} Event;
typedef struct {u8 reserved0[4];u16 counter;u8 mode,signal;u8 *shared;s8 orientation;u8 timing,pad14[2];void *main,*children[4];u8 bufferA[120],bufferB[120],bufferC[120],bufferD[120];u8 flag,bindings[4],pad521[3];Point source,target;void *motionA,*motionB,*actor,*intro,*record,*signalTask,*effect;Tween a,b,c;} Work;
extern const OffsetTable Offsets;
extern u8 InitialBindings[];
extern u8 ReturnBindings[];
extern void *Intro(void*,const void*,int,int,int,void*);
extern void *PollIntro(void*);
extern void *Nested(void*);
extern void Source(void*,u16*,u16*,u16*);
extern void Destination(void*,u16*,u16*,u16*);
extern u32 Orientation(void*);
extern void *CreateModels(u32,const Point*,void**);
extern u32 Root(u32);
extern s32 Divide(s32,s32);
extern void *Motion(void**,const void*,const void*,int,int,void*,void*,void*,int,void*);
extern u32 Started(void*);
extern void Attach(void*,void**,int);
extern void ActorMode(void*,int);
extern void Stop(void*);
extern void Visible(void*,int);
extern void *Aux(const void*,int,int,int,void*);
extern void UpdateModels(Work*);
extern u32 Complete(void*);
extern void Flag(void*,int);
extern void *Tick(void*);
extern void *Begin(void*,void**,u32,int,u8*,const void*,int,u32,void*);
extern void InitTween(Tween*,int,int,int);
extern void Step(Tween*);
extern u32 Done(Tween*);
extern void ReadPosition(void*,s16*,s16*,s16*);
extern void Position(void*,int,int,int);
extern void Transform(void*,int,int,int);
extern void Active(void*,int);
extern void *RecordPart(void*,int);
extern void UpdateRecord(void*,int);
extern u32 RecordMode(void*,int);
extern void Destroy(void*);
extern void DestroyChildren(void**,int);
extern const u8 data_0839EF98[];
extern const u8 data_0839EFB4[];
extern const u8 data_0839EFB0[];
u32 RemainingBand43_001023E8(void *node,Event *event,Work *work)
{
 switch(event->phase){
 case 0:
 work->record=event->record;work->shared=event->shared;work->mode=event->mode;
 work->intro=Intro(work->record,data_0839EF98,2,7,0,node);work->actor=Nested(work->record);
 Source(work->actor,&work->source.x,&work->source.y,&work->source.z);work->orientation=Orientation(work->actor);
 Destination(work->record,&work->target.x,&work->target.y,&work->target.z);*work->shared=0;break;
 case 256:{void *intro=PollIntro(work->intro);work->intro=intro;
 if(!intro){Point4 first,last;Point from;OffsetTable offsets;u32 i;s16 dx,dy,dz;u32 flat,dist;u8 duration;const Point *source,*target;u32 timing;void *buffer_c,*buffer_d;
 work->main=CreateModels(work->mode,&work->source,work->children);work->flag=0;
 for(i=0;i<4;i=(u8)(i+1))work->bindings[i]=-InitialBindings[i];
 source=&work->source;target=&work->target;
 dx=target->x-source->x;dy=target->y-source->y;dz=target->z-source->z;
 flat=(u16)Root((dx*dx+dz*dz)<<8)>>4;
 dist=(u16)Root((flat*flat+dy*dy)<<8)>>4;
 duration=Divide(dist,5);duration+=12;
 if(duration<=2)duration=3;if(duration>59)duration=59;work->timing=duration;
 first.x=source->x;first.y=source->y+56;first.z=source->z;
 work->motionA=Motion(&work->main,&first,&first,64,48,0,work->bufferA,0,1,node);
 timing=work->timing;{u8 orientation=work->orientation;Point *p=&from;buffer_c=work->bufferC;buffer_d=work->bufferD;offsets.copy.first=Offsets.copy.first;offsets.copy.tail=Offsets.copy.tail;
 p->x=offsets.values[orientation].x+source->x;p->y=source->y+48;p->z=offsets.values[orientation].z+source->z;}
 last.x=target->x;last.y=target->y+24;last.z=target->z;
 work->motionB=Motion(&work->main,&from,&last,48,timing,work->bufferB,buffer_c,buffer_d,0,node);++event->phase;
 }break;}
 case 257:if((u8)Started(work->motionA)&&(u8)Started(work->motionB)){u8 i;for(i=0;i<4;++i)Attach(work->motionA,&work->children[i],InitialBindings[i]);ActorMode(work->actor,140);work->counter=16;++event->phase;}break;
 case 258:if(!--work->counter){Stop(work->motionA);Visible(work->main,1);work->effect=Aux(data_0839EFB4,2,4,0,node);++event->phase;}break;
 case 259:UpdateModels(work);if((u8)Complete(work->motionA)){Flag(work->main,1);++event->phase;}break;
 case 260:{void *motion;UpdateModels(work);motion=Tick(work->motionA);work->motionA=motion;
 if(!motion){work->signalTask=Begin(work->record,0,152,1,&work->signal,data_0839EFB0,0,(u32)motion,node);
 InitTween(&work->a,0,16,12);InitTween(&work->b,(s16)(work->source.y+56),(s16)(work->source.y+44),12);InitTween(&work->c,0,16,12);++event->phase;}break;}
 case 261:{s16 x,y,z;u8 angle;
 Step(&work->a);Step(&work->b);Step(&work->c);ReadPosition(work->main,&x,&y,&z);
 switch(work->orientation){case 0:z=work->source.z-work->a.value;break;case 1:{
 const u16 *source_component=&work->source.x;
 u32 active_value;
 active_value=work->a.value;
 x=active_value+*source_component;
 break;}case 2:{
 const u16 *source_component=&work->source.z;
 u32 active_value;
 active_value=work->a.value;
 z=active_value+*source_component;
 break;}case 3:x=work->source.x-work->a.value;break;}
 y=work->b.value;Position(work->main,x,y,z);angle=work->c.bytes[0];if(work->orientation<=1){u32 in=angle;u32 out;out=~in; out+=1;angle=(u8)out;}Transform(work->main,256,256,angle<<8);
 if((u8)Done(&work->a)){InitTween(&work->a,16,0,12);InitTween(&work->b,(s16)(work->source.y+44),(s16)(work->source.y+56),12);InitTween(&work->c,16,0,12);work->counter=12;++event->phase;}break;}
 case 262:
 if(!(u8)Done(&work->a)){s16 x,y,z;u8 angle;if(work->counter&&--work->counter)break;
 y=work->b.value;Step(&work->a);Step(&work->b);Step(&work->c);ReadPosition(work->main,&x,&y,&z);
 switch(work->orientation){case 0:z=work->source.z-work->a.value;break;case 1:{
 const u16 *source_component=&work->source.x;
 u32 active_value;
 active_value=work->a.value;
 x=active_value+*source_component;
 break;}case 2:{
 const u16 *source_component=&work->source.z;
 u32 active_value;
 active_value=work->a.value;
 z=active_value+*source_component;
 break;}case 3:x=work->source.x-work->a.value;break;}
 y=work->b.value;Position(work->main,x,y,z);angle=work->c.bytes[0];if(work->orientation<=1){u32 in=angle;u32 out;out=~in; out+=1;angle=(u8)out;}Transform(work->main,256,256,angle<<8);}
 if(work->signal){u8 i;for(i=0;i<4;++i)Attach(work->motionB,&work->children[i],ReturnBindings[i]);Flag(work->main,0);Active(work->main,0);Stop(work->motionB);UpdateRecord(RecordPart(work->record,0),0);++event->phase;}break;
 case 263:if((u8)Complete(work->motionB)){if(!(u8)RecordMode(work->record,0))*work->shared=2;else *work->shared=1;++event->phase;}break;
 case 264:{void *motion=Tick(work->motionB);work->motionB=motion;if(!motion){Destroy(work->main);work->main=motion;DestroyChildren(work->children,4);event->phase=2;}break;}
 }return 0;
}
