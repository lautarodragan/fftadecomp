typedef unsigned short u16;
typedef unsigned int u32;
struct TaskNode;
extern u32 IsTaskDone(struct TaskNode *);
extern void DestroyTask(struct TaskNode *);

u32 PollDefinitionTaskArray(struct TaskNode **tasks, u16 count)
{
    u32 complete = 1;
    u16 index;
    for (index = 0; index < count; ++index) {
        /* The native sequence forms the byte offset before the base address. */
        u32 slot_offset = index * sizeof(*tasks);
        struct TaskNode **slot = (struct TaskNode **)(slot_offset + (u32)tasks);
        if (*slot != 0) {
            if (IsTaskDone(*slot) != 0) {
                /* The status call may change this slot; release its live value. */
                DestroyTask(*slot);
                *slot = 0;
            } else
                complete = 0;
        }
    }
    return complete;
}
