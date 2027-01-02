/* 0x08005B0C FreeTaskMemoryIn */
#include "engine/heap.h"
#include "engine/tasks.h"

void FreeTaskMemoryIn(TaskList *tasks, void *memory)
{
    FreeMemory(tasks->heap, memory);
}
