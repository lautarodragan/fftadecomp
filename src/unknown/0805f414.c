struct PubPanelPrefix {void *group;void *allocation;};
extern struct PubPanelPrefix *gPubPanel;
extern void UpdateTasks(void*);
extern void DestroyFirstTask(void*);
extern void DestroyTaskList(void*);
extern void ReleasePanelAllocation(void*) asm("RetailCall_08022854");
void ClosePubPanelStorage(void) asm("SceneRegisteredRoot_0005F414");
void ClosePubPanelStorage(void)
{
    struct PubPanelPrefix *initial=gPubPanel;
    if(initial) {
        void *allocation=initial->allocation;
        UpdateTasks(initial->group);
        DestroyFirstTask(gPubPanel->group);
        DestroyTaskList(gPubPanel->group);
        ReleasePanelAllocation(allocation);
        gPubPanel=0;
    }
}
