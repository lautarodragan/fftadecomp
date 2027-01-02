/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ee15e50544c499f1d3c7656af3908184ba3c83e1
 * Original file: src/08126118.c
 * Original SHA-256: 5acbc63b7fc94cb2928421c48947cfa5aea1c207b9309bcff17bf41e319f6c20
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 * Adaptation: include paths pinned under include/abi/upstream/shubshub/pin-ee15e505.
 * Replaces the earlier mixed C/inline-asm source of this module.
 */
#include "abi/upstream/shubshub/pin-ee15e505/ffta.h"
#include "abi/upstream/shubshub/pin-ee15e505/control_flags.h"

// Target: complete [0x08126118, 0x0812638C), 628 bytes, 247 instructions.
// These local views describe accessed fields, not complete object extents.

typedef struct RequestNode08126118 {
    u8 status;
    u8 kind;
    u8 unknown_02[2];
    u32 first;
    u32 second;
    u32 control;
    u8 unknown_10[8];
    struct RequestNode08126118 *next;
} RequestNode08126118;

typedef struct {
    u16 *control;
    u16 *horizontal_offset;
    u16 *vertical_offset;
    u8 width;
    u8 height;
    u8 *tiles;
    void *destination;
} DisplayRecord08126118;

typedef struct {
    u16 unknown_00;
    u8 count;
    u8 index;
} TableSlot08126118;

typedef struct {
    u8 unknown_00[6];
    u8 active;
} Owner08126118;

typedef struct {
    u16 phase;
    u8 unknown_02[2];
    Owner08126118 *owner;
    u8 unknown_08[12];
    u16 first;
    u16 second;
} Task08126118;

typedef struct {
    Owner08126118 *owner;
    u8 unknown_04[4];
    void *window;
    u8 timer;
    u8 first;
    u8 second;
    u8 unknown_0F;
    RequestNode08126118 clear_main;
    RequestNode08126118 clear_sub;
    RequestNode08126118 fill_sub;
} State08126118;

typedef void (*BufferInitializer08126118)(void *destination, u32 size);

extern BufferInitializer08126118 const gClearBytes[];
extern u8 data_030039A0[];
extern DisplayRecord08126118 gBackground2;
extern DisplayRecord08126118 gBackground3;
extern TableSlot08126118 data_03002710;
extern TableSlot08126118 gVBlankRoutine2;
extern u8 data_06005000[];
extern u8 data_06005800[];
extern u8 data_06008000[];

extern void QueueDmaFill16(RequestNode08126118 *entry, u16 first, void *second, u16 count);
extern void QueueDmaFill32(RequestNode08126118 *entry, u32 first, void *second, u16 count);
extern void PauseRoutine(TableSlot08126118 *table, u8 index);
extern void StartDialog(void *, u32, u32, void *, void *, u32, u32,
                          u32, u32, u32);
extern u16 UpdateDialog(void);
extern void SetDialogConfirmKeys(u16 value);
extern void StopBackdrop(void);
extern void SetUpBackground(u8, u8, u8, s16, s16, void *, void *);
extern void func_0802292C(u32 value);
extern void func_080231C0(void);
extern void *AllocateForScene(u32 size);
extern void FreeForScene(void *object);
extern void func_0814224C(void *destination, u32 size,
                          BufferInitializer08126118 initializer);
extern void m4aMPlayAllStop(void);
extern void m4aSoundVSyncOff(void);
extern void StopAllPaletteEffects(void);

s32 UpdateGameOver(void *context, Task08126118 *task, State08126118 *state)
{
    BufferInitializer08126118 const *callbacks;

    switch (task->phase) {
    case 1:
        if (state->window) {
            FreeForScene(state->window);
            state->window = 0;
        }
        break;
    case 0:
        state->owner = task->owner;
        state->first = task->first;
        state->second = task->second;
        StopBackdrop();
        m4aMPlayAllStop();
        StopAllPaletteEffects();
        func_0802292C(2);
        callbacks = gClearBytes;
        func_0814224C(data_030039A0, 0x20, callbacks[0]);
        QueueDmaFill32(&state->fill_sub, 0x11111111, gBackground3.tiles + 0x20, 8);
        QueueDmaFill16(&state->clear_sub, 0, gBackground3.destination, 0x280);
        gDisplayRegisters.bldcnt_lo |= 0xff;
        gDisplayRegisters.bldcnt_hi = 0;
        gDisplayRegisters.bldy_lo = 0x10;
        break;
    case 0x100:
        QueueDmaFill16(&state->clear_main, 0, gBackground2.destination, 0x280);
        state->timer = 8;
        gDisplayRegisters.display |= 0xC00;
        gDisplayRegisters.display &= 0x8CFF;
        gDisplayRegisters.bldcnt_lo = 0;
        gDisplayRegisters.bldcnt_hi = 0;
        gDisplayRegisters.bldy_lo = 0;
        PauseRoutine(&data_03002710, 0);
        PauseRoutine(&data_03002710, 3);
        PauseRoutine(&data_03002710, 4);
        PauseRoutine(&data_03002710, 2);
        PauseRoutine(&data_03002710, 5);
        PauseRoutine(&data_03002710, 6);
        PauseRoutine(&data_03002710, 7);
        gVBlankRoutine2.index = 0;
        PauseRoutine(&gVBlankRoutine2, 0);
        SetUpBackground(2, 0, 0, 0, 0, data_06008000, data_06005800);
        SetUpBackground(3, 0, 0, 0, 0, data_06008000, data_06005000);
        task->phase = 0x101;
        break;
    case 0x101:
        if (state->timer == 0 || --state->timer == 0)
            task->phase = 0x102;
        break;
    case 0x102:
        state->window = AllocateForScene(0xA04);
        StartDialog(state->window, 1, 0x24, &gBackground2, &gBackground3,
                      2, 2, 0x18, 4, 0x3a0);
        SetDialogConfirmKeys(2);
        task->phase = 0x103;
        break;
    case 0x103:
        if (UpdateDialog()) {
            m4aSoundVSyncOff();
            m4aMPlayAllStop();
            state->timer = 0x40;
            task->phase = 0x104;
        }
        break;
    case 0x104:
        if (state->timer == 0 || --state->timer == 0) {
            FreeForScene(state->window);
            state->window = 0;
            task->phase = 0x105;
        }
        break;
    case 0x105:
        func_080231C0();
        state->owner->active = 1;
        task->phase = 3;
        break;
    }
    return 0;
}
