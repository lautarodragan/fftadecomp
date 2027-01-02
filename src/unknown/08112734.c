/* Source: shubshub/fftadecomp f6df61ff17768901c47265fab4b261ca541e802c, Parked/08112734/08112734.c; blob 99d72eea49fce7623bdccd231ceffbb065872941.
 * P0 shard7 ASM-free source reuse; original author attribution preserved.
 * Adaptation: pinned local header path and existing export identity only.
 * No ordinary exact credit; full selected range must be freshly verified.
 * Local adaptation: hex dump removed from a comment. */
#include "abi/upstream/shubshub/pin-f6df61ff/ffta.h"
#include "abi/upstream/shubshub/pin-f6df61ff/control_flags.h"

// Target 0x08112734..0x08112A60, 812 bytes including literal pools.

typedef struct {
    u16 phase;
    u16 unknown_02;
    void *argument;
    u8 unknown_08[0xE];
    u16 mode;
} Request;

typedef struct {
    s16 x;
    s16 y;
    u16 width;
    u16 height;
    u8 mode;
    u8 ready;
    u8 unknown_0A[2];
    void *buffer;
    u8 unknown_10[4];
    void *task0;
    void *task1;
    void *task2;
    void *task3;
    void *task4;
    void *task5;
    void *task6;
    void *object;
    void *argument;
    void *task7;
    void *fade;
} State;

typedef struct {
    u16 *width;
    u16 *height;
} Extent;

typedef struct {
    u32 unknown_00;
    void *first;
    void *second;
    Extent *extent;
    u8 unknown_10[4];
    u16 width;
    u16 height;
    u8 unknown_18[4];
} Descriptor;

typedef u32 (*TaskCallback)(void *task, void *request, void *payload);

extern const u8 data_083A31E0[];
extern u8 data_03003862[];
extern u32 func_081112A0(void *task, void *request, void *payload);
extern u32 func_0811166C(void *task, void *request, void *payload);
extern u32 func_08111A5C(void *task, void *request, void *payload);
extern u32 func_081120CC(void *task, void *request, void *payload);
extern u32 func_08112360(void *task, void *request, void *payload);
extern u32 func_08112594(void *task, void *request, void *payload);
extern u32 func_08112A60(void *task, void *request, void *payload);
extern void *func_08005B6C(TaskCallback callback, u16 payload_size,
                         void *descriptor, void *parent);
extern void *func_080E03F8(void *, const void *, u32, u32, u32, void *);
extern void *func_080E05DC(void *);
extern void *func_080E051C(void *);
extern void *func_080DFD68(int, int, void *);
extern void *func_080DFED8(void *);
extern void *func_08115AE4(void *, int, void *);
extern void *func_08115B40(void *);
extern void func_08115ACC(void *);
extern void func_080D38B4(void);
extern void *func_080D3904(void);
extern void func_0801E6F0(s16 *first, s16 *second);
extern void *func_0800A654(u32 size);
extern void func_0800A668(void *allocation);
extern void func_0814186C(const void *source, void *destination, u32 control);
extern void func_0801E2A4(void);
extern void func_0801E610(u8 *first, u8 *second);
extern u16 func_080035A8(u8 index);
extern void func_0801E5E0(s16 x, s16 y);
extern void func_0801B878(void);

u32 AdvanceAuthoredTargetSequence(void *owner, Request *request, State *state)
{
    Descriptor d0;
    Descriptor d1;
    Descriptor d2;
    Descriptor d3;
    Descriptor d4;
    Descriptor d5;
    Descriptor d6;
    Extent extent;
    u32 kind;

    switch (request->phase) {
    case 0:
        state->mode = request->mode;
        state->argument = request->argument;
        kind = 11;
        if (state->mode)
            kind = 0;
        state->object = func_080E03F8(state->argument, data_083A31E0, kind, 7, 0,
                                      owner);
        func_0801E6F0(&state->x, &state->y);
        break;
    case 1:
        func_080D38B4();
        break;
    case 0x100:
        if (state->mode) {
            state->object = func_080E05DC(state->object);
            if (state->object == 0)
                request->phase = 0x109;
        } else {
            state->object = func_080E05DC(state->object);
            if (state->object == 0) {
                state->fade = func_080DFD68(1, 30, owner);
                request->phase++;
            }
        }
        break;
    case 0x101:
        state->fade = func_080DFED8(state->fade);
        if (state->fade == 0) {
            d0.first = &state->ready;
            d0.second = state->unknown_10;
            extent.width = &state->width;
            extent.height = &state->height;
            d0.extent = &extent;
            state->task0 = func_08005B6C(func_081112A0, 0x2C, &d0, owner);
            request->phase++;
        }
        break;
    case 0x102:
        if (state->ready) {
            d1.first = state->unknown_10;
            state->task1 = func_08005B6C(func_0811166C, 0x400, &d1, owner);
            request->phase++;
        }
        break;
    case 0x103:
        state->task0 = func_080E051C(state->task0);
        if (state->task0 == 0) {
            state->task1 = func_080E051C(state->task1);
            if (state->task1 == 0) {
                d2.first = state->unknown_10;
                state->task2 = func_08005B6C(func_08111A5C, 0x330, &d2, owner);
                request->phase++;
            }
        }
        break;
    case 0x104:
        state->task2 = func_080E051C(state->task2);
        if (state->task2 == 0) {
            d3.first = state->unknown_10;
            state->task3 = func_08005B6C(func_081120CC, 0x50, &d3, owner);
            request->phase++;
        }
        break;
    case 0x105:
        state->task3 = func_080E051C(state->task3);
        if (state->task3 == 0) {
            state->buffer = func_0800A654(0xC0);
            func_0814186C(data_03003862, state->buffer, 0x5F);
            func_0814186C(func_080D3904(), data_03003862, 0x5F);
            state->task4 = func_08005B6C(func_08112360, 0x30, &d4, owner);
            request->phase++;
        }
        break;
    case 0x106:
        state->task4 = func_080E051C(state->task4);
        if (state->task4 == 0) {
            d5.width = state->width;
            d5.height = state->height;
            state->task5 = func_08005B6C(func_08112594, 0x2C, &d5, owner);
            request->phase++;
        }
        break;
    case 0x107:
        state->task5 = func_080E051C(state->task5);
        if (state->task5 == 0) {
            d6.first = &state->ready;
            state->task6 = func_08005B6C(func_08112A60, 0x14, &d6, owner);
            request->phase++;
        }
        break;
    case 0x108:
        if (state->ready) {
            u8 first;
            u8 second;

            func_0801E2A4();
            func_0801E610(&first, &second);
            g_control_flags_03000940.display |= func_080035A8(first);
            g_control_flags_03000940.display |= func_080035A8(second);
            func_0801E5E0(state->x, state->y);
            func_0801B878();
            func_08115ACC(state->argument);
            state->fade = func_080DFD68(0, 30, owner);
            func_0814186C(state->buffer, data_03003862, 0x5F);
            func_0800A668(state->buffer);
            request->phase++;
        }
        break;
    case 0x109:
        state->fade = func_080DFED8(state->fade);
        if (state->fade == 0) {
            state->task6 = func_080E051C(state->task6);
            if (state->task6 == 0) {
                state->task7 = func_08115AE4(state->argument, 2, owner);
                request->phase++;
            }
        }
        break;
    case 0x10A:
        state->task7 = func_08115B40(state->task7);
        if (state->task7 == 0)
            request->phase = 2;
        break;
    }
    return 0;
}
