/* RemainingBand43_000E1A38, 0x080E1A38 (900 bytes). Plain C.
 *
 * The child's facing is computed into `direction` itself, whose extra
 * references keep it in r4 while the table copies take r6 and r7. The tile
 * clear is an inline helper: its frame reuses the small offset table's slot. */
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef signed short s16;
typedef unsigned int u32;
struct StageEvent { u16 state,pad2; void *record,*source; u32 unknown12,unknown16; u16 type,subtype,unknown24,unknown26; };
struct StageState { u16 delay; u8 type,ready,subtype,variant; s16 x,y; u16 pad10; void *record,*sequence,*first,*second,*actor_child,*overlay,*unused36,*transition,*source; };
struct StageOffset { u16 x,y; };
struct Offset4 { struct StageOffset pair[4]; };
struct Offset8 { struct StageOffset pair[2][4]; };
typedef char StateSize[sizeof(struct StageState)==48?1:-1];
typedef char EventSize[sizeof(struct StageEvent)==28?1:-1];
extern u32 ReadActorDirection(void*);
extern void ReadActorPosition(void*,u16*,u16*);
extern void SetActorAction(void*,u32);
extern void *CreateActorChild(void*,u32,u32,u32,u32,void*);
extern void SetFollowupDelay(void*,u32);
extern void *CreateTransition(void*,u8*,u32,u32,u32,u32,u32,void*);
extern void RestoreActorAction(void*);
extern void *PollActorChild(void*);
extern void ConfigureEffectBackground(const void*,u32,u32,int,int,u32);
extern void *CreateSequenceTask(const void*,void*);
extern void *CreateSecondaryTask(const void*,void*);
extern void *CreateOverlayTask(const void*,u32,u32,u32,void*);
extern u32 PollStageHandleArray(void**,u32);
extern void *PollSequenceTask(void*);
extern u32 GetBackgroundDisplayBit(u32);
extern void CpuSet(const volatile void*,void*,u32);
extern void CpuFastSet(const volatile void*,void*,u32);
extern const void *const gStageFourFirstDescriptors[];
extern const void *const gStageFourSecondDescriptors[];
extern const struct Offset4 data_08149C44, data_08149C74;
extern const struct Offset8 data_08149C54;
extern const u8 data_088F58E0[], data_0894D69C[], data_08395ADC[];
extern u16 gDisplayRegisters;
extern u8 data_03003920[];
static inline void ClearStageTiles(void)
{
    volatile u16 first;
    volatile u16 second;
    volatile u32 word;
    first=0;
    CpuSet(&first,data_03003920,0x01000040);
    second=0;
    CpuSet(&second,data_03003920+512,0x01000070);
    word=0;
    CpuFastSet(&word,(void*)0x0600ffc0,0x01000010);
}
u32 RemainingBand43_000E1A38(void *task_arg,struct StageEvent *event_arg,struct StageState *state_arg);
u32 RemainingBand43_000E1A38(void *task,struct StageEvent *event,struct StageState *state)
{
    switch(event->state) {
    case 0:
        state->type=event->type;
        state->subtype=event->subtype;
        state->record=event->record;
        state->source=event->source;
        break;
    case 256: {
        u32 direction=(u8)ReadActorDirection(state->record);
        ReadActorPosition(state->record,(u16*)&state->x,(u16*)&state->y);
        if(state->type!=16) {
            switch(state->subtype) {
            case 0:
                SetActorAction(state->record,36);
                state->delay=20;
                state->variant=0;
                break;
            case 1:
                {
                    int facing=(s8)direction;
                    direction=1;
                    if(facing<=1) direction=0;
                    state->actor_child=CreateActorChild(state->record,5,(u8)direction,4,0,task);
                }
                SetFollowupDelay(state->actor_child,36);
                state->variant=0;
                break;
            case 2:
                SetActorAction(state->record,60);
                state->transition=CreateTransition(state->record,&state->ready,1,2,0,60,0,task);
                state->variant=1;
                break;
            }
        } else {
            u32 action=0;
            u32 skip_transition=0;
            switch(state->subtype) {
            case 0:
                action=88;
                state->y-=20;
                state->variant=1;
                break;
            case 4: {
                struct Offset4 offsets=data_08149C44;
                action=84;
                state->x+=offsets.pair[(s8)direction].x;
                state->y+=offsets.pair[(s8)direction].y;
                state->variant=2;
                break;
            }
            case 5:
            case 6: {
                struct Offset8 offsets=data_08149C54;
                u32 group=0;
                action=84;
                if(state->subtype==6) {group=1;action=88;}
                state->x+=offsets.pair[group][(s8)direction].x;
                state->y+=offsets.pair[group][(s8)direction].y;
                state->variant=0;
                break;
            }
            case 7: {
                struct Offset4 offsets=data_08149C74;
                skip_transition=1;
                state->x+=offsets.pair[(s8)direction].x;
                state->y+=offsets.pair[(s8)direction].y;
                state->variant=4;
                state->delay=10;
                break;
            }
            case 14:
                action=84;
                state->y-=24;
                state->variant=3;
                break;
            }
            if(!skip_transition) {
                SetActorAction(state->record,action);
                state->transition=CreateTransition(state->record,&state->ready,1,2,0,60,0,task);
            } else {
                RestoreActorAction(state->record);
            }
        }
        event->state++;
        break;
    }
    case 257:
        if(state->delay && --state->delay) break;
        state->actor_child=PollActorChild(state->actor_child);
        if(state->actor_child) break;
        if(state->transition && !state->ready) break;
        ConfigureEffectBackground(data_088F58E0,0,2,state->x,state->y,0);
        state->sequence=CreateSequenceTask(data_0894D69C,task);
        state->first=CreateSecondaryTask(gStageFourFirstDescriptors[state->variant],task);
        state->second=CreateSecondaryTask(gStageFourSecondDescriptors[state->variant],task);
        state->overlay=CreateOverlayTask(data_08395ADC+state->type*8,1,4,0,task);
        event->state++;
        break;
    case 258:
        if(!(u8)PollStageHandleArray(&state->first,2)) break;
        state->sequence=PollSequenceTask(state->sequence);
        if(state->sequence) break;
        {
            u32 mask=GetBackgroundDisplayBit(2);
            gDisplayRegisters &= ~mask;
        }
        state->transition=PollActorChild(state->transition);
        if(state->transition) break;
        ClearStageTiles();
        event->state=2;
        break;
    }
    return 0;
}
