#include "ffta/unsigned_types.h"
struct TaskNode;
struct UnitTaskCommandPayload { u8 unknown_00[19]; u8 parameter; };
extern struct UnitTaskCommandPayload *GetTaskData(struct TaskNode *);
extern void SetTaskState(struct TaskNode *, u16);

void QueueUnitTaskTransitionCommand(struct TaskNode *task, u8 action, u8 parameter)
{
    struct UnitTaskCommandPayload *payload;

    payload = GetTaskData(task);
    if (action != 0)
        SetTaskState(task, 265);
    else {
        payload->parameter = parameter;
        SetTaskState(task, 264);
    }
}
