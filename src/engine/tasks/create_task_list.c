/* 0x08005C14 CreateTaskList */
#include "engine/heap.h"
#include "engine/tasks.h"

TaskList *CreateTaskList(void *memory, u32 bytes)
{
    void *heap = InitializeHeap(memory, bytes);
    TaskList *tasks = AllocateMemory(heap, sizeof(*tasks));

    tasks->heap = heap;
    tasks->first = 0;
    tasks->current = 0;
    tasks->turn = 0;
    return tasks;
}
