/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ee15e50544c499f1d3c7656af3908184ba3c83e1
 * Original file: src/080E76A4.c
 * Original SHA-256: 5e133d040df9fabcb035a6e09ef46f27fbc9068a76189226a352f55135b284e2
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 * Adaptation: include paths pinned under include/abi/upstream/shubshub/pin-ee15e505.
 * Replaces the earlier mixed C/inline-asm source of this module.
 * Local adaptation: hex dump removed from a comment.
 */
#include "abi/upstream/shubshub/pin-ee15e505/ffta.h"

/* Target: 0x080E76A4..0x080E7B04, 1120 bytes, 457 reachable instructions.
 */

#include "abi/upstream/shubshub/pin-ee15e505/control_flags.h"

typedef struct Descriptor {
    u16 state;
    u16 unknown_02;
    void *object;
    u32 unknown_08;
    u32 unknown_0c;
    u32 unknown_10;
    s16 index;
    u16 option;
    u32 unknown_18;
} Descriptor;

typedef struct LineState {
    s32 x;
    s32 y;
    s32 endX;
    s32 endY;
    s32 stepX;
    s32 stepY;
    s32 deltaX;
    s32 deltaY;
    s32 accumulator;
    s32 error;
    s32 remaining;
} LineState;

typedef struct State {
    s16 x;
    s16 y;
    u8 mode;
    u8 option;
    u8 count;
    u8 counter;
    u8 timer;
    u8 step;
    u8 unknown_0a[2];
    LineState rotation;
    void *children[2];
    u8 unknown_40[12];
    void *particle;
    void *animation;
    void *overlays[5];
    void *overlay_68;
    void *transition;
    void *object;
    void *controller;
} State;

extern const u8 data_0839782C[];
extern const u8 data_088EA1F8[];
extern const u8 data_088EA6F8[];
extern const u8 data_088F4F98[];
extern const s16 data_083978E0[];
extern const u8 data_0894941C[];
extern const u8 data_0894C088[];
extern const u8 data_0894D8DC[];
extern const u8 data_08397A20[];
extern const u8 data_0894AFA0[];
extern const u8 data_0894C0BC[];
extern const u8 data_08949830[];
extern const u8 data_0894C0A4[];
extern const u8 data_088F53DC[];
extern const u8 data_089493BC[];
extern const u8 data_0894C028[];
extern const u8 data_0894D69C[];
extern const u8 data_08397880[];

typedef u32 (*TaskCallback)(void *task, void *descriptor, void *payload);

extern u32 func_080E75B8(void *task, void *descriptor, void *payload);
extern void *CreateTask(TaskCallback callback, u16 payload_size,
                           void *descriptor, void *parent);
extern void *func_080E03F8(void *, const void *, int, int, int, void *);
extern void func_080D38B4(void);
extern void *func_080E05DC(void *);
extern void func_080D45D0(const void *, u8, u8, u8, u8);
extern u8 func_080D8858(void *, int);
extern void InitializeLine(LineState *, s32, s32, s32, s32);
extern void StepLine(LineState *);
extern void func_080D73AC(const void *, u8, u8, s16, s16, u8);
extern void func_080D6E30(const void *, u8, s16, s16, s16, s16, u16);
extern void *func_080D4704(const void *, void *);
extern void *func_080D3E9C(const void *, void *);
extern void SetDisplayMode(u8);
extern void *func_080DFD8C(const void *, u8, u16, u16, void *);
extern u8 func_080D48DC(void **, u16);
extern void func_080D47C8(void *, u16);
extern void *func_080D3F08(void *);
extern void func_080D4938(void **, u16);
extern u16 GetBackgroundDisplayBit(u8);
extern void func_080D7220(const void *, u8, u8, s16, s16, u16);
extern void func_080D3F84(void *, u8, u8);
extern void *func_080D6098(s16, s16, u16, u8, u16, void *, const void *, void *);
extern void *func_080D4774(void *);
extern void *func_080D6134(void *);
extern u8 func_080E0570(void **, u16);
extern void *func_080DD4A4(void *, u8);

int func_080E76A4(void *context, Descriptor *desc, State *state)
{
    Descriptor child;
    int mode;
    u8 i;
    u8 slot;

    switch (desc->state) {
    case 0:
        state->mode = 0;
        if (desc->index == 0x138)
            state->mode = 1;
        state->option = desc->option;
        state->object = desc->object;
        mode = 7;
        if (state->option)
            mode = 0;
        state->transition = func_080E03F8(state->object, data_0839782C, mode, 1, 0, context);
        break;
    case 1:
        func_080D38B4();
        break;
    case 0x100:
        state->transition = func_080E05DC(state->transition);
        if (state->transition)
            break;
        if (state->mode == 1) {
            func_080D45D0(data_088EA1F8, 6, 1, 1, 1);
            func_080D45D0(data_088EA6F8, 7, 1, 1, 1);
        }
        if (state->option) {
            state->timer = 1;
            state->count = func_080D8858(state->object, 0);
            desc->state = 0x103;
            break;
        }
        state->x = 0x78;
        state->y = 0x50;
        InitializeLine(&state->rotation, 0, 0, 0x8000, 0x96);
        func_080D73AC(data_088F4F98, 0, 2, state->x, state->y, 0);
        func_080D6E30(data_088F4F98, 2, state->x, state->y,
                      data_083978E0[state->counter], data_083978E0[state->counter],
                      state->rotation.x);
        /* The ROM loads each resource in its own arm (0x080E7800 and
         * 0x080E7810); the arms share the call at 0x080E7812. */
        if (state->mode == 0)
            state->overlays[0] = func_080D4704(data_0894941C, context);
        else
            state->overlays[0] = func_080D4704(data_0894C088, context);
        state->step = 1;
        state->timer = 0x1B;
        state->animation = func_080D3E9C(data_0894D8DC, context);
        SetDisplayMode(1);
        state->controller = func_080DFD8C(data_08397A20, 2, 4, 0, context);
        if (state->mode == 0)
            state->overlay_68 = func_080D4704(data_0894AFA0, context);
        else
            state->overlay_68 = func_080D4704(data_0894C0BC, context);
        desc->state++;
        break;
    case 0x101:
        func_080D48DC(state->overlays, 5);
        if (state->step <= 6 && state->timer != 0) {
            if (--state->timer == 0) {
                state->step++;
                state->timer = 0x1B;
                /* The scan has no case for five slots in use: it then ends
                 * with i == 5 (0x080E78B2-B4), and the store at
                 * 0x080E78F4-F8 has no test of its own, so it would address
                 * overlay_68. */
                for (i = 0; i < 5; i++) {
                    if (!state->overlays[i])
                        break;
                }
                /* The ROM loads the four resources in four arms (0x080E78CA,
                 * 0x080E78D4, 0x080E78E2 and 0x080E78EC) that share the call
                 * at 0x080E78EE; the handle is read back from the slot at
                 * 0x080E78FA. */
                if (state->step > 5) {
                    if (state->mode == 0)
                        state->overlays[i] = func_080D4704(data_08949830, context);
                    else
                        state->overlays[i] = func_080D4704(data_0894C0A4, context);
                } else {
                    if (state->mode == 0)
                        state->overlays[i] = func_080D4704(data_0894941C, context);
                    else
                        state->overlays[i] = func_080D4704(data_0894C088, context);
                }
                func_080D47C8(state->overlays[i], state->step + 0x70);
            }
        }
        if (state->counter <= 0x94) {
            state->counter++;
            StepLine(&state->rotation);
            func_080D6E30(data_088F4F98, 2, state->x, state->y,
                          data_083978E0[state->counter], data_083978E0[state->counter],
                          state->rotation.x);
        }
        state->animation = func_080D3F08(state->animation);
        if (state->animation)
            break;
        func_080D4938(state->overlays, 5);
        state->x = 0x78;
        state->y = 0x60;
        gDisplayRegisters.display &= ~GetBackgroundDisplayBit(2);
        func_080D7220(data_088F53DC, 1, 3, state->x, state->y, 0);
        SetDisplayMode(0);
        if (state->mode == 0)
            state->overlays[0] = func_080D4704(data_089493BC, context);
        else
            state->overlays[0] = func_080D4704(data_0894C028, context);
        state->animation = func_080D3E9C(data_0894D69C, context);
        func_080D3F84(state->animation, 0xC, 0xFF);
        state->particle = func_080D6098(state->x, state->y, 0, 0, 3, state->unknown_40,
                                        data_08397880, context);
        desc->state++;
        break;
    case 0x102:
        state->overlays[0] = func_080D4774(state->overlays[0]);
        if (state->overlays[0])
            break;
        state->overlay_68 = func_080D4774(state->overlay_68);
        if (state->overlay_68)
            break;
        state->animation = func_080D3F08(state->animation);
        if (state->animation)
            break;
        state->particle = func_080D6134(state->particle);
        if (state->particle)
            break;
        gDisplayRegisters.display &= ~GetBackgroundDisplayBit(3);
        state->timer = 1;
        state->counter = 0;
        state->count = func_080D8858(state->object, 0);
        if (!state->count) {
            desc->state = 0x104;
            break;
        }
        desc->state++;
        break;
    case 0x103:
        func_080E0570(state->children, 2);
        if (--state->timer)
            break;
        slot = state->children[0] != 0;
        child.index = state->counter;
        child.object = func_080DD4A4(state->object, state->counter);
        state->children[slot] = CreateTask(func_080E75B8, 0x20, &child, context);
        state->timer = 0x28;
        state->counter++;
        if (state->counter == state->count)
            desc->state++;
        break;
    case 0x104:
        if (func_080E0570(state->children, 2))
            desc->state = 2;
        break;
    }
    return 0;
}
