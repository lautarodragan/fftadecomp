typedef unsigned char u8;
typedef unsigned int u32;
struct TaskNode;
struct UnitTaskPayloadView { u8 unknown0[18]; u8 state; };
extern struct UnitTaskPayloadView *GetTaskData(struct TaskNode *);

u32 ReadUnitTaskState(struct TaskNode *task)
{
    u32 state;
    if (task != 0)
        state = GetTaskData(task)->state;
    else
        state = 3;
    return state;
}
