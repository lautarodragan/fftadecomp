#include "missions/interfaces/08135890_bindings.h"
void UpdateContentEntryFlow(u8 slot,u8 *state) __asm__("CoreGlobal36_00135890");
void UpdateContentEntryFlow(u8 slot,u8 *state)
{
    switch (*state) {
    case 0:
        InitializeTitleHeap();
        InitializeRoutines(&gTitleRoutines,gContentEntryCallbacks,
            gOpeningHeap,1);
        SetRoutine(&gTitleRoutines,0,UpdateTitleScreen);
        gTitleResult = *state = 1;
        break;
    case 1:
        RunRoutines(&gTitleRoutines,1);
        *state = gTitleResult;
        break;
    case 2:
        DisposeRoutines(&gTitleRoutines);
        DisposeTitleHeap();
        InitializeTitleHeap();
        {
            void **allocation = &gContentEntryAllocation;
            *allocation = AllocateTitleMemory(0x22e0);
        }
        SetSaveScreenWork(gContentEntryAllocation,0);
        gLoadScreenOrigin = 0;
        SetGameMode(7);
        gTitleResult = *state = 3;
        break;
    case 3:
        RunRoutines(&gTitleRoutines,1);
        *state = gTitleResult;
        break;
    case 4:
        BlackenScreen();
        QueueStoryScene(1);
        SetGameMode(2);
        *state = 255;
        break;
    case 5:
        SetGameMode(11);
        *state = 255;
        break;
    case 255:
        break;
    }
}
