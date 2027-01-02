/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ee15e50544c499f1d3c7656af3908184ba3c83e1
 * Original file: src/08121908.c
 * Original SHA-256: 320548e02d09c4d7e5a0aa3d0de5ce1523aaa729fb280671c1a1a55aceb2b47c
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 * Adaptation: include paths pinned under include/abi/upstream/shubshub/pin-ee15e505.
 * It replaces a local reconstruction that needed register asm pins or empty
 * asm barriers.
 */
#include "abi/upstream/shubshub/pin-ee15e505/ffta.h"

typedef struct {
    u8 unknown_00[0x2192];
    u16 current;
    u16 queued[4];
    u8 count;
} QueueState08121908;

typedef struct {
    void *manager;
    void *allocation;
    void *task;
    u8 action;
} ScriptContext08121908;

typedef struct {
    u8 unknown_00;
    u8 active;
} ModeState08121908;

extern QueueState08121908 g_state_02000000;
extern ScriptContext08121908 *gStoryScene;
extern ModeState08121908 gTitleResult;
extern void StartQueuedStoryScene(void);
extern u8 IsStorySceneRunning_Maybe(void);
extern void CreateSceneHeap(void);
extern void CreateScene(void);
extern void *StartScene(u16 event);
extern void UpdateTasks(void *manager);
extern u32 UpdateSceneWalkers(void);
extern void ReleaseSceneWalkers(void);
extern void RemoveAllSceneThreads(void);
extern void EndStoryScene_Maybe(void);
extern u8 TakeNextScene(void);
extern void FinishStoryScene(void);
extern void ReleaseScene(void);
extern void ReleaseSceneHeap(void);

/* Complete [0x08121908, 0x081219F4): 236 bytes, 70 instructions. */
void UpdateStoryScene(void *task, u8 *state)
{
    switch (*state) {
    case 0:
        if (g_state_02000000.count != 0)
            StartQueuedStoryScene();
        *state = 1;
        break;
    case 1:
        if (IsStorySceneRunning_Maybe()) {
            CreateSceneHeap();
            CreateScene();
            gStoryScene->task = StartScene(g_state_02000000.current);
            gTitleResult.active = 1;
            *state = 2;
        }
        break;
    case 2:
        if (gStoryScene->action != 0)
            *state = 3;
        UpdateTasks(gStoryScene->manager);
        UpdateSceneWalkers();
        break;
    case 3:
        UpdateTasks(gStoryScene->manager);
        ReleaseSceneWalkers();
        RemoveAllSceneThreads();
        *state = 4;
        break;
    case 4:
        gTitleResult.active = 0;
        EndStoryScene_Maybe();
        TakeNextScene();
        FinishStoryScene();
        ReleaseScene();
        ReleaseSceneHeap();
        *state = 1;
        break;
    }
}
