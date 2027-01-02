/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ee15e50544c499f1d3c7656af3908184ba3c83e1
 * Original file: src/08063BB8.c
 * Original SHA-256: a866f1e680387d6f9ff851619d63aa88f6235a0d5569a5ce98771fe3d4ef6cd1
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 * Adaptation: include paths pinned under include/abi/upstream/shubshub/pin-ee15e505.
 */
#include "abi/upstream/shubshub/pin-ee15e505/ffta.h"

typedef struct {
    u16 current;
    u16 count;
    u16 entries[32];
    void *context;
    u8 unknown_48[6];
    u16 message;
    u8 mode;
    u8 timer;
    u8 unknown_52[2];
    u32 flags;
    s32 saved_result;
    s32 result;
    u32 unknown_60;
    u16 field_64;
    u16 field_66;
} CommandState;

typedef struct {
    u8 unknown_00[0x1F64];
    u32 resource;
} GlobalState;

extern CommandState *data_0200F450;
extern u8 g_state_02000000[];
extern u32 UpdateDialog(void);
extern s8 GetDialogChoice(void);
extern void ContinueDialog(void);

static inline void queue_command(CommandState *state, u16 command)
{
    state->current = command;
    state->entries[state->count++] = state->current;
}

/* State dispatcher table 0x08393918, slot 35. */
void func_08063BB8(void)
{
    s8 choice;

    if ((u16)UpdateDialog() == 0)
        return;
    choice = GetDialogChoice();
    if (choice < 0) {
        data_0200F450->flags = (data_0200F450->flags & ~1u) | 4u;
        ContinueDialog();
        queue_command(data_0200F450, 0x1F);
        queue_command(data_0200F450, 0x34);
        data_0200F450->current = 0x42;
    } else if (choice > 0) {
        data_0200F450->flags &= ~1u;
        data_0200F450->flags &= ~4u;
        data_0200F450->result = data_0200F450->saved_result = -1;
        data_0200F450->message = 0xC4;
        data_0200F450->field_64 = 0x9001;
        data_0200F450->field_66 = 0x1234;
        queue_command(data_0200F450, 0x21);
        queue_command(data_0200F450, 0x37);
        queue_command(data_0200F450, 0x34);
        queue_command(data_0200F450, 0x36);
        queue_command(data_0200F450, 0x2B);
        queue_command(data_0200F450, 0x28);
        queue_command(data_0200F450, 0x39);
        queue_command(data_0200F450, 0x34);
        queue_command(data_0200F450, 0x35);
        data_0200F450->current = 0x42;
    } else if (((GlobalState *)g_state_02000000)->resource < 5000) {
        data_0200F450->flags &= ~1u;
        data_0200F450->flags &= ~4u;
        data_0200F450->result = data_0200F450->saved_result = -1;
        data_0200F450->message = 0xCC;
        data_0200F450->field_64 = 0x9001;
        data_0200F450->field_66 = 0x1234;
        queue_command(data_0200F450, 0x21);
        queue_command(data_0200F450, 0x37);
        queue_command(data_0200F450, 0x34);
        queue_command(data_0200F450, 0x36);
        queue_command(data_0200F450, 0x2B);
        queue_command(data_0200F450, 0x28);
        queue_command(data_0200F450, 0x39);
        queue_command(data_0200F450, 0x34);
        queue_command(data_0200F450, 0x35);
        data_0200F450->current = 0x42;
    } else {
        data_0200F450->flags &= ~4u;
        data_0200F450->result = data_0200F450->saved_result =
            ((const Record *)(g_state_02000000 + 0x20D0))->field_04;
        data_0200F450->timer = 0x10;
        data_0200F450->field_64 = 0x9001;
        data_0200F450->field_66 = 0x1234;
        data_0200F450->message = 0xC3;
        queue_command(data_0200F450, 0x24);
        queue_command(data_0200F450, 0x21);
        queue_command(data_0200F450, 0x37);
        queue_command(data_0200F450, 0x34);
        queue_command(data_0200F450, 0x36);
        queue_command(data_0200F450, 0x2B);
        queue_command(data_0200F450, 0x28);
        queue_command(data_0200F450, 0x39);
        queue_command(data_0200F450, 0x34);
        queue_command(data_0200F450, 0x35);
        data_0200F450->current = 0x43;
    }
}
