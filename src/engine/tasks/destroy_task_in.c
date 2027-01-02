/* Imported shubshub/fftadecomp f6df61ff17768901c47265fab4b261ca541e802c src/080058A4.c; original notices retained; no additional license grant. */

#include "engine/heap.h"
#include "engine/tasks.h"

/* The last task in the order of destruction: last child of the last child. */
static inline Task *last_leaf(Task *child)
{
    if (child) {
        for (;;) {
            if (child->next)
                child = child->next;
            else if (child->child)
                child = child->child;
            else
                break;
        }
    }
    return child;
}

void DestroyTaskIn(TaskList *tasks, Task *root)
{
    TaskEvent event;
    Task *current;
    Task *task;
    int delay;

    event.state = TASK_FREED;
    current = root;
    while (current) {
        task = last_leaf(current->child);
        if (!task)
            task = current;
        task->function(task, &event, task + 1);
        if (task == root)
            current = 0;
        else if (task->previous)
            current = task->previous;
        else
            current = task->parent;
        if (task->previous)
            task->previous->next = task->next;
        if (task->next)
            task->next->previous = task->previous;
        if (task->parent && task->parent->child == task)
            task->parent->child = task->next;
        if (tasks->first == task)
            tasks->first = task->next;
        task->parent = 0;
        task->next = 0;
        task->previous = 0;
        /* Left over from debugging: waits when the task is at this address. */
        if ((u32)task == 0x0202BA50) {
            for (delay = 0; delay < 4; delay++)
                ;
        }
        FreeMemory(tasks->heap, (u8 *)task);
    }
}
