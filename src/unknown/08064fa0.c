#include "engine/tasks/task_tree.h"
/* Real5954 copies seven words, then overwrites event code0 before callback.
 * Only the halfword at20 is initialized here; do not invent zeroed fields.
 */
struct ChoiceTaskEvent {
    u32 words0_19[5];
    u16 mode;
    u8 unspecified22_27[6];
};
typedef char ChoiceEventSize28[(sizeof(struct ChoiceTaskEvent) == 28) ? 1 : -1];
extern TaskGroup **gChoiceOwner;
extern void StandardChoiceCallback(TaskNode *, u16 *, void *);
extern void Mode4ChoiceCallback(TaskNode *, u16 *, void *);
extern void Mode9Or10ChoiceCallback(TaskNode *, u16 *, void *);
extern void Mode11ChoiceCallback(TaskNode *, u16 *, void *);
extern TaskNode *CreateTaskIn(TaskGroup *, TaskCallback, u32, const u32 *, TaskNode *);

TaskNode *RemainingCore48_00064FA0(u8 mode)
{
    struct ChoiceTaskEvent event;
    event.mode = mode;
    switch (mode) {
    case 9:
    case 10:
        return CreateTaskIn(*gChoiceOwner, Mode9Or10ChoiceCallback, 52,
                                (const u32 *)&event, 0);
    case 11:
        return CreateTaskIn(*gChoiceOwner, Mode11ChoiceCallback, 16,
                                (const u32 *)&event, 0);
    case 4:
        return CreateTaskIn(*gChoiceOwner, Mode4ChoiceCallback, 220,
                                (const u32 *)&event, 0);
    default:
        return CreateTaskIn(*gChoiceOwner, StandardChoiceCallback, 220,
                                (const u32 *)&event, 0);
    }
}
