/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: c803ae6c4b19755e65d4b2e8202e99b71973da43
 * Original file: src/08062E1C.c
 * Original SHA-256: 26cf7bf40440da1f83b6f0ca783418876ee395da66bfcde4c6f0f60026889599
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred.
 * Local adaptation: hex dump removed from a comment.
 */
#include "ffta.h"

typedef struct {
    u16 current;
    u16 count;
    u16 entries[32];
    void *context;
    u8 unknown_48[6];
    u16 field_4E;
    u8 mode;
    u8 timer;
    u8 unknown_52[2];
    u32 flags;
    s32 saved_result;
    s32 result;
    u32 unknown_60;
    u16 field_64;
    u16 field_66;
} CommandState08062E1C;

typedef struct {
    u16 key : 10;
    u16 unknown_0A : 6;
    u8 unknown_02[14];
} __attribute__((packed)) Record08062E1C;

typedef struct {
    u8 unknown_0000[0x219E];
    u16 field_219E;
} Root08062E1C;

extern CommandState08062E1C *data_0200F450;
extern Root08062E1C g_state_02000000;
extern s16 func_08065050(const void *object);
extern void func_08066018(void *object);
extern u32 func_08066114(void);

/* Target [0x08062E1C, 0x08062FD8), 444 complete bytes.
 */
void func_08062E1C(void)
{
    s16 result = func_08065050(data_0200F450->context);

    if (result == 0)
        return;
    func_08066018(data_0200F450->context);
    if (result == -1) {
        CommandState08062E1C *head = data_0200F450;
        CommandState08062E1C *state;

        head->result = -1;
        head->field_4E = 0xAD;
        head->flags |= 2;
        head->mode = 3;
        state = data_0200F450;
        state->field_64 = 0x9001;
        state->field_66 = 0x1234;
        state->current = 0x30;
        state->entries[state->count++] = state->current;
        state->current = 0x39;
        state->entries[state->count++] = state->current;
        state->current = 0x3B;
        state->entries[state->count++] = state->current;
        state->current = 0x34;
        state->entries[state->count++] = state->current;
        state->current = 0x33;
        state->entries[state->count++] = state->current;
        state->current = 0x29;
        state->entries[state->count++] = state->current;
        state->current = 0x28;
        state->entries[state->count++] = state->current;
        state->current = 0x39;
    } else {
        CommandState08062E1C *head = data_0200F450;
        CommandState08062E1C *state;
        const Record08062E1C *record;

        head->result = 1;
        head->field_4E = 0xB0;
        head->flags |= 2;
        head->timer = 0x10;
        data_0200F450->mode = 3;
        {
            CommandState08062E1C *metadata = data_0200F450;

            metadata->field_64 = 0x9001;
            metadata->field_66 = 0x1234;
        }
        record = (const Record08062E1C *)func_08066114();
        g_state_02000000.field_219E = record->key;
        state = data_0200F450;
        state->current = 0x11;
        state->entries[state->count++] = state->current;
        state->current = 0x37;
        state->entries[state->count++] = state->current;
        state->current = 0x34;
        state->entries[state->count++] = state->current;
        state->current = 0x33;
        state->entries[state->count++] = state->current;
        state->current = 0x29;
        state->entries[state->count++] = state->current;
        state->current = 0x28;
        state->entries[state->count++] = state->current;
        state->current = 0x39;
    }
}
