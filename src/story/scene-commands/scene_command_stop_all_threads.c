/* 0x08122BEC SceneCommandStopAllThreads */
typedef unsigned int u32;
extern void StopAllSceneThreads(void *, const void *);
u32 SceneCommandStopAllThreads(void *context, const void *command);
u32 SceneCommandStopAllThreads(void *context, const void *command)
{
    StopAllSceneThreads(context, command);
    return 272;
}
