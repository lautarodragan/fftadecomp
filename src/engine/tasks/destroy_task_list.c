/* 0x08005C34 DestroyTaskList */
#include "engine/heap.h"
#include "engine/tasks.h"

void DestroyTaskList(TaskList *tasks)
{
    void *heap = tasks->heap;

    FreeMemory(heap, tasks);
    DisposeHeap(heap);
}
