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
extern ScriptContext08121908 *data_020159CC;
extern ModeState08121908 gTitleResult;
extern void StartQueuedStoryScene(void);
extern u8 IsStorySceneRunning_Maybe(void);
extern void func_08121E48(void);
extern void func_08121E9C(void);
extern void *func_0812237C(u16 event);
extern void UpdateTasks(void *manager);
extern u32 func_08121C38(void);
extern void func_08121C18(void);
extern void func_08121F80(void);
extern void EndStoryScene_Maybe(void);
extern u8 func_08121F38(void);
extern void func_08121A48(void);
extern void func_08121EF0(void);
extern void func_08121E74(void);

/* Complete [0x08121908, 0x081219F4): 236 bytes, 70 instructions. */
void func_08121908(void *task, u8 *state)
{
    switch (*state) {
    case 0:
        if (g_state_02000000.count != 0)
            StartQueuedStoryScene();
        *state = 1;
        break;
    case 1:
        if (IsStorySceneRunning_Maybe()) {
            func_08121E48();
            func_08121E9C();
            data_020159CC->task = func_0812237C(g_state_02000000.current);
            gTitleResult.active = 1;
            *state = 2;
        }
        break;
    case 2:
        if (data_020159CC->action != 0)
            *state = 3;
        UpdateTasks(data_020159CC->manager);
        func_08121C38();
        break;
    case 3:
        UpdateTasks(data_020159CC->manager);
        func_08121C18();
        func_08121F80();
        *state = 4;
        break;
    case 4:
        gTitleResult.active = 0;
        EndStoryScene_Maybe();
        func_08121F38();
        func_08121A48();
        func_08121EF0();
        func_08121E74();
        *state = 1;
        break;
    }
}
