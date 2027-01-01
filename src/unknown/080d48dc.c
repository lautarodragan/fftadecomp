#include "ffta/unsigned_types.h"
extern u32 IsTaskStateTwo(void*);
extern void ReleaseTask(void*);

u32 PollStageHandleArray(void **tasks,u32 count_word) __asm__("RemainingBand43_000D48DC");
static inline u8 IsTaskReady(void *task)
{
    if (IsTaskStateTwo(task))
        return 1;
    return 0;
}
u32 PollStageHandleArray(void **tasks,u32 count_word)
{
    u16 count = count_word;
    u32 all_done = 1;
    u16 index;

    for (index = 0; index < count; index++) {
        if (tasks[index]) {
            if (IsTaskReady(tasks[index])) {
                ReleaseTask(tasks[index]);
                tasks[index] = 0;
            } else {
                all_done = 0;
            }
        }
    }
    return all_done;
}
