#ifndef FFTA_ENGINE_TASKS_H
#define FFTA_ENGINE_TASKS_H

#include "ffta/types.h"

/* Objects with a function that is called every frame, data of their own, and
 * children. See docs/engine.md. */
enum TaskState {
    TASK_CREATED = 0,           /* first event; holds the arguments */
    TASK_FREED = 1,             /* last event */
    TASK_DONE = 2,              /* finished; whoever created it frees it */
    TASK_DELETE = 3,            /* set by the task: free it with its children */
    TASK_RUNNING = 0x100        /* and up: the steps of the task */
};

typedef struct Task Task;

typedef struct TaskEvent {
    u16 state;                  /* in and out: the function may write the next state */
    u16 argument;
    u32 data[6];
} TaskEvent;

typedef u32 (*TaskFunction)(Task *task, TaskEvent *event, void *data);

struct Task {
    TaskFunction function;
    Task *previous;
    Task *next;
    Task *parent;
    Task *child;
    u16 state;
    u16 turn;                   /* flips each time it was called */
    u32 data[0];
};

typedef struct TaskList {
    void *heap;
    Task *first;
    Task *current;              /* while it is called */
    u16 turn;                   /* flips each frame: tasks with the same value are done */
} TaskList;

/* The list that UpdateTasks is running, else 0. */
extern TaskList *gCurrentTasks;

/* Functions without a list use gCurrentTasks. */
TaskList *CreateTaskList(void *memory, u32 bytes);
void DestroyTaskList(TaskList *tasks);
void UpdateTasks(TaskList *tasks);

Task *CreateTaskIn(TaskList *tasks, TaskFunction function, u16 data_bytes,
                   const TaskEvent *event, Task *parent);
Task *CreateTask(TaskFunction function, u16 data_bytes, const TaskEvent *event, Task *parent);
void DestroyTaskIn(TaskList *tasks, Task *task);
void DestroyTask(Task *task);
void DestroyFirstTask(TaskList *tasks);

void *AllocateTaskMemoryIn(TaskList *tasks, u32 bytes);
void *AllocateTaskMemory(u32 bytes);
void FreeTaskMemoryIn(TaskList *tasks, void *memory);
void FreeTaskMemory(void *memory);

u32 SendTaskEvent(Task *task, TaskEvent *event);
void SetTaskState(Task *task, u16 state);
u16 GetTaskState(const Task *task);
u32 IsTaskDone(const Task *task);
void *GetTaskData(Task *task);
TaskFunction GetTaskCallback(const Task *task);
Task *GetTaskParent(const Task *task);
Task *GetTaskChild(const Task *task, s32 index);
u32 CountTaskChildren(const Task *task);

#endif
