#include "abi/interfaces/08070414_bindings.h"

void RunRosterManagementScene(void *unused_context, u8 *state)
{
    struct RosterSceneRoot *root = gRosterSceneRoot;
    u8 phase;
    root->dispatch_state = *state;
    phase = *state;
    switch (phase) {
    case 0:
        memcpy(gRosterSceneRoot->saved_working_region,
                        gDisplayRegisters, 80);
        SetupRosterMode(0);
        gRosterSceneRoot->field_095e &= ~1;
        gRosterSceneRoot->field_043a = 3;
        gRosterInterruptState = 255;
        ResetRosterInterruptState();
        InitializeRosterDisplay();
        InitializeRosterDisplayLists();
        ResetRosterObjectRange(gRosterObjectHandles[1], 64);
        ConfigureRosterLayout();
        gRosterSceneRoot->field_0c1e |= 255;
        WriteRosterSceneSaveByte(51, 6);
        InitializeRoutines(&gRosterPrimaryGroup, gRosterTaskMemory,
                                  gRosterTaskStates, 8);
        SetRoutine(&gRosterPrimaryGroup, 0, RosterMainContinuation);
        SetRoutine(&gRosterPrimaryGroup, 1, RosterEmptyContinuation);
        SetRoutine(&gRosterPrimaryGroup, 2, RosterEmptyContinuation);
        SetRoutine(&gRosterPrimaryGroup, 3, RosterEmptyContinuation);
        SetRoutine(&gRosterPrimaryGroup, 4, RosterDetailContinuation);
        SetRoutine(&gRosterPrimaryGroup, 7, RosterEmptyContinuation);
        SetRoutine(&gRosterPrimaryGroup, 5, RosterAuxiliaryContinuation);
        SetRoutine(&gRosterPrimaryGroup, 6, RosterInputContinuation);
        SetRoutine(&gVBlankRoutines, 0, RosterSecondaryFirst);
        SetRoutine(&gVBlankRoutines, 1, RosterSecondarySecond);
        EnableRosterInterruptState();
        CompactPersistentRoster();
        gRosterSceneRoot->pending_state = phase;
        *state = 5;
        break;
    case 5:
        RunRoutines(&gRosterPrimaryGroup, 8);
        *state = gRosterSceneRoot->dispatch_state;
        break;
    case 255:
        ResetRosterObjectRange(gRosterObjectHandles[1], 64);
        DisposeRoutines(&gRosterPrimaryGroup);
        RemoveRoutine(&gVBlankRoutines, 0);
        RemoveRoutine(&gVBlankRoutines, 1);
        TeardownRosterMode(0);
        memcpy(gDisplayRegisters,
                        gRosterSceneRoot->saved_working_region, 80);
        ResetRosterInterruptState();
        PopGameModeAt(5);
        break;
    }
}
