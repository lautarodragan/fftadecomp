/* 0x08125884 StopAllSceneThreads */
typedef unsigned int u32;
typedef signed int s32;
extern u32 GetSceneThread(s32);
extern void RemoveSceneTask(u32);
extern void SetSceneThread(s32, u32);
void StopAllSceneThreads(void);
void StopAllSceneThreads(void)
{
    s32 index = 0;
    do {
        u32 handle = GetSceneThread(index);
        if (handle) {
            RemoveSceneTask(handle);
            SetSceneThread(index, 0);
        }
        index++;
    } while (index <= 15);
}
