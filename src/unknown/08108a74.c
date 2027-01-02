/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/08108A74.c
 * Original SHA-256: dd74daeb7515fb592c54d62eb69bc889581d6b94e64f4c6e0da4bc83b5fbd883
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 * Local adaptation: hex dump removed from a comment.
 */
#include "abi/upstream/shubshub/control_flags.h"
typedef struct { u16 state; u16 unknown_2; void *object; u32 unknown_8; u32 flags; u8 unknown_10[6]; u16 mode; } Event;
typedef struct { u16 timer; s16 x,y; u8 ready,unknown_7,flag,unknown_9,mode,unknown_b; void *actor,*position,*target; u8 unknown_18[12]; void *effect,*a,*b,*transition,*object,*opening,*closing; u16 movement[6]; void *sprite,*script; } State;
extern u8 data_083A1114[],data_083A115C[],data_083A11A4[],data_083A11B8[],data_083A11C0[],data_088F46CC[],data_0894C018[],data_0894D7E4[];
extern void *func_080E03F8(void*,void*,int,int,int,void*);
extern void func_080D38B4(void);
extern void *func_080E05DC(void*);
extern u8 func_080D3B54(void*);
extern void *func_080DD47C(void*);
extern void func_080DE10C(void*,int);
extern void *func_080DE4B0(void*,u8*,int,int,int,int,int,void*);
extern void *func_080DFD8C(void*,int,int,int,void*);
extern u8 func_080D8858(void*,int);
extern void *func_080DD4A4(void*,int);
extern void *func_080DD4C4(void*);
extern void func_080DBDC8(void*,s16*,s16*);
extern void *func_080DD748(void*,s16*,s16*,int);
extern void *func_080D6098(int,int,int,int,int,void*,void*,void*);
extern void func_080D7220(void*,int,int,int,int,int);
extern u32 func_080035D0(int);
extern void func_080E0608(void*,int,int,int);
extern void *func_080DAB84(int,int,int,void*);
extern void func_080D9BA8(void*,int);
extern void *func_080D3E9C(void*,void*);
extern void *func_080D4704(void*,void*);
extern void func_080E064C(void*);
extern void func_080DADFC(void*);
extern void func_080DAC40(void*,int,int,int);
extern u8 func_080E0690(void*);
extern u32 func_080035A8(int);
extern void *func_080D3F08(void*);
extern void *func_080D4774(void*);
extern void *func_080DCFE4(void*,void*,int,int,int,void*,int);
extern u8 func_080DD580(void*);
extern void *func_080D9B64(void*);
extern void *func_080D6134(void*);
extern void *func_080DBA5C(void*);
int func_08108A74(void *context, Event *event, State *s)
{
    void *actor;
    switch(event->state) {
    case 0: {
        int speed;
        s->mode=event->mode;
        s->object=event->object;
        speed=6;
        if(s->mode) speed=0;
        if(event->flags & 2) s->flag=1;
        s->transition=func_080E03F8(s->object,data_083A1114,speed,0,0,context);
        break;
    }
    case 1: func_080D38B4(); break;
    case 0x100: {
        int speed;
        s->transition=func_080E05DC(s->transition);
        if(s->transition) break;
        if(func_080D3B54(s->object)) { event->state=2; break; }
        speed=0x58;
        if(s->flag) speed=0x24;
        s->actor=func_080DD47C(s->object);
        func_080DE10C(s->actor,speed);
        if(!s->flag) s->opening=func_080DE4B0(s->actor,&s->ready,2,2,0,0,0,context);
        else s->timer=0;
        event->state++;
        break;
    }
    case 0x101:
        if(s->opening && !s->ready) break;
        if(s->timer && --s->timer) break;
        s->script=func_080DFD8C(data_083A11B8,1,4,0,context);
        event->state++;
        break;
    case 0x102:
        if(!func_080D8858(s->object,0)) { event->state=2; break; }
        s->target=func_080DD4A4(s->object,0);
        actor=func_080DD4C4(s->target);
        if(actor==s->actor) func_080DBDC8(actor,&s->x,&s->y);
        else s->position=func_080DD748(s->target,&s->x,&s->y,0);
        s->y-=4;
        s->effect=func_080D6098(s->x,s->y,0,1,3,s->unknown_18,data_083A115C,context);
        func_080D7220(data_088F46CC,0,2,0,0,0);
        g_control_flags_03000940.winin_lo=0x3f;
        g_control_flags_03000940.winout_lo=0x3f & ~func_080035D0(2);
        g_control_flags_03000940.win0h_hi=0;
        g_control_flags_03000940.win0h_lo=0;
        g_control_flags_03000940.win0v_hi=0;
        g_control_flags_03000940.win0v_lo=0xff;
        g_control_flags_03000940.display |= 0x2000;
        func_080E0608(s->movement,0x20,0,0x28);
        s->sprite=func_080DAB84(0,0,0,context);
        func_080D9BA8(s->sprite,1);
        s->a=func_080D3E9C(data_0894D7E4,context);
        s->b=func_080D4704(data_0894C018,context);
        event->state++;
        break;
    case 0x103:
        func_080E064C(s->movement);
        func_080DADFC(s->sprite);
        func_080DAC40(s->sprite,s->x,(s16)(s->y-12),s->movement[0]);
        if(!func_080E0690(s->movement)) break;
        g_control_flags_03000940.display &= 0x9fff;
        g_control_flags_03000940.display &= ~func_080035A8(2);
        s->a=func_080D3F08(s->a);
        if(s->a) break;
        s->b=func_080D4774(s->b);
        if(s->b) break;
        s->closing=func_080DCFE4(s->target,data_083A11A4,12,0,0,context,0);
        if(func_080DD580(s->target)) s->script=func_080DFD8C(data_083A11C0,1,4,0,context);
        event->state++;
        break;
    case 0x104:
        s->sprite=func_080D9B64(s->sprite);
        if(s->sprite) break;
        s->effect=func_080D6134(s->effect);
        if(s->effect) break;
        s->closing=func_080DBA5C(s->closing);
        if(s->closing) break;
        event->state=2;
        break;
    }
    return 0;
}
