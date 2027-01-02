#include "ffta/types.h"

typedef struct {
    s16 state;
} Payload080D6420;

extern void *GetTaskCallback(void *task);
extern Payload080D6420 *GetTaskData(void *task);
extern u16 GetTaskState(void *task);
extern void func_080D5128(void);
extern void func_080D5594(void);
extern void func_080D5A60(void);

/* Whether the task (running func_080D5128 / func_080D5594 / func_080D5A60)
 * has reached its state 2 (resp. task state 0x103). */
u32 func_080D6420(void *task)
{
    void *callback = GetTaskCallback(task);

    if (callback == func_080D5128 || callback == func_080D5594) {
        if (GetTaskData(task)->state == 2)
            return 1;
    } else if (callback == func_080D5A60) {
        if (GetTaskState(task) == 0x103)
            return 1;
    }
    return 0;
}
