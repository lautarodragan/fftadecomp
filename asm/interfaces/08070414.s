.syntax unified
.thumb
.global AdvanceRosterTaskGroup
.thumb_set AdvanceRosterTaskGroup, 0x080069f5
.global AttachRosterContinuation
.thumb_set AttachRosterContinuation, 0x08006add
.global ClearRosterTaskGroup
.thumb_set ClearRosterTaskGroup, 0x08006b5d
.global CompactPersistentRoster
.thumb_set CompactPersistentRoster, 0x080891bd
.global ConfigureRosterLayout
.thumb_set ConfigureRosterLayout, 0x080712d1
.global CopyRosterBytes
.thumb_set CopyRosterBytes, 0x081443fd
.global EnableRosterInterruptState
.thumb_set EnableRosterInterruptState, 0x08089c85
.global InitializeRosterDisplay
.thumb_set InitializeRosterDisplay, 0x08087161
.global InitializeRosterDisplayLists
.thumb_set InitializeRosterDisplayLists, 0x08087301
.global InitializeRosterTaskGroup
.thumb_set InitializeRosterTaskGroup, 0x08006a7d
.global RemoveRosterContinuation
.thumb_set RemoveRosterContinuation, 0x08006b8d
.global RequestRosterReturnScene
.thumb_set RequestRosterReturnScene, 0x08003935
.global ResetRosterInterruptState
.thumb_set ResetRosterInterruptState, 0x08089c4d
.global ResetRosterObjectRange
.thumb_set ResetRosterObjectRange, 0x0804c835
.global RosterAuxiliaryContinuation
.thumb_set RosterAuxiliaryContinuation, 0x080888b5
.global RosterDetailContinuation
.thumb_set RosterDetailContinuation, 0x0807411d
.global RosterEmptyContinuation
.thumb_set RosterEmptyContinuation, 0x08071375
.global RosterInputContinuation
.thumb_set RosterInputContinuation, 0x08087fb9
.global RosterMainContinuation
.thumb_set RosterMainContinuation, 0x08073705
.global RosterSecondaryFirst
.thumb_set RosterSecondaryFirst, 0x08087f0d
.global RosterSecondarySecond
.thumb_set RosterSecondarySecond, 0x0808b289
.global SetupRosterMode
.thumb_set SetupRosterMode, 0x0807109d
.global TeardownRosterMode
.thumb_set TeardownRosterMode, 0x08071235
.global WriteRosterSceneSaveByte
.thumb_set WriteRosterSceneSaveByte, 0x080c95c1
.global gRosterInterruptState
.set gRosterInterruptState, 0x030027a4
.global gRosterObjectHandles
.set gRosterObjectHandles, 0x03000e30
.global gRosterPrimaryGroup
.set gRosterPrimaryGroup, 0x03002730
.global gRosterSceneRoot
.set gRosterSceneRoot, 0x03002818
.global gRosterSecondaryGroup
.set gRosterSecondaryGroup, 0x03000880
.global gRosterTaskMemory
.set gRosterTaskMemory, 0x03000910
.global gRosterTaskStates
.set gRosterTaskStates, 0x03000ec0
.global gRosterWorkingRegion
.set gRosterWorkingRegion, 0x03000940
