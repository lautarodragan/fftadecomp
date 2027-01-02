typedef unsigned char u8;
typedef unsigned short u16;
typedef signed short s16;
typedef unsigned int u32;
struct TaskNode;
typedef u32 (*TaskCallback)(struct TaskNode*,u16*,void*);
extern TaskCallback GetDefinitionTaskCallback(struct TaskNode*);
extern s16 *GetDefinitionTaskPayload(struct TaskNode*);
extern u32 GetDefinitionTaskState(struct TaskNode*);
extern u32 AdvanceDefinitionTransition(struct TaskNode*,u16*,void*);
extern u32 AdvanceDefinitionPointTransition(struct TaskNode*,u16*,void*);
extern u32 AdvanceAlternateDefinitionTransition(struct TaskNode*,u16*,void*);
extern void ReleaseDefinitionTask(struct TaskNode*);
struct TaskNode *ReleaseFinishedDefinitionTransition(struct TaskNode*) __asm__("RemainingBand43_000D6530");
static inline u8 IsTransitionFinished(struct TaskNode *task)
{
    TaskCallback callback=GetDefinitionTaskCallback(task);
    u8 finished;

    if(callback==AdvanceDefinitionTransition || callback==AdvanceDefinitionPointTransition) {
        if(*GetDefinitionTaskPayload(task)==4) return 1;
        else finished=0;
    } else if(callback==AdvanceAlternateDefinitionTransition) {
        if((u16)GetDefinitionTaskState(task)==260) return 1;
        else finished=0;
    } else finished=0;
    return finished;
}

struct TaskNode *ReleaseFinishedDefinitionTransition(struct TaskNode *task)
{
    if(task && IsTransitionFinished(task)) {
        ReleaseDefinitionTask(task);
        return 0;
    }
    return task;
}
