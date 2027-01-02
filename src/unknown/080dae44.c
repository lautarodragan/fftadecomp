/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ece7856b4816550174d46a7e6e9b246a5a70a54c
 * Original file: src/080DAE44.c
 * Original SHA-256: 2b3c72b99bba90621ff2e5d35199bee47b2be460d0d91b2f26f972e88cf058ee
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred. Local verification recorded in data/upstream-imports.json.
 */
#include "abi/interfaces/08001fec_bindings.h"

/* Target: complete [0x080DAE44, 0x080DAE70), 44 bytes. */
extern u32 IsTaskDone(const void *task);
extern void DestroyTask(void *task);

static inline u8 task_finished(const void *task)
{
    if (IsTaskDone(task))
        return 1;
    return 0;
}

void *func_080DAE44(void *task)
{
    if (task != 0 && task_finished(task))
    {
        DestroyTask(task);
        return 0;
    }
    return task;
}
