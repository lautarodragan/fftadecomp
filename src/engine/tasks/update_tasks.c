/* Imported shubshub/fftadecomp f6df61ff17768901c47265fab4b261ca541e802c src/08005A24.c; original notices retained; no additional license grant. */

#include "engine/tasks.h"

/* Calls each task once: a task before its children, children before the next one. A
 * task that was created meanwhile already has the new turn and waits for the next
 * frame. */
void UpdateTasks(TaskList *list)
{
    TaskList *tasks = list;
    TaskEvent event;
    Task *task;
    Task *deleted;

    gCurrentTasks = tasks;
    tasks->turn ^= 1;
    task = tasks->first;
    while (task) {
        if (tasks->turn != (task->turn & 1)) {
            event.state = task->state;
            gCurrentTasks->current = task;
            task->function(task, &event, task + 1);
            task->state = event.state;
            task->turn ^= 1;
            gCurrentTasks->current = 0;
        }
        if (task->state == TASK_DELETE) {
            deleted = task;
            if (task->next && tasks->turn != (task->next->turn & 1))
                task = task->next;
            else
                task = task->parent;
            DestroyTaskIn(gCurrentTasks, deleted);
        } else if (task->child && tasks->turn != (task->child->turn & 1)) {
            task = task->child;
        } else if (task->next && tasks->turn != (task->next->turn & 1)) {
            task = task->next;
        } else {
            task = task->parent;
        }
    }
    gCurrentTasks = 0;
}
