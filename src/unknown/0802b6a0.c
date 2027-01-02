struct TaskGroup;
struct TaskNode;
struct UnitTaskContextView {
    struct TaskGroup *group;
    void *allocation;
    struct TaskNode *primary;
    struct TaskNode *secondary;
};
extern struct UnitTaskContextView *gCurrentUnitTasks;
extern void UpdateTasks(struct TaskGroup *group);
extern void DestroyTaskIn(struct TaskGroup *group, struct TaskNode *node);
extern void DestroyTaskList(struct TaskGroup *group);
extern void ReleaseGlobalPoolAllocation(void *allocation);

void ReleaseCurrentUnitTaskContext(void) __asm__("SceneRegisteredRoot_0002B6A0");
void ReleaseCurrentUnitTaskContext(void)
{
    if (gCurrentUnitTasks != 0) {
        void *allocation = gCurrentUnitTasks->allocation;
        /* This is a final scheduler pass, so subsequent fields must be reloaded. */
        UpdateTasks(gCurrentUnitTasks->group);
        if (gCurrentUnitTasks->primary != 0)
            DestroyTaskIn(gCurrentUnitTasks->group, gCurrentUnitTasks->primary);
        if (gCurrentUnitTasks->secondary != 0)
            DestroyTaskIn(gCurrentUnitTasks->group, gCurrentUnitTasks->secondary);
        DestroyTaskList(gCurrentUnitTasks->group);
        gCurrentUnitTasks->group = 0;
        ReleaseGlobalPoolAllocation(allocation);
        gCurrentUnitTasks = 0;
    }
}
