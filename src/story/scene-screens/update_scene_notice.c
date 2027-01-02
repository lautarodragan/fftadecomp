/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ee15e50544c499f1d3c7656af3908184ba3c83e1
 * Original file: src/08125FA8.c
 * Original SHA-256: 2593bdcaf6cdf5e528b6e12602fc9846c59f82324b24448bd5f081df673afdef
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 * Adaptation: include paths pinned under include/abi/upstream/shubshub/pin-ee15e505.
 * It replaces a local reconstruction that needed register asm pins or empty
 * asm barriers.
 */
#include "abi/upstream/shubshub/pin-ee15e505/control_flags.h"

/* Complete target [0x08125FA8, 0x08126118): 368 bytes, 153 instructions.
 * The 0x50-byte snapshot at state+0x64 is a byte copy of the control block
 * at 0x03000940; only the two members restored from it are named. */
typedef struct {
    u8 unknown_00[6];
    u8 complete;
} Owner08125FA8;

typedef struct {
    u16 phase;
    u16 unknown_02;
    Owner08125FA8 *owner;
    u8 unknown_08[0xC];
    u16 kind;
    u16 variant;
} Request08125FA8;

typedef struct {
    u16 display;
    u8 unknown_02[0x48];
    u8 bldcnt_lo;
    u8 unknown_4B[5];
} SavedControl08125FA8;

typedef struct {
    Owner08125FA8 *owner;
    u8 unknown_04[4];
    void *window;
    u8 timer;
    u8 kind;
    u8 variant;
    u8 unknown_0F[0x55];
    SavedControl08125FA8 saved_control;
} State08125FA8;

extern u8 gBackground2[];
extern u8 gBackground3[];
extern void *AllocateForScene(u32 size);
extern void FreeForScene(u8 *object);
extern void *memcpy(void *, const void *, u32);
extern void StartDialog(void *, u32, u32, void *, void *, u32, u32,
                          u32, u32, u32);
extern void SetDialogConfirmKeys(u16);
extern u16 UpdateDialog(void);

u32 UpdateSceneNotice(void *task, Request08125FA8 *request, State08125FA8 *state)
{
    switch (request->phase) {
    case 1:
        if (state->window) {
            FreeForScene(state->window);
            state->window = 0;
        }
        break;
    case 0: {
        __typeof__(gDisplayRegisters) *control;

        state->owner = request->owner;
        state->kind = request->kind;
        state->variant = request->variant;
        state->timer = 0;
        control = &gDisplayRegisters;
        memcpy(&state->saved_control, control, 0x50);
        control->display |= 0xC00;
        control->bldcnt_lo &= ~0x1C;
        break;
    }
    case 0x100:
        state->window = AllocateForScene(0xA04);
        switch (state->kind) {
        case 1:
            StartDialog(state->window, 1, state->variant, gBackground2,
                          gBackground3, 2, 2, 24, 4, 0x3A0);
            SetDialogConfirmKeys(2);
            break;
        case 2:
            StartDialog(state->window, 2, state->variant, gBackground2,
                          gBackground3, 2, 2, 24, 0, 0x3A0);
            SetDialogConfirmKeys(2);
            break;
        }
        request->phase = 0x101;
        break;
    case 0x101:
        if (UpdateDialog())
            request->phase = 0x102;
        break;
    case 0x102:
        if (state->timer && --state->timer)
            break;
        FreeForScene(state->window);
        state->window = 0;
        request->phase = 0x103;
        break;
    case 0x103:
        gDisplayRegisters.display = state->saved_control.display;
        gDisplayRegisters.bldcnt_lo = state->saved_control.bldcnt_lo;
        state->owner->complete = 1;
        request->phase = 3;
        break;
    }
    return 0;
}
