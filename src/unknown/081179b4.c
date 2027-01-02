#define ADDRESS_088F46CC 0x088F46CC
#define ADDRESS_0894D69C 0x0894D69C

#include "abi/upstream/shubshub/control_flags.h"
#define SHADOW gDisplayRegisters
typedef struct {u16 value,opaque[5];} Curve;
typedef struct {u16 counter,pad;u32 untouched;void *script;Curve firstCurve,secondCurve;void *first,*second;} SequenceWork;
extern void SetupScene(const void *,u32,u32,u32,u32,u32) __asm__("SetupScene");
extern u32 GetFirstBlendTargetBit(u32);
extern u32 GetBackgroundDisplayBit(u32);
extern void InitCurve(Curve *,s32,s32,u32) __asm__("InitCurve");
extern void TickCurve(Curve *) __asm__("TickCurve");
extern u32 CurveDone(Curve *) __asm__("CurveDone");
extern void *CreateWave(u32,u32,u32,void *) __asm__("CreateWave");
extern void SetWaveFlag(void *,u32) __asm__("SetWaveFlag");
extern void SetWavePosition(void *,u32,u32,u32) __asm__("SetWavePosition");
extern void *PollWave(void *) __asm__("PollWave");
extern void *CreateScript(const void *,void *) __asm__("CreateScript");
extern void *PollScript(void *) __asm__("PollScript");
u32 RemainingBand43_001179B4(void *parent,u16 *event,SequenceWork *work)
{
    switch(*event) {
    case 1:
        break;
    case 256:
        SetupScene((const void *)ADDRESS_088F46CC,0,2,0,0,0);
        SHADOW.winin_lo=63&~GetFirstBlendTargetBit(2);
        SHADOW.winin_hi=63;
        SHADOW.winout_lo=63&~GetFirstBlendTargetBit(2);
        SHADOW.win0h_hi=0;
        SHADOW.win0h_lo=0;
        SHADOW.win0v_hi=0;
        SHADOW.win0v_lo=255;
        SHADOW.win1h_hi=0;
        SHADOW.win1h_lo=0;
        SHADOW.win1v_hi=0;
        SHADOW.win1v_lo=255;
        SHADOW.display|=0x6000;
        InitCurve(&work->firstCurve,0,64,60);
        InitCurve(&work->secondCurve,0,64,54);
        work->counter=6;
        work->first=CreateWave(1,0,0,parent);
        work->second=CreateWave(0,0,0,parent);
        SetWaveFlag(work->first,1);
        SetWaveFlag(work->second,1);
        work->script=CreateScript((const void *)ADDRESS_0894D69C,parent);
        ++*event;
        break;
    case 257:
        TickCurve(&work->firstCurve);
        SetWavePosition(work->first,120,80,work->firstCurve.value);
        if(work->counter) {work->counter--;break;}
        TickCurve(&work->secondCurve);
        SetWavePosition(work->second,120,80,work->secondCurve.value);
        if((u8)CurveDone(&work->firstCurve) && (u8)CurveDone(&work->secondCurve)) {
            SHADOW.bldcnt_lo=0;
            SHADOW.display&=0x9FFF;
            SHADOW.display&=~GetBackgroundDisplayBit(2);
            ++*event;
        }
        break;
    case 258:
        work->first=PollWave(work->first);
        if(work->first) break;
        work->second=PollWave(work->second);
        if(work->second) break;
        work->script=PollScript(work->script);
        if(work->script) break;
        *event=2;
        break;
    }
    return 0;
}
