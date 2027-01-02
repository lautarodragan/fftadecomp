/* Method-local interface declarations from the frozen build. */
typedef unsigned short u16;
extern unsigned int GetCurrentMission(void);
extern void *GetContentContext(void);
extern void ApplySelectionToContext(u16,void *);

unsigned int ApplyCurrentSelectionToSceneContext(void)
{
    u16 index = GetCurrentMission();
    ApplySelectionToContext(index,GetContentContext());
    return 272;
}
