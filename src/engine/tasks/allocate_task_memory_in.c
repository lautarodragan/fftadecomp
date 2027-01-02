/* 0x08005B00 AllocateTaskMemoryIn */
#include "engine/heap.h"
#include "engine/tasks.h"

void *AllocateTaskMemoryIn(TaskList *tasks, u32 bytes)
{
    return AllocateMemory(tasks->heap, bytes);
}
