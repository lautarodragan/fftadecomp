/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/08062248.c
 * Original SHA-256: f02072829e4ff1cf8617df7665aad8408da7bae174d632bf21a03a0bf9d91260
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 * Local adaptation: hex dump removed from a comment.
 */
#include "abi/upstream/shubshub/ffta.h"

typedef struct {
    u16 current;
    u16 count;
    u16 entries[32];
    void *context;
    u8 unknown_48[6];
    u16 field_4e;
    u8 unknown_50[8];
    s32 result_58;
    u8 unknown_5c[0xea - 0x5c];
    s16 result_ea;
} CommandState08062248;

typedef struct {
    u8 unknown_0000[0x219e];
    u16 field_219e;
} GlobalState08062248;

extern CommandState08062248 *data_0200F450;
extern GlobalState08062248 g_state_02000000;
extern s16 func_08065050(const void *context);
extern void func_08066028(void *context);

/* Complete target [0x08062248, 0x08062344): 252 bytes, 92 instructions.
 */
void func_08062248(void)
{
    s16 result = func_08065050(data_0200F450->context);
    u16 command;
    CommandState08062248 *state;

    if (result == 0)
        return;

    command = 4;
    switch (result) {
    case -1:
    case 4:
        g_state_02000000.field_219e = 0;
        data_0200F450->field_4e = 0x52;
        command = 1;
        break;
    case 1:
        data_0200F450->field_4e = 0xa7;
        break;
    case 2:
        data_0200F450->field_4e = 0xb5;
        break;
    case 3:
        data_0200F450->field_4e = 0xbd;
        break;
    }

    func_08066028(data_0200F450->context);
    state = data_0200F450;
    state->current = command;
    state->entries[state->count++] = command;
    state->current = 0x34;
    state->entries[state->count++] = 0x34;
    state->current = 0x35;
    state->entries[state->count++] = 0x35;
    state->current = 0x32;
    state->result_ea = state->result_58 = result;
}
