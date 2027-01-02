#include "missions/interfaces/08068ae0_bindings.h"
void UpdateContent167Flow(u8 slot, u8 *state) __asm__("SceneRegisteredRoot_00068AE0");
void UpdateContent167Flow(u8 slot, u8 *state)
{
    switch (*state) {
    case 0: {
        struct Content167Flow **root = &gContent167Flow;
        *root = AllocateContent167Flow(sizeof(struct Content167Flow));
        gClearBytes((u8 *)gContent167Flow, sizeof(struct Content167Flow));
        InitializeRoutines(&gContent167Flow->child_group,
            gContent167Flow->child_callbacks, gContent167Flow->child_states, 1);
        SetRoutine(&gContent167Flow->child_group, 0, StepContent167Choice);
        ConfigureContent167Window(gBackground2, gBackground3,
            0, 20, 17, 1);
        gContent167Flow->continuation = 1;
        *state = 1;
        break;
    }
    case 1:
        if (gTitleResult == 0) {
            gContent167Flow->continuation = 2;
            *state = 2;
            SetContent167Transition(gContent167Flow->transition, 0);
        }
        break;
    case 2:
        RunRoutines(&gContent167Flow->child_group, 1);
        TickContent167Transition(gContent167Flow->transition);
        *state = gContent167Flow->continuation;
        break;
    case 254:
        if (gContent167Flow != 0) {
            FreeContent167Flow(gContent167Flow);
            gContent167Flow = 0;
        }
        QueueStoryScene(167);
        StartQueuedStoryScene();
        *state = 255;
        break;
    case 255:
        break;
    }
}
