#include "ffta/unsigned_types.h"
typedef signed short s16;
struct Task;
struct Event {u16 state;u8 unused2[2];void *action;u8 unused8[12];u16 mode;u8 unused22[6];};
struct Work {u8 mode,delay,count,index;void *action,*unit;struct Task *effects[4],*optional[4];u8 unknown44[4];};
struct Definition {u8 bytes[20];};
typedef char WorkSize[sizeof(struct Work)==48?1:-1];
extern u32 ReadActionCount(void*);
extern void *ReadActionUnit(void*,u8);
extern u32 RequestUnitVisibility(void*);
extern u32 ActionBusy(void);
extern struct Task *PollEffect(struct Task*);
extern void *ReadTargetRecord(void*,u8);
extern void *ResolveRecordPosition(void*,u16*,u16*,u16*);
extern u32 RecordSpecialFlag(void*);
extern u32 RecordValue(void*);
extern u32 RecordProperty(void*,u8);
extern u32 RecordOptionalFlag(void*,u8);
extern struct Task *CreateRecordEffect(void*,const void*,u8,u16,u16,struct Task*,u16);
extern struct Task *CreateOptionalEffect(void*,u16,struct Task*);
extern u32 RecordHasActor(void*);
extern void DispatchIndexedService(u8,u16);
extern const struct Definition gDefinitions[];
extern const u16 gServiceIds[];
u32 ProcessActionTargetEffects(struct Task*,struct Event*,struct Work*) __asm__("RemainingBand43_000F0EF4");
u32 ProcessActionTargetEffects(struct Task *task,struct Event *event,struct Work *work)
{
    switch(event->state) {
    case 0:
        work->mode=event->mode;
        work->action=event->action;
        work->count=ReadActionCount(work->action);
        work->unit=ReadActionUnit(work->action,work->index);
        RequestUnitVisibility(work->unit);
        break;
    case 1:
        break;
    case 256: {
        u8 index;
        u16 x,y;
        void *record;
        u32 selected;
        u16 mode;
        u32 flags;
        u32 suppress;
        u32 *actor;

        suppress=0;
        if((u8)ActionBusy()) break;
        for(index=0;index<4;index++) {
            work->effects[index]=PollEffect(work->effects[index]);
            work->optional[index]=PollEffect(work->optional[index]);
        }
        record=ReadTargetRecord(work->action,work->index);
        actor=ResolveRecordPosition(record,&x,&y,0);
        selected=work->mode;
        mode=selected;
        if(mode==0) {
            if(!(u8)RecordSpecialFlag(record)) {
                selected=8;
                if((u16)RecordValue(record)==0) suppress=1;
            } else if((u8)RecordProperty(record,5)) {
                selected=10;
            }
        } else if(mode==6) {
            if(!(u8)RecordOptionalFlag(record,0)) {
                selected=9;
                if((u16)RecordValue(record)==0) suppress=1;
            }
        }
        flags=(work->index&1)?4:2;
        work->effects[work->index&3]=CreateRecordEffect(record,&gDefinitions[selected],12-(work->index&6),10,flags,task,10);
        if(selected==6)
            work->optional[work->index&3]=CreateOptionalEffect(actor,0,task);
        if((u8)RecordHasActor(record)) {
            u32 allowed=1;

            if(suppress==0) {
                switch(work->mode) {
                case 1:
                case 2:
                case 3:
                case 7: {
                    s16 value=RecordValue(record);

                    if(value==32767 || value<=0) allowed=0;
                    break;
                }
                }
                if(allowed)
                    DispatchIndexedService((work->index&1)?2:1,gServiceIds[selected]);
            }
        }
        work->index++;
        if(work->index==work->count) event->state=259;
        else {
            work->delay=48;
            event->state++;
        }
        break;
    }
    case 257:
        work->delay--;
        if(work->delay==0) {
            work->unit=ReadActionUnit(work->action,work->index);
            RequestUnitVisibility(work->unit);
            event->state=256;
        }
        break;
    case 258:
        event->state++;
        break;
    case 259: {
        u32 complete=1;
        u8 index;

        for(index=0;index<4;index++) {
            work->effects[index]=PollEffect(work->effects[index]);
            if(work->effects[index]!=0) complete=0;
            work->optional[index]=PollEffect(work->optional[index]);
            if(work->optional[index]!=0) complete=0;
        }
        if(complete) event->state=2;
        break;
    }
    }
    return 0;
}
