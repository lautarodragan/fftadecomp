#include "ffta/types.h"

typedef struct {
    s16 state;
} Payload080D64CC;

extern void *GetTaskCallback(void *task);
extern Payload080D64CC *GetTaskData(void *task);
extern u16 GetTaskState(void *task);
extern void func_080D5128(void);
extern void func_080D5594(void);
extern void func_080D5A60(void);

/* Like func_080D6420, for payload state 4 / task state 0x104. */
u32 func_080D64CC(void *task)
{
    void *callback = GetTaskCallback(task);

    if (callback == func_080D5128 || callback == func_080D5594) {
        if (GetTaskData(task)->state == 4)
            return 1;
    } else if (callback == func_080D5A60) {
        if (GetTaskState(task) == 0x104)
            return 1;
    }
    return 0;
}
