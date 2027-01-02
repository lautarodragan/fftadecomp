/* 0x08005B40 FreeTaskMemory */
#include "engine/heap.h"
#include "engine/tasks.h"

void FreeTaskMemory(void *memory)
{
    FreeMemory(gCurrentTasks->heap, memory);
}
