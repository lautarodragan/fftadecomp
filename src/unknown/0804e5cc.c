/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ece7856b4816550174d46a7e6e9b246a5a70a54c
 * Original file: src/0804E5CC.c
 * Original SHA-256: cc6351d22b6612b95a1ad57fbbdae2eff90002472960b73ab3b7e8252cd46492
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred. Local verification recorded in data/upstream-imports.json.
 */
#include "abi/interfaces/08001fec_bindings.h"

typedef union {
    const void *pointer;
    u32 identifier;
} MenuResource;

typedef struct {
    u8 unknown_00[0x10];
    MenuResource resource;
} MenuData;

typedef struct {
    MenuData *data;
    u16 flags;
    s16 selection;
    u8 slot;
    u8 active;
    u8 unknown_0A[0x22];
    void *window;
} MenuState;

typedef struct {
    u16 code;
    u8 unknown_02[0x12];
    u16 slot;
} MenuEvent;

typedef struct {
    const void *resource;
    u8 unknown_04[8];
    u16 identifier;
    u16 unknown_0E;
    u8 selection;
    u8 count;
    u8 mode;
} ChoiceState;

extern MenuData *data_0201F548;
extern ChoiceState gTextContext;
extern void *AllocateTaskMemory(u32 size);
extern void FreeTaskMemory(void *allocation);
extern void func_08050E94(MenuState *state);
extern u16 UpdateDialog(void);
extern u8 func_0804F3B4(MenuState *state);
extern void func_0804F470(MenuState *state);

/* Complete [0x0804E5CC, 0x0804E6EC): 288 bytes, 117 reachable Thumb instructions. */
u32 func_0804E5CC(void *context, MenuEvent *event, MenuState *state)
{
    switch (event->code) {
    case 1:
        if (state->window) {
            FreeTaskMemory(state->window);
            state->window = 0;
        }
        break;
    case 0:
        state->slot = event->slot;
        state->data = data_0201F548;
        if (gTextContext.mode == 3) {
            gTextContext.resource = 0;
            gTextContext.identifier = state->data->resource.identifier;
            gTextContext.selection = 0;
            gTextContext.count = 1;
        } else {
            gTextContext.resource = state->data->resource.pointer;
            gTextContext.selection = 0;
            gTextContext.count = 4;
        }
        break;
    case 0x100:
        state->window = AllocateTaskMemory(0x794);
        func_08050E94(state);
        event->code = 0x103;
        break;
    case 0x103:
        if (UpdateDialog()) {
            if (state->flags & 0x40) {
                state->active = 0;
                event->code = 0x102;
            } else {
                state->active = 1;
                event->code = 0x104;
            }
        }
        break;
    case 0x105:
        if (state->flags & 0x80) {
            state->flags &= ~0x80;
            event->code = 3;
        }
        break;
    case 0x104:
        if (func_0804F3B4(state))
            event->code = 0x103;
        break;
    case 0x102:
        FreeTaskMemory(state->window);
        state->window = 0;
        state->selection = -2;
        event->code = 0x105;
        break;
    }
    func_0804F470(state);
    return 0;
}
