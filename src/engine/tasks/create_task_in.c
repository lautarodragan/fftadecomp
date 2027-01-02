/* Imported shubshub/fftadecomp f6df61ff17768901c47265fab4b261ca541e802c src/08005954.c; original notices retained; no additional license grant. */

#include "engine/heap.h"
#include "engine/tasks.h"

typedef void (*ClearFunction)(void *destination, u32 size);

extern ClearFunction const gClearBytes[];

static inline Task *last_sibling(Task *task)
{
    while (task->next)
        task = task->next;
    return task;
}

Task *CreateTaskIn(TaskList *list, TaskFunction function, u16 data_bytes,
                   const TaskEvent *event_template, Task *parent_task)
{
    TaskList *tasks;
    TaskEvent event;
    Task *task;
    Task *last;
    Task *parent;

    data_bytes += sizeof(*task) + 4;
    task = AllocateMemory(list->heap, data_bytes);
    gClearBytes[0](task, data_bytes);
    task->function = function;
    tasks = list;
    task->turn = tasks->turn;
    parent = parent_task;
    if (parent) {
        if (parent->child) {
            last = last_sibling(parent->child);
            last->next = task;
            task->previous = last;
        } else {
            parent->child = task;
        }
        task->parent = parent;
    } else if (!tasks->first) {
        tasks->first = task;
    } else {
        last = last_sibling(tasks->first);
        last->next = task;
        task->previous = last;
    }
    event = *event_template;
    event.state = TASK_CREATED;
    task->function(task, &event, task->data);
    task->state = TASK_RUNNING;
    return task;
}
