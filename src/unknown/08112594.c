#include "abi/upstream/shubshub/control_flags.h"
#define SHADOW g_control_flags_03000940
#define ADDRESS_083A33D4 0x083A33D4
#define ADDRESS_08504D8C 0x08504D8C

typedef struct {u16 value,opaque[5];} Curve;
typedef struct {u16 phase,pad[9],x,y;} Event;
typedef struct {u16 counter,pad[2],x,y,pad10;void *object;Curve scroll,jitter;void *aux;} SequenceWork;
extern void InitCurve(Curve *,s32,s32,u32) __asm__("InitCurve");
extern void TickCurve(Curve *) __asm__("TickCurve");
extern u32 CurveDone(Curve *) __asm__("CurveDone");
extern void SetupLayer(u32,u32,u32,s32,s32,void *,void *) __asm__("SetupLayer");
extern u16 LayerMask(u32) __asm__("LayerMask");
extern void SetLayerY(s32,u32) __asm__("SetLayerY");
extern void *CreateAux(const void *,u32,u32,u32,void *) __asm__("CreateAux");
extern void *CreateObject(const void *,u32,s32,s32,u32,u32,u32,u32) __asm__("CreateObject");
extern void SetPosition(void *,s32,s32,u32) __asm__("SetPosition");
extern void DestroyObject(void *) __asm__("DestroyObject");
u32 RemainingBand43_00112594(void *parent,Event *event,SequenceWork *work)
{
    switch(event->phase) {
    case 0:
        work->x=event->x;
        work->y=event->y;
        InitCurve(&work->scroll,224,106,60);
        SetupLayer(1,2,1,(s16)(work->x-120),(s16)(work->y-work->scroll.value),(void *)0x06008000,(void *)0x06007000);
        SHADOW.display|=LayerMask(1);
        work->aux=CreateAux((const void *)ADDRESS_083A33D4,1,4,0,parent);
        work->counter=52;
        break;
    case 1:
        break;
    case 256:
        if(!(u8)CurveDone(&work->scroll)) {
            TickCurve(&work->scroll);
            SetLayerY((s16)(work->y-work->scroll.value),1);
        }
        if(--work->counter==0) {
            InitCurve(&work->jitter,12,104,8);
            work->object=CreateObject((const void *)ADDRESS_08504D8C,3,120,(s16)work->jitter.value,779,8,0,0);
            ++event->phase;
        }
        break;
    case 257: {
        u32 bothDone=1;

        if(!(u8)CurveDone(&work->scroll)) {
            TickCurve(&work->scroll);
            SetLayerY((s16)(work->y-work->scroll.value),1);
            bothDone=0;
        }
        if(!(u8)CurveDone(&work->jitter)) {
            u32 phase;
            s16 x,y;

            TickCurve(&work->jitter);
            phase=work->counter&3;
            x=120;
            y=work->jitter.value;
            if(phase==1) y+=2;
            else if(phase==3) y-=2;
            ++work->counter;
            SetPosition(work->object,x,y,0);
            bothDone=0;
        }
        if(bothDone) {
            DestroyObject(work->object);
            work->object=0;
            event->phase=2;
        }
        break;
    }
    }
    return 0;
}
