/* 0x08005BC4 CountTaskChildren */
/* Byte-identical upstream C import: c9e042201cbff2afeb0108cda849e8eb036ee382.
 * Linkage aliases only; no emitted instructions or helper implementations. */

#include "engine/tasks.h"

u32 CountTaskChildren(const Task *parent)
{
    const Task *task = parent;
    u32 count = 0;

    task = task->child;
    while (task != 0) {
        count++;
        task = task->next;
    }
    return count;
}
