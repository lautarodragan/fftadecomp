/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ee15e50544c499f1d3c7656af3908184ba3c83e1
 * Original file: src/0811D218.c
 * Original SHA-256: 4c975f1dbce043a0f7036f2e33cb75f5ce4f00de66ecc796211e7ac5c9f9d091
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 * Adaptation: include paths pinned under include/abi/upstream/shubshub/pin-ee15e505.
 * It replaces a local reconstruction that needed register asm pins or empty
 * asm barriers.
 * Local adaptation: hex dump removed from a comment.
 */
#include "abi/upstream/shubshub/pin-ee15e505/control_flags.h"
typedef struct { u16 state, unknown_2; void *object; } Event;
typedef struct { u16 value; u16 unknown_2[5]; } Transition;
typedef struct { u16 timer; s16 x,y; u8 ready,unknown_7; void *object,*resource,*effect; u32 auxiliary; Transition first,second; void *sprite1,*sprite2,*task,*other; } State;
extern u8 data_088F46CC[],data_0894D690[],data_083A6E24[],data_083A6E3C[];
extern void func_080DBDC8(void *,s16 *,s16 *);
extern void func_080DE10C(void *,int);
extern void *func_080DE4B0(void *,u8 *,int,int,int,int,int,void *);
extern void func_080D7220(void *,int,int,int,int,int);
extern void *func_080D3E9C(void *,void *);
extern void func_080D3F84(void *,int,int);
extern void *func_080D6098(int,int,int,int,int,u32 *,void *,void *);
extern void *func_080DFD8C(void *,int,int,int,void *);
extern unsigned func_080035D0(int);
extern unsigned func_080035A8(int);
extern void func_080E0608(Transition *,int,int,int);
extern void *func_080DAB84(int,int,int,void *);
extern void func_080D9BA8(void *, u8);
extern void func_080E064C(Transition *);
extern void func_080DADFC(void *);
extern void func_080DAC40(void *,int,int,int);
extern u8 func_080E0690(Transition *);
extern void *func_080D3F08(void *);
extern void *func_080D6134(void *);
extern void *func_080D9B64(void *);
extern void func_080D4020(void);
int func_0811D218(void *owner,Event *event,State *s)
{
 switch(event->state) {
 case 0:
 s->object=event->object;
 func_080DBDC8(s->object,&s->x,&s->y);
 s->y-=32;
 func_080DE10C(s->object,60);
 s->task=func_080DE4B0(s->object,&s->ready,3,2,0,0,0,owner);
 s->timer=20;
 break;
 case 256:
 if(!s->ready) break;
 if(s->timer && --s->timer) break;
 func_080D7220(data_088F46CC,1,3,0,0,0);
 s->resource=func_080D3E9C(data_0894D690,owner);
 func_080D3F84(s->resource,8,255);
 s->effect=func_080D6098(s->x,s->y,0,0,1,&s->auxiliary,data_083A6E24,owner);
 s->other=func_080DFD8C(data_083A6E3C,1,4,0,owner);
 g_control_flags_03000940.winin_lo=63 & ~func_080035D0(3);
 g_control_flags_03000940.winin_hi=63;
 g_control_flags_03000940.winout_lo=63 & ~func_080035D0(3);
 g_control_flags_03000940.win0h_hi=0;
 g_control_flags_03000940.win0h_lo=0;
 g_control_flags_03000940.win0v_hi=0;
 g_control_flags_03000940.win0v_lo=255;
 g_control_flags_03000940.win1h_hi=0;
 g_control_flags_03000940.win1h_lo=0;
 g_control_flags_03000940.win1v_hi=0;
 g_control_flags_03000940.win1v_lo=-1;
 g_control_flags_03000940.display|=0x6000;
 func_080E0608(&s->first,24,0,28);
 func_080E0608(&s->second,16,0,28);
 s->sprite1=func_080DAB84(1,0,0,owner);
 s->sprite2=func_080DAB84(0,0,0,owner);
 func_080D9BA8(s->sprite1,1);
 func_080D9BA8(s->sprite2,1);
 event->state++;
 break;
 case 257:
 func_080E064C(&s->first);
 func_080E064C(&s->second);
 func_080DADFC(s->sprite1);
 func_080DADFC(s->sprite2);
 func_080DAC40(s->sprite1,s->x,s->y,s->first.value);
 func_080DAC40(s->sprite2,s->x,s->y,s->second.value);
 if(func_080E0690(&s->first) && func_080E0690(&s->second)) {
 g_control_flags_03000940.display &= ~func_080035A8(3);
 g_control_flags_03000940.display &= 0x9fff;
 event->state++;
 }
 break;
 case 258:
 if((s->resource=func_080D3F08(s->resource))) break;
 if((s->effect=func_080D6134(s->effect))) break;
 if((s->sprite1=func_080D9B64(s->sprite1))) break;
 if((s->sprite2=func_080D9B64(s->sprite2))) break;
 func_080D4020();
 event->state=2;
 break;
 }
 return 0;
}
