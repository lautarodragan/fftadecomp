#include "engine/tasks/task_tree.h"

typedef signed short s16;

extern TaskNode *CreateTask(TaskCallback,u16,const u32 *,TaskNode *);
extern void DefinitionObjectCallback(TaskNode *,u16 *,void *);
TaskNode *CreateDefinitionObjectTask(u8 mode,u8 variant,u8 flags,TaskNode *parent)
{
    u16 event[14];
    event[10] = mode;
    event[11] = variant;
    event[12] = flags;
    return CreateTask(DefinitionObjectCallback,8,(const u32 *)event,parent);
}
