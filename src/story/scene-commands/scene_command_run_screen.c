/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ee15e50544c499f1d3c7656af3908184ba3c83e1
 * Original file: src/081224B8.c
 * Original SHA-256: 3c59857550e2f1300a1ce27ac55ec32cd61a57162008d70ef8a01ebbca249d25
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 * Adaptation: include paths pinned under include/abi/upstream/shubshub/pin-ee15e505.
 * It replaces a local reconstruction that needed register asm pins or empty
 * asm barriers.
 */
#include "abi/upstream/shubshub/pin-ee15e505/ffta.h"

typedef struct {
    u16 first;
    u16 second;
    u16 timer;
    u8 ready;
    u8 filter;
    void *context;
    void *object;
} CommandState;

typedef struct {
    u8 unknown_00[0x96];
    u16 mode;
} ScriptState081224B8;

extern ScriptState081224B8 gTitleResult;
extern void func_0802B8E8(void);
extern u8 func_080C9540(u16 bit_index);
extern void RemoveUnitsGone(void);
extern u32 CountSentences(void);
extern void StartSentenceScreen(CommandState *state);
extern void StartPlayerNameEntry(CommandState *state);
extern void StartClanNameEntry(CommandState *state);
extern void StartEndOfGame(CommandState *state);

/* Complete [0x081224B8, 0x08122596): 222 bytes including switch and pools. */
u32 SceneCommandRunScreen(CommandState *state, const u8 *instruction)
{
    state->ready = instruction[1];
    switch (state->ready) {
    case 3:
        state->ready = 1;
        func_0802B8E8();
        break;
    case 6:
        state->ready = 3;
        break;
    case 7:
        state->ready = 5;
        break;
    case 9:
        if (gTitleResult.mode == 3 || func_080C9540(0x40))
            return 0x110;
        RemoveUnitsGone();
        if (CountSentences() == 0)
            return 0x110;
        StartSentenceScreen(state);
        return 0x115;
    case 10:
        StartPlayerNameEntry(state);
        return 0x115;
    case 11:
        StartClanNameEntry(state);
        return 0x115;
    case 14:
        StartEndOfGame(state);
        return 0x115;
    }
    return 0x11C;
}
