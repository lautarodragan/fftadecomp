/* RemainingBand43_000F21E8, 0x080F21E8 (612 bytes). Plain C.
 *
 * The three projected coordinates are separate u16 locals (each address is
 * hoisted on its own), the tested life is a u8 copy of the loaded value, and
 * every phase advances the event itself: jump2 merges the two advance tails. */
#include "abi/upstream/shubshub/pin-f6df61ff/control_flags.h"
typedef struct Event {u16 phase,pad;void *record;} Event;
typedef struct TimedRecord {u8 life,period,timer,pad;void *handle;} TimedRecord;
typedef struct Definition {u16 tick;u8 kind,period;s16 x,y;} Definition;
typedef struct Work {s16 x,y;u8 counter,pad[3];TimedRecord records[11];void *layer,*blend,*script,*raster,*record,*child;} Work;
extern const u8 data_088F0B38[],data_0894DAC0[],data_0894B300[],data_0839A6F0[],data_0839A8A0[],data_084F7174[];
extern const Definition data_0839A6F4[];
u32 RemainingBand43_000F21E8(void *,Event *,Work *);
void RetailCall_080d49fc(u32,u32,u32,s32,s32);void *RetailCall_080d4b64(u32,const void *,u32,u32);void RetailCall_0800bda4(void *,u32);void RetailCall_0800bc90(u32,u32,u32);
u32 RetailCall_080035a8(u32);void *RetailCall_080d3e9c(const void *,void *);void RetailCall_080d3f84(void *,u32,u32);void *RetailCall_080d4704(const void *,void *);
void *RetailCall_080d979c(u32,u32,u32,const void *,void *);void RetailCall_080d987c(void *,s32,s32);void *RetailCall_080dfd8c(const void *,u32,u32,u32,void *);
void *RetailCall_080d5cc0(const void *,u32,s32,s32,u32,u32,u32,u32);void RemoveSprite(void *);void SetSpriteFlicker(void *,u32);void RetailCall_08011040(void *,u16 *,u16 *,u16 *) __asm__("GetSpritePosition");void RetailCall_080107d4(void *,s32,s32,s32);
void *RetailCall_080d3f08(void *);void *RetailCall_080d4774(void *);void RetailCall_080d4d14(void *,u32);void *RetailCall_080d9b64(void *);

u32 RemainingBand43_000F21E8(void *parent,Event *event,Work *work)
{
    s32 phase=event->phase;
    switch(phase) {
    case 0:
        work->record=event->record;work->x=120;work->y=128;
        break;
    case 256: {
        u8 i;
        void *layer;
        void *blend;
        void *raster;
        RetailCall_080d49fc(1,3,0,work->x,work->y);
        layer=RetailCall_080d4b64(1,data_088F0B38,709,7);
        work->layer=layer;RetailCall_0800bda4(layer,1);
        RetailCall_0800bc90(1,0,3);
        {
            u32 enabled = RetailCall_080035a8(3);
            u32 shadow = g_control_flags_03000940.display;
            shadow |= enabled;
            g_control_flags_03000940.display = shadow;
        }
        blend=RetailCall_080d3e9c(data_0894DAC0,parent);
        work->blend=blend;RetailCall_080d3f84(blend,8,255);
        work->script=RetailCall_080d4704(data_0894B300,parent);
        raster=RetailCall_080d979c(0,3,0,data_0839A6F0,parent);
        work->raster=raster;
        {
            /* Retail negates the actual x before adding the screen offset. */
            s32 negative_x = -(s32)(u16)work->x;
            RetailCall_080d987c(raster,0,(s16)(negative_x + 48));
        }
        for(i=0;i<=10;i++)work->records[i].life=27;
        work->child=RetailCall_080dfd8c(data_0839A8A0,1,4,0,parent);
        ++event->phase;
        break;
    }
    case 257: {
        u16 x, y, z;
        u8 i;
        ++work->counter;
        for(i=0;i<=10;i++) {
            u32 life=work->records[i].life;
            u8 tested_life=life;
            if(tested_life) {
                if(tested_life==27) {
                    const Definition *definition=data_0839A6F4+i;
                    if(work->counter==definition->tick) {
                        u32 period=definition->period;
                        work->records[i].period=period;
                        work->records[i].timer=period;
                        work->records[i].handle=RetailCall_080d5cc0(data_084F7174,definition->kind,definition->x,definition->y,1017,7,1,0);
                        --work->records[i].life;
                    }
                } else {
                    u32 remaining=life-1;
                    u32 narrow_remaining;
                    work->records[i].life=remaining;
                    narrow_remaining=(u8)remaining;
                    if(!narrow_remaining) {
                        RemoveSprite(work->records[i].handle);
                        work->records[i].handle=(void*)narrow_remaining;
                    } else {
                        u32 timer;
                        if(narrow_remaining==6)SetSpriteFlicker(work->records[i].handle,1);
                        timer=work->records[i].timer-1;
                        work->records[i].timer=timer;
                        if(!(u8)timer) {
                            RetailCall_08011040(work->records[i].handle,&x,&y,&z);
                            --y;
                            RetailCall_080107d4(work->records[i].handle,(s16)x,(s16)y,(s16)z);
                            work->records[i].timer=work->records[i].period;
                        }
                    }
                }
            }
        }
        if(i==11) {
            void *blend=RetailCall_080d3f08(work->blend);
            work->blend=blend;
            if(!blend) {
                void *script=RetailCall_080d4774(work->script);
                work->script=script;
                if(!script) {
                    u32 disabled = RetailCall_080035a8(3);
                    u32 shadow = g_control_flags_03000940.display;
                    shadow &= ~disabled;
                    g_control_flags_03000940.display = shadow;
                    RetailCall_080d4d14(work->layer,1);
                    work->layer=script;
                    ++event->phase;
                }
            }
        }
        break;
    }
    case 258: {
        void *raster=RetailCall_080d9b64(work->raster);
        work->raster=raster;if(!raster)event->phase=2;
        break;
    }
    }
    return 0;
}
