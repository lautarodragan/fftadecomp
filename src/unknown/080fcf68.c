/* OriginalActionCallback_000FCF68, 0x080FCF68 (1,008 bytes). Plain C.
 *
 * Levers: each arm of the scanline loop forms its destination and its int
 * value in locals (a direct halfword store drops base_x's sign extension),
 * and one one-trip loop weights a use of `ramp`. */
extern const unsigned char data_0894AAB0[], data_0894DA50[];
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef signed short s16;
typedef unsigned int u32;
typedef struct TaskNode TaskNode;
struct ScanlineEvent { u16 phase,unknown02; void *record; u8 unknown08[12]; u16 definition,variant; u8 unknown18[4]; };
struct ScanlineRamp { u16 value; s16 remaining,error; u16 step,period,magnitude; };
struct ScanlineWork {
    u16 timer;
    u8 variant,kind,ready,unknown05[3];
    s16 x,y;
    TaskNode *continuation;
    u32 unknown16;
    void *actor,*target;
    u8 positioned_output[12];
    TaskNode *positioned,*sequence,*palette;
    u32 scanline_handle;
    void *record;
    TaskNode *initial,*transfer,*secondary;
    u32 unknown72;
    TaskNode *stage;
    struct ScanlineRamp ramp;
};
typedef char ScanlineWorkSize[sizeof(struct ScanlineWork)==92?1:-1];
typedef char ScanlineEventSize[sizeof(struct ScanlineEvent)==28?1:-1];
extern const u8 ScanlineInitialResource[],ScanlinePositionedResource[],ScanlineSecondaryRows[];
extern const u8 ScanlineStageActor[],ScanlineStageRamp[],ScanlineStagePositioned[];
extern const u8 ScanlineBreaks[],ScanlinePolarities[];
extern TaskNode *CreateScanlineInitial(void *,const void *,u8,u8,const s16 *,TaskNode *);
extern void CleanupScanlineInputs(void);
extern TaskNode *PollScanlineInitial(TaskNode *);
extern TaskNode *CreateScanlineContinuation(void *,u8,u8,u32,TaskNode *);
extern TaskNode *CreateScanlinePalette(const void *,TaskNode *);
extern void *GetScanlineTarget(void *,u8);
extern u32 TestScanlineTargetFlag7(void *);
extern void *ProjectScanlineTarget(void *,s16 *,s16 *,u8);
extern TaskNode *CreateScanlineSecondary(void *,const void *,u32,u32,u32,TaskNode *,u32);
extern void *GetScanlineTargetActor(void *);
extern u32 ReadScanlineRecordProperty(void *,u8);
extern void SetScanlineActorMode(void *,u32);
extern void ProjectScanlineActor(void *,s16 *,s16 *);
extern u32 ReadScanlineActorState(void *);
extern void SetScanlineActorOption(void *,u8);
extern TaskNode *CreateScanlineTransfer(void *,void *,void *,u32,TaskNode *);
extern TaskNode *PollScanlineTransfer(TaskNode *);
extern u32 CreateScanlineHandle(u8,u32,TaskNode *);
extern TaskNode *CreateScanlineSequence(const void *,TaskNode *);
extern void InitializeScanlineRamp(struct ScanlineRamp *,u16,u16,u16);
extern u32 IsScanlineRampComplete(const struct ScanlineRamp *);
extern void *CopyScanlineBytes(void *,const void *,u32);
extern void AdvanceScanlineRamp(struct ScanlineRamp *);
extern u16 *GetScanlineBuffer(u32);
extern void PublishScanlineBuffer(u32);
extern TaskNode *PollScanlineSequence(TaskNode *);
extern u32 PollScanlineHandle(u32);
extern void *GetScanlineActorUnit(void *);
extern u32 ReadScanlineUnitEDBit5(void *);
extern void TriggerScanlineActor(void *,u32);
extern void StopScanlineActor(void *);
extern u32 IsScanlineActorFinished(void *);
extern void SetScanlineActorAlternation(void *,u8);
extern TaskNode *CreateScanlinePositioned(int,int,int,u8,u32,void *,const void *,TaskNode *);
extern TaskNode *CreateScanlineStage(const void *,u8,u16,u16,TaskNode *);
extern TaskNode *PollScanlinePalette(TaskNode *);
extern TaskNode *PollScanlineContinuation(TaskNode *);
extern TaskNode *PollScanlinePositioned(TaskNode *);
extern TaskNode *PollScanlineSecondary(TaskNode *);

u32 OriginalActionCallback_000FCF68(TaskNode *,struct ScanlineEvent *,struct ScanlineWork *);
u32 OriginalActionCallback_000FCF68(TaskNode *task,struct ScanlineEvent *event,struct ScanlineWork *work)
{
    switch(event->phase) {
    case 0: {
        u8 count;
        work->variant=event->variant;
        work->record=event->record;
        count=2;
        if(work->variant!=0) count=0;
        work->initial=CreateScanlineInitial(work->record,ScanlineInitialResource,count,0,0,task);
        break;
    }
    case 1:
        CleanupScanlineInputs();
        break;
    case 256:
        work->initial=PollScanlineInitial(work->initial);
        if(work->initial!=0) break;
        work->continuation=CreateScanlineContinuation(work->record,1,0,(u32)&work->ready,task);
        if(work->continuation==0) event->phase=2;
        else event->phase++;
        break;
    case 257:
        if(work->ready==0) break;
        if(work->ready==2) {
            event->phase=264;
            break;
        }
        work->palette=CreateScanlinePalette(data_0894AAB0,task);
        work->target=GetScanlineTarget(work->record,0);
        if((u8)TestScanlineTargetFlag7(work->target)==0) {
            work->actor=ProjectScanlineTarget(work->target,&work->x,&work->y,0);
            work->secondary=CreateScanlineSecondary(work->target,0,12,0,4,task,20);
            event->phase=264;
            break;
        }
        work->timer=8;
        event->phase++;
        break;
    case 258:
        if(--work->timer!=0) break;
        work->actor=GetScanlineTargetActor(work->target);
        work->kind=1;
        if((u8)ReadScanlineRecordProperty(work->target,0)!=0) work->kind=0;
        SetScanlineActorMode(work->actor,8);
        ProjectScanlineActor(work->actor,&work->x,&work->y);
        work->stage=CreateScanlineStage(ScanlineStageActor,1,4,0,task);
        event->phase++;
        break;
    case 259:
        if((s8)ReadScanlineActorState(work->actor)!=2) break;
        SetScanlineActorOption(work->actor,1);
        work->transfer=CreateScanlineTransfer(work->actor,(void *)0x0600F9E0,(void *)0x06005000,0,task);
        event->phase++;
        break;
    case 260:
        work->transfer=PollScanlineTransfer(work->transfer);
        if(work->transfer!=0) break;
        work->scanline_handle=CreateScanlineHandle(3,0,task);
        work->sequence=CreateScanlineSequence(data_0894DA50,task);
        InitializeScanlineRamp(&work->ramp,0,8,30);
        work->stage=CreateScanlineStage(ScanlineStageRamp,1,4,0,task);
        event->phase++;
        break;
    case 261: {
        struct ScanlineRamp *ramp=&work->ramp;
        if((u8)IsScanlineRampComplete(ramp)==0) {
            u8 breaks[3],polarities[3];
            u16 *buffer;
            u8 cursor,row;
            s16 base_x,base_y;
            CopyScanlineBytes(breaks,ScanlineBreaks,3);
            CopyScanlineBytes(polarities,ScanlinePolarities,3);
            /* The one-trip loop only weights this use of ramp (loop depth), which
             * ranks it before base_y in global allocation; no code comes from it. */
            do { AdvanceScanlineRamp(ramp); } while(0);
            buffer=GetScanlineBuffer(work->scanline_handle);
            base_x=16-work->x;
            base_y=work->y-56;
            cursor=0;
            for(row=0;row<=64;row++) {
                if(row==breaks[cursor]) cursor++;
                if(polarities[cursor]!=0) {
                    u16 *out=&buffer[base_y+row];
                    int value=base_x-ramp->value;
                    *out=value;
                } else {
                    u16 *out=&buffer[base_y+row];
                    int value=base_x+ramp->value;
                    *out=value;
                }
            }
            PublishScanlineBuffer(work->scanline_handle);
        }
        work->sequence=PollScanlineSequence(work->sequence);
        if(work->sequence!=0) break;
        work->scanline_handle=PollScanlineHandle(work->scanline_handle);
        if(work->scanline_handle!=0) break;
        if(work->kind==0) {
            if((u8)ReadScanlineUnitEDBit5(GetScanlineActorUnit(work->actor))==0)
                SetScanlineActorMode(work->actor,20);
            else
                SetScanlineActorMode(work->actor,12);
            TriggerScanlineActor(work->actor,2);
        } else {
            StopScanlineActor(work->actor);
        }
        work->timer=6;
        event->phase++;
        break;
    }
    case 262:
        if((u8)IsScanlineActorFinished(work->actor)==0) break;
        work->timer--;
        SetScanlineActorAlternation(work->actor,work->timer&1);
        if(work->timer!=0) break;
        event->phase++;
        break;
    case 263:
        SetScanlineActorAlternation(work->actor,1);
        work->secondary=CreateScanlineSecondary(work->target,
            ScanlineSecondaryRows+work->kind*20,12,0,4,task,0);
        if(work->kind==1) {
            work->positioned=CreateScanlinePositioned(work->x,work->y,0,1,3,work->positioned_output,
                                                    ScanlinePositionedResource,task);
            work->stage=CreateScanlineStage(ScanlineStagePositioned,1,4,0,task);
        }
        event->phase++;
        break;
    case 264:
        work->palette=PollScanlinePalette(work->palette);
        if(work->palette!=0) break;
        work->continuation=PollScanlineContinuation(work->continuation);
        if(work->continuation!=0) break;
        work->positioned=PollScanlinePositioned(work->positioned);
        if(work->positioned!=0) break;
        work->secondary=PollScanlineSecondary(work->secondary);
        if(work->secondary!=0) break;
        event->phase=2;
        break;
    }
    return 0;
}

/* Original FD356..FD358 are owned zero alignment after the sole return
 * (alignment directive only, no instructions). */
__asm__(".balign 4, 0\n.size OriginalActionCallback_000FCF68, .-OriginalActionCallback_000FCF68");
