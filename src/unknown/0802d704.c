typedef unsigned short u16;
struct TaskNode;
extern void SetTaskState(struct TaskNode *, u16);

/* C09 requests this state; actual destruction belongs to the real task. */
void RequestUnitTaskClose(struct TaskNode *task)
{
    SetTaskState(task, 0x103);
}
