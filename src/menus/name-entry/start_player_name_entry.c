/* 0x0812B208 StartPlayerNameEntry */
#include "engine/tasks/task_tree.h"
struct NameEditorEvent {
    u32 unassigned_00;
    u8 *caller;
    u32 unassigned_08[3];
    u16 name_kind;
    u16 unassigned_22;
    u32 unassigned_24;
};
typedef char EventExtent[sizeof(struct NameEditorEvent)==28?1:-1];
extern u32 UpdateNameEntry(TaskNode *,u16 *,void *);
extern TaskNode *AddSceneTask(TaskCallback,u16,const u32 *,TaskNode *);
void StartPlayerNameEntry(u8 *caller)
{
    struct NameEditorEvent event;
    caller[6]=0;
    event.caller=caller;
    event.name_kind=1;
    /* The native event leaves the other transport bytes unspecified. */
    AddSceneTask((TaskCallback)UpdateNameEntry,820,(const u32 *)&event,(TaskNode *)0);
}
