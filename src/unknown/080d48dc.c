#include "ffta/unsigned_types.h"
extern u32 IsTaskStateTwo(void*);
extern void ReleaseTask(void*);

u32 PollStageHandleArray(void **tasks,u32 count_word) __asm__("RemainingBand43_000D48DC");
u32 PollStageHandleArray(void **tasks,u32 count_word)
{
    u32 count=(u16)count_word;
    u32 all_done=1;
    u16 index;
    for(index=0;index<count;index++) {
        u32 offset=(u32)index*4;
        void *task;
        u32 saved_offset;
        task=*(void **)(offset+(u32)tasks);
        /* The first read consumes the ordinal offset before its saved copy. */
        saved_offset=offset;
        if(task) {
            u32 raw=IsTaskStateTwo(task);
            u32 ready;
            if(raw) {
                ready=1;
            } else {
                /* Preserve the original independent zero definition. This
                   initialized raw result is dead after this branch. */
                __asm__("" : "+r"(raw));
                ready=0;
            }
            /* Both are initialized native definitions; preserve numeric bool
               before its branch and the byte offset across the opaque query. */
            __asm__("" : "+r"(ready));
            if(ready) {
                void **slot=(void **)(saved_offset+(u32)tasks);
                ReleaseTask(*slot);
                *slot=0;
            } else {
                all_done=0;
            }
        }
    }
    return all_done;
}
