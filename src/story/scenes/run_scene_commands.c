/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ee15e50544c499f1d3c7656af3908184ba3c83e1
 * Original file: src/08122ABC.c
 * Original SHA-256: 26dfe98b2d64e4435b88a92096c22cf7536a9d1e78f4823d5b19ff624eb44ff1
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 * Adaptation: include paths pinned under include/abi/upstream/shubshub/pin-ee15e505.
 * It replaces a local reconstruction that needed register asm pins or empty
 * asm barriers.
 */
#include "abi/upstream/shubshub/pin-ee15e505/ffta.h"

typedef struct CommandState CommandState;
typedef u32 (*CommandHandler)(CommandState *state, const u8 *command);

typedef struct {
    u16 length;
    CommandHandler handler;
} __attribute__((packed)) CommandEntry;

struct CommandState {
    s16 position;
    u8 unknown_02[0xA];
    const u8 *commands;
};

extern const CommandEntry gSceneCommands[];

/* 08122ABC..08122B14: 88 bytes. */
u32 RunSceneCommands(CommandState *state)
{
    const CommandEntry *table = gSceneCommands;
    u32 result;

    do {
        const u8 *command = state->commands + state->position;
        const CommandEntry *entry = (const CommandEntry *)(
            *command * sizeof(*table) + (u32)table);

        result = entry->handler(state, command);
        state->position += entry->length;
    } while (result == 0x110);

    return result;
}
