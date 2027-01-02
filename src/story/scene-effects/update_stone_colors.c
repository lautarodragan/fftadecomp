/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ee15e50544c499f1d3c7656af3908184ba3c83e1
 * Original file: src/08126910.c
 * Original SHA-256: 2b2db97e7ea62f6d438ce02c536d1c50e84e8c7f8d4d98eeec18246c6c9990f1
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 * Adaptation: include paths pinned under include/abi/upstream/shubshub/pin-ee15e505.
 * It replaces a local reconstruction that needed register asm pins or empty
 * asm barriers.
 */
#include "abi/upstream/shubshub/pin-ee15e505/ffta.h"

typedef struct {
    void *object;
    u8 unknown_04[0x1A];
    u8 palette;
} Subject;

typedef struct {
    Subject *subject;
    u8 duration;
    u8 palette;
    u8 mode;
    u8 unknown_07;
    u16 colors[16];
} PaletteState;

typedef struct {
    u16 phase;
    u8 unknown_02[0x12];
    u8 selector;
    u8 unknown_15;
    u16 mode;
    u16 duration;
} PaletteCommand;

typedef struct {
    u8 unknown_00;
    u8 palette;
    u8 unknown_02[6];
} PaletteSlot;

typedef struct PaletteTransition PaletteTransition;

extern u16 func_08022238(void *object, u8 *output);
extern PaletteSlot *GetScenePaletteSlot(u8 index);
extern void *FindSceneUnit(u8 selector);
extern void *func_08096D7C(void);
extern Subject *func_08099560(void *scene, void *object);
extern PaletteTransition *StartStoneColors(PaletteState *state);
extern void FreePaletteEffectWhenDone(PaletteTransition *transition);

/* Complete [0x08126910, 0x081269E2), 210 bytes. */
s32 UpdateStoneColors(void *context, PaletteCommand *command, PaletteState *state)
{
    u8 source;

    switch (command->phase) {
    case 0:
    {
        void *object;

        state->mode = command->mode;
        state->duration = command->duration;
        object = FindSceneUnit(command->selector);
        state->subject = func_08099560(func_08096D7C(), object);
        break;
    }
    case 0x100:
    {
        PaletteTransition *transition = StartStoneColors(state);

        state->subject->palette = state->palette;
        if (transition)
            FreePaletteEffectWhenDone(transition);
        command->phase = 0x101;
        break;
    }
    case 0x101:
        if (state->duration) {
            state->duration--;
            if (state->duration)
                break;
        }
        if (!state->mode) {
            u8 previous = state->subject->palette;
            s32 i;

            i = 0;
            do {
                PaletteSlot *slot = GetScenePaletteSlot(i);

                if (slot->palette && slot->palette == previous) {
                    slot->palette = 0;
                    break;
                }
                i++;
            } while (i <= 6);
            func_08022238(state->subject->object, &source);
            state->subject->palette = source;
        }
        command->phase = 0x102;
        break;
    case 0x102:
        command->phase = 3;
        break;
    }
    return 0;
}
