/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ee15e50544c499f1d3c7656af3908184ba3c83e1
 * Original file: src/08121A48.c
 * Original SHA-256: eea75a1bd4236d845ff2123c068cbe8e18f57f35c0aa0e0fca63bd595969812f
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 * Adaptation: include paths pinned under include/abi/upstream/shubshub/pin-ee15e505.
 * It replaces a local reconstruction that needed register asm pins or empty
 * asm barriers.
 * Local adaptation: hex dump removed from a comment.
 */
#include "abi/upstream/shubshub/pin-ee15e505/ffta.h"

/* 0x08121A48..0x08121B64: 284 bytes.
 */

typedef struct {
    u8 unknown_00[0x2190];
    u8 value_2190;
    u8 value_2191;
} State08121A48;

typedef struct {
    void *manager;
    void *allocation;
    void *task;
    u8 action;
} ScriptContext08121A48;

typedef struct {
    u8 mode;
    u8 unknown_01[0x93];
    u16 flags;
} ModeState08121A48;

extern State08121A48 g_state_02000000;
extern ScriptContext08121A48 *gStoryScene;
extern ModeState08121A48 gTitleResult;
extern void func_080C9574(u16 bitIndex, u16 enabled);
extern void func_080C95C0(u16 index, u32 value);
extern void ReleaseBattleAfterScene(void);
extern void func_0802B5A8(u32 value);
extern void *func_08096D7C(void);
extern void func_0809A260(void *object, u32 value);
extern void SetAllTeamsStance(void);
extern void func_08022A9C(void);
extern void QueueStoryScene(u16 event);
extern void StartQueuedStoryScene(void);

/* Complete [0x08121A48, 0x08121B64): 284 bytes. */
void FinishStoryScene(void)
{
    switch (gStoryScene->action) {
    case 13:
        func_080C9574(0x44, 1);
        gTitleResult.mode = 0x12;
        break;
    case 2:
        ReleaseBattleAfterScene();
        gTitleResult.mode = 9;
        break;
    case 4:
        func_0802B5A8(0);
        gTitleResult.flags &= ~1;
        gTitleResult.flags |= 4;
        gTitleResult.mode = 0;
        break;
    case 8:
        func_0809A260(func_08096D7C(), 1);
        SetAllTeamsStance();
        gTitleResult.mode = 0;
        break;
    case 1:
        gTitleResult.mode = 0;
        break;
    case 5:
    case 7:
        g_state_02000000.value_2191 = g_state_02000000.value_2190;
        gTitleResult.mode = 0x12;
        break;
    case 12:
        func_080C95C0(8, 1);
        func_08022A9C();
        QueueStoryScene(0xA2);
        StartQueuedStoryScene();
        gTitleResult.flags |= 0x100;
        break;
    }
    gStoryScene->action = 0;
}
