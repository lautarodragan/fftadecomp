/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ee15e50544c499f1d3c7656af3908184ba3c83e1
 * Original file: src/08120724.c
 * Original SHA-256: 07e8bdac9c50bc5411ef2799384f4f8dd3660631620472fe13fee20a6aa8396c
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 * Adaptation: include paths pinned under include/abi/upstream/shubshub/pin-ee15e505.
 * It replaces a local reconstruction that needed register asm pins or empty
 * asm barriers.
 */
#include "abi/upstream/shubshub/pin-ee15e505/ffta.h"
#include "abi/upstream/shubshub/pin-ee15e505/control_flags.h"

// 08120724: complete 420-byte target [0x08120724, 0x081208C8), including its literal pools.

typedef struct Task Task;

typedef struct {
    u16 phase;
    u16 unknown_02;
    void *argument;
    u32 value;
    u32 flags;
    u32 unknown_10;
    s16 selector;
    u16 option;
    u16 resource;
    u16 unknown_1a;
} TaskRequest;

typedef struct {
    u8 unknown_00[8];
    Task *fade;
    Task *first;
    Task *second;
} State;

typedef int (*TaskCallback)(Task *, TaskRequest *, void *);
extern Task *CreateTask(TaskCallback callback, u16 size,
                          TaskRequest *request, Task *parent);
extern u16 *GetTaskData(Task *task);
extern int GetBackgroundDisplayBit(int);
extern void func_080D4020(void);
extern void func_080D3AC0(u8 enabled);
extern void func_080D35D8(void);
extern Task *func_080E051C(Task *task);
extern int func_0811EF58(Task *, TaskRequest *, void *);
extern int func_0811F5E0(Task *, TaskRequest *, void *);
extern int func_081204A8(Task *, TaskRequest *, void *);
extern u16 gPaletteBuffer[];

static inline u8 IsSet(u16 value)
{
    if (value)
        return 1;
    return 0;
}

int func_08120724(Task *parent, TaskRequest *request, State *state)
{
    TaskRequest fade;
    TaskRequest child;

    switch (request->phase) {
    case 0:
        gDisplayRegisters.display &= ~GetBackgroundDisplayBit(0);
        gDisplayRegisters.display &= ~GetBackgroundDisplayBit(1);
        gDisplayRegisters.display &= ~GetBackgroundDisplayBit(2);
        gDisplayRegisters.display &= ~GetBackgroundDisplayBit(3);
        func_080D4020();
        gPaletteBuffer[0] = 0;
        func_080D3AC0(0);
        break;
    case 1:
        func_080D35D8();
        break;
    case 0x100:
        state->fade = CreateTask(func_0811EF58, 0x7C, &fade, parent);
        request->phase++;
        break;
    case 0x101:
        if (IsSet(*GetTaskData(state->fade) &= 1)) {
            *GetTaskData(state->fade) &= 0x7FFF;
            request->phase++;
        }
        break;
    case 0x102:
        if (state->first == 0 && IsSet(*GetTaskData(state->fade) &= 2))
            state->first = CreateTask(func_0811F5E0, 0x2C, &child, parent);
        state->fade = func_080E051C(state->fade);
        if (state->fade == 0)
            request->phase++;
        break;
    case 0x103:
        if (state->second == 0 && IsSet(*GetTaskData(state->first) &= 2))
            state->second = CreateTask(func_081204A8, 0x44, &child, parent);
        state->first = func_080E051C(state->first);
        if (state->first == 0)
            request->phase++;
        break;
    case 0x104:
        state->second = func_080E051C(state->second);
        if (state->second == 0)
            request->phase++;
        break;
    case 0x105:
        request->phase = 2;
        break;
    }
    return 0;
}
