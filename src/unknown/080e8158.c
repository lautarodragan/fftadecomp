/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ee15e50544c499f1d3c7656af3908184ba3c83e1
 * Original file: src/080E8158.c
 * Original SHA-256: de69e6b548dce0a3f1a63ea4d223bc587fd90675d74f348ffa488d6b06e3b770
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 * Adaptation: include paths pinned under include/abi/upstream/shubshub/pin-ee15e505.
 * It replaces a local reconstruction that needed register asm pins or empty
 * asm barriers.
 * Local adaptation: hex dump removed from a comment.
 */
/* 0x080E8158, 556 owned bytes.
 */
#include "abi/upstream/shubshub/pin-ee15e505/ffta.h"

typedef struct CallbackDescriptor {
    u16 phase;
    u8 unknown_02[2];
    void *object;
    u8 unknown_08[12];
    u16 selector;
    u16 flags;
} CallbackDescriptor;

typedef struct SelectorPollState {
    u8 selector;
    u8 flags;
    s16 position_x;
    s16 position_y;
    u8 unknown_06[2];
    void *wrapper;
    void *underlying;
    void *resource;
    u8 unknown_14[12];
    void *coordinate_task;
    void *sequence_task;
    void *single_task;
    void *wrapper_task;
    void *record_task;
} SelectorPollState;

extern const u16 data_08397F6C[];
extern const void *const data_08397F3C[];
extern const u16 data_08397F48[];
extern const u8 data_08397F38[];
extern const void *const data_08397F2C[];
extern const void *const data_08397F60[];
extern const void *const data_08397F50[];
extern const u8 data_08397F5C[];
extern const void *const data_08397FB0[];
extern const u8 data_08397F78[];
extern const u8 data_08397F8C[];

void *func_080DD748(void *wrapper, s16 *position_x, s16 *position_y,
                   s16 *position_z);
u32 func_080DD73C(void *underlying);
void func_080D49FC(u8 first, u8 second, u16 third, s16 position_x,
                   s16 position_y);
void *func_080D4B64(u8 first, const void *record, u16 value, u8 mode);
u16 GetBackgroundDisplayBit(u8 index);
void *func_080D6098(s16 position_x, s16 position_y, s16 position_z,
                   u8 mode, u16 count, void *output, const void *record,
                   void *parent);
void *func_080D3E9C(const void *record, void *parent);
void *func_080D4724(const void *record, void *parent, u16 value);
void *func_080DCFE4(void *wrapper, const void *record, u8 count, u16 delay,
                   u16 flags, void *parent, s16 initial_delay);
void *func_080DFD8C(const void *record, u8 count, u32 flags, u16 delay,
                   void *parent);
void *func_080D4D2C(void *resource, u8 mode);
void *func_080D6134(void *task);
void *func_080D3F08(void *task);
void *func_080D4774(void *task);
void *func_080DBA5C(void *task);

u32 func_080E8158(void *task, CallbackDescriptor *descriptor, SelectorPollState *state)
{
    u32 flags;
    u32 record_flags;

    switch (descriptor->phase) {
    case 0:
        state->selector = descriptor->selector;
        state->flags = descriptor->flags;
        state->wrapper = descriptor->object;
        state->underlying = func_080DD748(state->wrapper, &state->position_x,
                                         &state->position_y, 0);
        if ((u8)func_080DD73C(state->underlying))
            state->position_y = (s16)((u16)state->position_y - 8);
        break;

    case 0x100:
        func_080D49FC(0, 2, 0, state->position_x,
                     (s16)((u16)state->position_y
                           + data_08397F6C[state->selector]));
        state->resource = func_080D4B64(
            0, data_08397F3C[state->selector],
            data_08397F48[state->selector], 6);
        *(u16 *)0x03000940 |= GetBackgroundDisplayBit(2);
        state->coordinate_task = func_080D6098(
            state->position_x, state->position_y, 0, 1,
            data_08397F38[state->selector], state->unknown_14,
            data_08397F2C[state->selector], task);
        state->sequence_task = func_080D3E9C(
            data_08397F60[state->selector], task);
        state->single_task = func_080D4724(
            data_08397F50[state->selector], task,
            data_08397F5C[state->selector]);
        if (state->flags & 1)
            flags = 4;
        else
            flags = 2;
        state->wrapper_task = func_080DCFE4(
            state->wrapper, data_08397F78, 12,
            data_08397F8C[state->selector], flags, task, data_08397F8C[state->selector]);
        if (state->flags & 1)
            record_flags = 16;
        else
            record_flags = 8;
        state->record_task = func_080DFD8C(
            data_08397FB0[state->selector], 1,
            record_flags | 4, 0, task);
        descriptor->phase++;
        break;

    case 0x101:
    {
        u8 all_finished = 1;
        u8 had_resource = state->resource != 0;
        state->resource = func_080D4D2C(state->resource, 0);
        if (state->resource != 0)
            all_finished = 0;
        if (had_resource && state->resource == 0)
            *(u16 *)0x03000940 &= ~GetBackgroundDisplayBit(2);
        state->coordinate_task = func_080D6134(state->coordinate_task);
        if (state->coordinate_task != 0)
            all_finished = 0;
        state->sequence_task = func_080D3F08(state->sequence_task);
        if (state->sequence_task != 0)
            all_finished = 0;
        state->single_task = func_080D4774(state->single_task);
        if (state->single_task != 0)
            all_finished = 0;
        if (all_finished)
            descriptor->phase++;
        break;

    }
    case 0x102:
        state->wrapper_task = func_080DBA5C(state->wrapper_task);
        if (state->wrapper_task == 0)
            descriptor->phase = 2;
        break;
    }
    return 0;
}
