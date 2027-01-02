typedef unsigned short u16;
typedef signed short s16;
typedef unsigned int u32;
typedef signed int s32;
typedef unsigned char u8;
struct TaskNode;
typedef u32 (*TaskCallback)(struct TaskNode*,u16*,void*);
extern TaskCallback GetDefinitionTaskCallback(struct TaskNode*);
extern s16 *GetDefinitionTaskPayload(struct TaskNode*);
extern u32 GetDefinitionTaskState(struct TaskNode*);
extern u32 AdvanceDefinitionTransition(struct TaskNode*,u16*,void*);
extern u32 AdvanceDefinitionPointTransition(struct TaskNode*,u16*,void*);
extern u32 AdvanceAlternateDefinitionTransition(struct TaskNode*,u16*,void*);
extern void SetDefinitionTaskState(struct TaskNode*,u32);
u32 RequestDefinitionTransitionAdvance(struct TaskNode*) __asm__("RemainingBand43_000D5C20");
static inline u8 IsTransitionWaiting(struct TaskNode *task)
{
    TaskCallback callback=GetDefinitionTaskCallback(task);
    u8 waiting;

    if(callback==AdvanceDefinitionTransition) {
        if(*GetDefinitionTaskPayload(task)==1) return 1;
        else waiting=0;
    } else if(callback==AdvanceDefinitionPointTransition) {
        if(*GetDefinitionTaskPayload(task)==1) return 1;
        else waiting=0;
    } else if(callback==AdvanceAlternateDefinitionTransition) {
        if((u16)GetDefinitionTaskState(task)==258) return 1;
        else waiting=0;
    } else waiting=0;
    return waiting;
}

u32 RequestDefinitionTransitionAdvance(struct TaskNode *task)
{
    TaskCallback callback=GetDefinitionTaskCallback(task);

    if(callback==AdvanceDefinitionTransition || callback==AdvanceDefinitionPointTransition) {
        s16 *state=GetDefinitionTaskPayload(task);

        if(*state!=1) return 0;
        *state=2;
    } else if(callback==AdvanceAlternateDefinitionTransition) {
        if(!IsTransitionWaiting(task)) return 0;
        SetDefinitionTaskState(task,259);
    }
    return 1;
}
