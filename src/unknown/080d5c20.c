typedef unsigned short u16;
typedef signed short s16;
typedef unsigned int u32;
typedef signed int s32;
typedef unsigned char u8;
struct TaskNode;
typedef u32 (*TaskCallback)(struct TaskNode*,u16*,void*);
extern TaskCallback GetTaskCallback(struct TaskNode*);
extern s16 *GetTaskData(struct TaskNode*);
extern u32 GetTaskState(struct TaskNode*);
extern u32 AdvanceDefinitionTransition(struct TaskNode*,u16*,void*);
extern u32 AdvanceDefinitionPointTransition(struct TaskNode*,u16*,void*);
extern u32 AdvanceAlternateDefinitionTransition(struct TaskNode*,u16*,void*);
extern void SetTaskState(struct TaskNode*,u32);
u32 RequestDefinitionTransitionAdvance(struct TaskNode*) __asm__("RemainingBand43_000D5C20");
static inline u8 IsTransitionWaiting(struct TaskNode *task)
{
    TaskCallback callback=GetTaskCallback(task);
    u8 waiting;

    if(callback==AdvanceDefinitionTransition) {
        if(*GetTaskData(task)==1) return 1;
        else waiting=0;
    } else if(callback==AdvanceDefinitionPointTransition) {
        if(*GetTaskData(task)==1) return 1;
        else waiting=0;
    } else if(callback==AdvanceAlternateDefinitionTransition) {
        if((u16)GetTaskState(task)==258) return 1;
        else waiting=0;
    } else waiting=0;
    return waiting;
}

u32 RequestDefinitionTransitionAdvance(struct TaskNode *task)
{
    TaskCallback callback=GetTaskCallback(task);

    if(callback==AdvanceDefinitionTransition || callback==AdvanceDefinitionPointTransition) {
        s16 *state=GetTaskData(task);

        if(*state!=1) return 0;
        *state=2;
    } else if(callback==AdvanceAlternateDefinitionTransition) {
        if(!IsTransitionWaiting(task)) return 0;
        SetTaskState(task,259);
    }
    return 1;
}
