/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ee15e50544c499f1d3c7656af3908184ba3c83e1
 * Original file: src/080D9B64.c
 * Original SHA-256: 655697039687fd2a6b44ee887677cc92940ecc4dbec1371f88514478dd9b0520
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 * Adaptation: include paths pinned under include/abi/upstream/shubshub/pin-ee15e505.
 * It replaces a local reconstruction that needed register asm pins or empty
 * asm barriers.
 */
#include "abi/upstream/shubshub/pin-ee15e505/ffta.h"

typedef struct {
    u8 state;
} TaskData;

extern u32 func_08005BB0(const void *task);
extern void func_08005B58(void *task);
extern TaskData *func_08005BFC(void *task);

static inline u8 is_finished(const void *task)
{
    return func_08005BB0(task) != 0;
}

/* 080D9B64..080D9B98: 52 bytes. */
void *func_080D9B64(void *task)
{
    if (task != 0) {
        TaskData *data;

        if (is_finished(task)) {
            func_08005B58(task);
            return 0;
        }
        data = func_08005BFC(task);
        data->state = 1;
    }
    return task;
}
