/* 0x08005BF8 GetTaskParent */
/* Byte-identical upstream C import: c9e042201cbff2afeb0108cda849e8eb036ee382.
 * Linkage aliases only; no emitted instructions or helper implementations. */

#include "engine/tasks.h"

Task *GetTaskParent(const Task *task)
{
    return task->parent;
}
