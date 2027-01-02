/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/080F123C.c
 * Original SHA-256: febb7bda39343e7182e3e6580aa665d599fe5500cc01d4204840cd04eb2f167c
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 * Local adaptation: hex dump removed from a comment.
 */
#include "abi/upstream/shubshub/control_flags.h"
struct Event { u16 state, unknown_2; void *value; };
struct Tween { u16 value; u16 unknown_2; u32 unknown_4, unknown_8; };
struct State { s16 x,y; u8 delay; u8 unknown_5[3]; void *unknown_8; void *window,*image,*text1,*text2; struct Tween a,b; void *sprite1,*sprite2,*value,*effect; };
extern struct { u8 unknown_0[0xc2]; u16 field_c2; } data_03003860;
extern u8 data_0839A4F4[],data_088F46CC[],data_0894D7E4[],data_0894B268[],data_08948684[],data_0839A55C[];
extern void *func_080D6098(int,int,int,int,int,void *,void *,void *);
extern void func_080D7220(void *,int,int,int,int,int);
extern void *func_080D3E9C(void *,void *);
extern void func_080D3F84(void *,int,int);
extern void *func_080D4704(void *,void *);
extern int func_080035D0(int);
extern int func_080035A8(int);
extern void func_080E0608(struct Tween *,int,int,int);
extern void func_080E064C(struct Tween *);
extern u8 func_080E0690(struct Tween *);
extern void *func_080DAB84(int,int,int,void *);
extern void func_080D9BA8(void *,int);
extern void *func_080DFD8C(void *,int,int,int,void *);
extern void func_080DAC40(void *,int,int,int);
extern void *func_080D9B64(void *);
extern void *func_080D6134(void *);
extern void *func_080D3F08(void *);
extern void *func_080D4774(void *);
int func_080F123C(void *owner,struct Event *event,struct State *s)
{
 switch(event->state) {
 case 0:
 s->value=event->value;
 data_03003860.field_c2=0x7fff;
 s->x=104; s->y=32;
 break;
 case 0x100:
 s->window=func_080D6098(s->x,s->y,0,1,1,&s->unknown_8,data_0839A4F4,owner);
 func_080D7220(data_088F46CC,1,3,0,0,0);
 s->image=func_080D3E9C(data_0894D7E4,owner);
 func_080D3F84(s->image,8,255);
 s->text1=func_080D4704(data_0894B268,owner);
 s->text2=func_080D4704(data_08948684,owner);
 g_control_flags_03000940.winin_lo=0x3f & ~func_080035D0(3);
 g_control_flags_03000940.winin_hi=0x3f;
 g_control_flags_03000940.winout_lo=0x3f & ~func_080035D0(3);
 g_control_flags_03000940.win0h_hi=0;
 g_control_flags_03000940.win0h_lo=0;
 g_control_flags_03000940.win0v_hi=0;
 g_control_flags_03000940.win0v_lo=255;
 g_control_flags_03000940.win1h_hi=0;
 g_control_flags_03000940.win1h_lo=0;
 g_control_flags_03000940.win1v_hi=0;
 g_control_flags_03000940.win1v_lo=255;
 g_control_flags_03000940.display |= 0x6000;
 func_080E0608(&s->a,0,64,60);
 func_080E0608(&s->b,0,64,54);
 s->delay=6;
 s->sprite1=func_080DAB84(1,0,0,owner);
 s->sprite2=func_080DAB84(0,0,0,owner);
 func_080D9BA8(s->sprite1,1);
 func_080D9BA8(s->sprite2,1);
 s->effect=func_080DFD8C(data_0839A55C,1,4,0,owner);
 event->state++;
 break;
 case 0x101:
 func_080E064C(&s->a);
 func_080DAC40(s->sprite1,s->x,s->y,s->a.value);
 if(s->delay) {s->delay--;break;}
 func_080E064C(&s->b);
 func_080DAC40(s->sprite2,s->x,s->y,s->b.value);
 if(func_080E0690(&s->a) && func_080E0690(&s->b)) {
 g_control_flags_03000940.bldcnt_lo=0;
 g_control_flags_03000940.display &= 0x9fff;
 g_control_flags_03000940.display &= ~func_080035A8(3);
 event->state++;
 }
 break;
 case 0x102:
 if((s->sprite1=func_080D9B64(s->sprite1)))break;
 if((s->sprite2=func_080D9B64(s->sprite2)))break;
 if((s->window=func_080D6134(s->window)))break;
 if((s->image=func_080D3F08(s->image)))break;
 if((s->text1=func_080D4774(s->text1)))break;
 if((s->text2=func_080D4774(s->text2)))break;
 event->state=2;
 break;
 }
 return 0;
}
