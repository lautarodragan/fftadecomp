/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/080A80C8.c
 * Original SHA-256: a8a6e5959f30574c6d8436b358a7f34fdb8c60417fa4cc8d826a7c3fe93194a0
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 * Local adaptation: hex dump removed from a comment.
 */
#include "abi/upstream/shubshub/ffta.h"

typedef struct {
    void *object;
    void *first;
    void *second;
    u8 unknown_0C[0x20];
} EffectEntry080A80C8;

typedef struct {
    u8 unknown_00[0x20];
    EffectEntry080A80C8 entries[14];
    void *tasks[14];
    u8 count;
} EffectSequence080A80C8;

typedef struct {
    EffectSequence080A80C8 sequences[14];
    u8 unknown_26B8[5];
    u8 count;
} EffectState080A80C8;

typedef void (*BufferInitializer)(void *destination, u32 size);

extern BufferInitializer g_callbacks_0836D4B8[];
extern void func_0809D8C4(void *object);
extern void func_080A8990(void *object);
extern void func_080A53E4(EffectSequence080A80C8 *sequence);
extern void func_08022854(void *object);
extern void func_0802D714(void);

static inline void end_sequences(EffectState080A80C8 *state)
{
    s32 j;

    for (j = 0; j < state->count; j++)
        func_080A53E4(&state->sequences[j]);
}

/* Complete [0x080A80C8, 0x080A8194): 204 bytes.
 */
void func_080A80C8(EffectState080A80C8 *state)
{
    s32 i;
    s32 j;

    for (i = 0; i < state->count; i++) {
        for (j = 0; j < state->sequences[i].count; j++) {
            if (state->sequences[i].entries[j].first)
                func_0809D8C4(state->sequences[i].entries[j].first);
            if (state->sequences[i].entries[j].second)
                func_080A8990(state->sequences[i].entries[j].second);
        }
    }
    end_sequences(state);
    g_callbacks_0836D4B8[0](state, 0x3498);
    func_08022854(state);
    func_0802D714();
}
