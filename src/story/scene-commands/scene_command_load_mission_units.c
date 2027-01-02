/* 0x08123670 SceneCommandLoadMissionUnits */
/* Method-local interface declarations from the frozen build. */
typedef unsigned short u16;
extern unsigned int GetCurrentMission(void);
extern void *GetContentContext(void);
extern void ApplySelectionToContext(u16,void *);

unsigned int SceneCommandLoadMissionUnits(void)
{
    u16 index = GetCurrentMission();
    ApplySelectionToContext(index,GetContentContext());
    return 272;
}
