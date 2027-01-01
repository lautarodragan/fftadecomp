#include "abi/upstream/shubshub/headers-d50b4fb21d3fa8cf-raw/ffta.h"
#include "abi/upstream/shubshub/headers-d50b4fb21d3fa8cf-raw/control_flags.h"
typedef struct Event {u16 phase;} Event;
typedef struct Ramp {u16 value;s16 remaining,error;u16 step,period,magnitude;} Ramp;
typedef struct Row {u8 redirected,pad1[3];void *sprite;u8 kind,pad9;s16 dx,dy;u8 steps_x,steps_y;Ramp x,y;} Row;
typedef struct Work {s16 tick;u8 opaque2[4],created,pad7;Row rows[16];Ramp window_ramp;void *background,*sequence,*sequence2,*window,*extra;} Work;
typedef struct Cue {u8 time,kind;s16 x,y;s8 dx,dy;u8 steps_x,steps_y;u16 opaque10;} Cue;
void RetailCall_0814186c(const void*,void*,u32);void RetailCall_080d7220(const void*,u32,u32,u32,u32,u32);
void *RetailCall_080d3e9c(const void*,void*);void *RetailCall_080d3f08(void*);void *RetailCall_080d4704(const void*,void*);void *RetailCall_080d4774(void*);
void *RetailCall_080dfd8c(const void*,u32,u32,u32,void*);void RetailCall_081130b8(Row*,u32);
void RetailCall_080e0608(Ramp*,s32,s32,u16);void RetailCall_080e064c(Ramp*);u32 RetailCall_080e0690(const Ramp*);
void *RetailCall_080d5cc0(const void*,u32,s32,s32,u16,u8,u8,u8);
void RetailCall_0801121c(void*,s32);void RetailCall_08011058(void*,s32);void RetailCall_08011014(void*,u32);
void *RetailCall_080dab84(u32,u32,u32,void*);void RetailCall_080d9ba8(void*,u32);void *RetailCall_080d9b64(void*);
void RetailCall_080dac40(void*,u32,u32,u32);u8 *RetailCall_080dabb4(void*);
u32 RetailCall_080035a8(u32);u32 RetailCall_080035d0(u32);
u32 RetailCall_08141860(s32,s32);u32 RetailCall_08007a60(u32);u32 RetailCall_08007a4c(u32);
extern const Cue EffectCues[] asm("data_083A3638");
extern u8 EffectPaletteBytes[] asm("data_03003920");
extern const u8 EffectProgramBytes[] asm("data_088F5F08");
extern const u8 EffectBackgroundBytes[] asm("data_0894D69C");
extern const u8 EffectFirstSequenceBytes[] asm("data_0894BDA0");
extern const u8 EffectExtraDescriptorBytes[] asm("data_083A37C0");
extern const u8 EffectSpriteDescriptorBytes[] asm("data_08505B84");
extern const u8 EffectSecondSequenceBytes[] asm("data_0894BDC8");

#define CONTROL (g_control_flags_03000940.display)
#define CUES EffectCues
typedef char RowMustBe40[(sizeof(Row)==40)?1:-1];
typedef char WorkMustBe680[(sizeof(Work)==680)?1:-1];
static inline u32 Direction(s32 dx,s32 dy) { return (u16)RetailCall_08141860((s16)dx,(s16)dy)>>8; }
/* The sign extension of the u16 delta stays a step of its own. */
static inline s32 Advance(s16 delta,s32 value) { return delta+value; }

s32 RemainingBand43_00113220(void *parent,Event *event,Work *work)
{
    u16 zero;
    switch(event->phase) {
    case 0:
        zero=0;
        RetailCall_0814186c(&zero,EffectPaletteBytes,0x01000010);
        break;
    case 1:
        break;
    case 256:
        RetailCall_080d7220(EffectProgramBytes,0,2,0,0,0);
        work->background=RetailCall_080d3e9c(EffectBackgroundBytes,parent);
        work->sequence=RetailCall_080d4704(EffectFirstSequenceBytes,parent);
        work->extra=RetailCall_080dfd8c(EffectExtraDescriptorBytes,2,4,0,parent);
        event->phase++;
        break;
    case 257: {
        u8 created;
        RetailCall_081130b8(work->rows,16);
        created=work->created;
        if(created<=15) {
            const Cue *cues=CUES;
            const Cue *cue=&cues[created];
            if(cue->time<=work->tick) {
                work->rows[created].kind=cue->kind;
                work->rows[created].dx=cue->dx;
                work->rows[created].dy=cue->dy;
                work->rows[created].steps_x=cue->steps_x;
                work->rows[created].steps_y=cue->steps_y;
                RetailCall_080e0608(&work->rows[created].x,cue->x,(s16)(cue->x+cue->dx),cue->steps_x);
                RetailCall_080e0608(&work->rows[created].y,cue->y,(s16)(cue->y+cue->dy),cue->steps_y);
                work->rows[created].sprite=RetailCall_080d5cc0(EffectSpriteDescriptorBytes,work->rows[created].kind,cue->x,cue->y,648,9,1,0);
                RetailCall_0801121c(work->rows[created].sprite,-1);
                RetailCall_08011058(work->rows[created].sprite,-1);
                work->created++;
            }
        }
        if(++work->tick<=159) break;
        work->window=RetailCall_080dab84(0,0,0,parent);
        g_control_flags_03000940.win0h_hi=0;
        g_control_flags_03000940.win0h_lo=0;
        g_control_flags_03000940.win0v_hi=0;
        g_control_flags_03000940.win0v_lo=160;
        g_control_flags_03000940.winin_lo=63&~RetailCall_080035d0(2);
        g_control_flags_03000940.winout_lo=63;
        CONTROL|=0x2000;
        RetailCall_080d9ba8(work->window,1);
        RetailCall_080e0608(&work->window_ramp,0,160,20);
        work->sequence2=RetailCall_080d4704(EffectSecondSequenceBytes,parent);
        event->phase++;
        break;
    }
    case 258: {
        u8 empty;
        u8 index;
        u8 *bounds;
        RetailCall_081130b8(work->rows,16);
        if((u8)RetailCall_080e0690(&work->window_ramp)==0) {
            RetailCall_080e064c(&work->window_ramp);
            RetailCall_080dac40(work->window,120,80,work->window_ramp.value);
        } else {
            u32 mask=RetailCall_080035a8(2);
            u32 display=CONTROL;
            display&=~mask;
            display&=0xdfff;
            CONTROL=display;
        }
        bounds=RetailCall_080dabb4(work->window);
        for(index=0,empty=0;index<=15;index++) {
            if(work->rows[index].sprite==0) {
                empty++;
            } else if(work->rows[index].redirected==0) {
                s32 x=(s16)work->rows[index].x.value;
                s32 y=(s16)work->rows[index].y.value;
                /* Right and left window edge of scanline y. volatile keeps both
                 * loads ahead of their compares (combine would fold them in). */
                volatile u8 *edge=(volatile u8*)((u32)y*2+(u32)bounds);
                if(x>=edge[1]&&x<edge[0]) {
                    u32 angle=Direction(x-120,y-80);
                    s32 shifted_x;
                    u16 dx=RetailCall_08007a60(angle);
                    u16 dy=RetailCall_08007a4c(angle);
                    work->rows[index].dx=dx;
                    work->rows[index].dy=dy;
                    work->rows[index].steps_x=1;
                    work->rows[index].steps_y=1;
                    RetailCall_08011014(work->rows[index].sprite,work->rows[index].kind+3);
                    shifted_x=work->rows[index].x.value<<6;
                    work->rows[index].x.value=shifted_x;
                    work->rows[index].y.value<<=6;
                    RetailCall_080e0608(&work->rows[index].x,(s16)work->rows[index].x.value,(s16)Advance(dx,shifted_x),1);
                    RetailCall_080e0608(&work->rows[index].y,(s16)work->rows[index].y.value,(s16)Advance(dy,work->rows[index].y.value),1);
                    work->rows[index].redirected=1;
                }
            }
        }
        if(empty>15) event->phase++;
        break;
    }
    case 259:
        work->background=RetailCall_080d3f08(work->background);
        if(work->background!=0) break;
        work->sequence=RetailCall_080d4774(work->sequence);
        if(work->sequence!=0) break;
        work->sequence2=RetailCall_080d4774(work->sequence2);
        if(work->sequence2!=0) break;
        work->window=RetailCall_080d9b64(work->window);
        if(work->window!=0) break;
        event->phase=2;
        break;
    }
    return 0;
}
