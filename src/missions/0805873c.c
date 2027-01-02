#include "missions/interfaces/0805873c_bindings.h"

void UpdateContent167PairedFlow(u8 slot, u8 *state) __asm__("SceneRegisteredRoot_0005873C");
void UpdateContent167PairedFlow(u8 slot, u8 *state)
{
    switch (*state) {
    case 0: {
        struct Content167PairedFlow **root = &gContent167PairedFlow;
        *root = AllocateContent167Flow(sizeof(struct Content167PairedFlow));
        gClearBytes((u8 *)gContent167PairedFlow, sizeof(struct Content167PairedFlow));
        InitializeRoutines(&gContent167PairedFlow->child_group,
            gContent167PairedFlow->child_callbacks, gContent167PairedFlow->child_states, 2);
        SetRoutine(&gContent167PairedFlow->child_group, 1, StepContent167ChildOne);
        gContent167PairedFlow->continuation = 1;
        *state = 1;
        break;
    }
    case 1:
        if (gTitleResult == 0) {
            gContent167PairedFlow->continuation = 2;
            *state = 2;
            SetRoutine(&gContent167PairedFlow->child_group, 0, StepContent167ChildZero);
            SetContent167Transition(gContent167PairedFlow->transition, 0);
        }
        break;
    case 2:
        TickContent167Transition(gContent167PairedFlow->transition);
        *state = gContent167PairedFlow->continuation;
        break;
    case 253:
        /* The content handoff retains both child slots until explicit teardown. */
        break;
    case 254:
        QueueStoryScene(167);
        StartQueuedStoryScene();
        *state = 253;
        break;
    case 255:
        if (gContent167PairedFlow != 0) {
            /* Child one closes before the retained context is destroyed. */
            gContent167PairedFlow->child_states[1] = 255;
            RunRoutines(&gContent167PairedFlow->child_group, 2);
            FreeContent167Flow(gContent167PairedFlow);
            gContent167PairedFlow = 0;
        }
        break;
    }
    if (gContent167PairedFlow != 0)
        RunRoutines(&gContent167PairedFlow->child_group, 2);
}
