/* 0x08005B28 AllocateTaskMemory */
#include "engine/heap.h"
#include "engine/tasks.h"

void *AllocateTaskMemory(u32 bytes)
{
    return AllocateMemory(gCurrentTasks->heap, bytes);
}
