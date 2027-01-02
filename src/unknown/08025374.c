typedef signed short s16;
typedef unsigned char u8;
struct TaskGroup;
struct ManagedResultContextView {
    s16 result;
    u8 ready;
    u8 unknown_03[29];
    struct TaskGroup *group;
    void *allocation;
};
extern struct ManagedResultContextView *gCurrentManagedResult;
extern void UpdateTasks(struct TaskGroup *group);
extern void DestroyFirstTask(struct TaskGroup *group);
extern void DestroyTaskList(struct TaskGroup *group);
extern void ReleaseGlobalPoolAllocation(void *allocation);

void ReleaseCurrentManagedResultContext(void) __asm__("SceneRegisteredRoot_00025374");
void ReleaseCurrentManagedResultContext(void)
{
    if (gCurrentManagedResult != 0) {
        void *allocation = gCurrentManagedResult->allocation;
        /* Callback effects require the current record to be reloaded after each helper. */
        UpdateTasks(gCurrentManagedResult->group);
        DestroyFirstTask(gCurrentManagedResult->group);
        DestroyTaskList(gCurrentManagedResult->group);
        gCurrentManagedResult->group = 0;
        ReleaseGlobalPoolAllocation(allocation);
        gCurrentManagedResult = 0;
    }
}
