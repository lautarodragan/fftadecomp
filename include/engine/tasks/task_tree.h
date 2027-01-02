#ifndef TASK_TREE_CORE_H
#define TASK_TREE_CORE_H

/* The same objects as in engine/tasks.h, with the names of the first reconstruction.
 * New code should use engine/tasks.h. */

#include "ffta/unsigned_types.h"

typedef struct TaskNode TaskNode;
typedef struct TaskGroup TaskGroup;
typedef void (*TaskCallback)(TaskNode *, u16 *event, void *payload);

struct TaskNode {
    TaskCallback callback;
    TaskNode *previous;
    TaskNode *next;
    TaskNode *parent;
    TaskNode *first_child;
    u16 state;
    u16 phase;
};

struct TaskGroup {
    void *allocator;
    TaskNode *first_root;
    TaskNode *current;
    u16 phase;
};

extern void *AllocateMemory(void *allocator, u32 bytes);
extern void FreeMemory(void *allocator, void *allocation);
extern void (*const gClearBytes)(void *, u32);

extern TaskGroup * volatile gCurrentTasks;
#define CURRENT_GROUP gCurrentTasks

void DestroyTaskIn(TaskGroup *group, TaskNode *root);
TaskNode *CreateTaskIn(TaskGroup *group, TaskCallback callback,
                                  u32 payload_size_argument,
                                  const u32 *event_template, TaskNode *parent);
void UpdateTasks(TaskGroup *group);

#endif
