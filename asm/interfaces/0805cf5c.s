.syntax unified
.thumb
.global AllocateMissionContext
.thumb_set AllocateMissionContext, 0x08022841
.global CommitMissionContinuation
.thumb_set CommitMissionContinuation, 0x08009fd1
.global ConfigureMissionRuntime
.thumb_set ConfigureMissionRuntime, 0x08029e49
.global DispatchMissionContinuation
.thumb_set DispatchMissionContinuation, 0x08009afd
.global FreeMissionContext
.thumb_set FreeMissionContext, 0x08022855
.global InitializeMissionLabel
.thumb_set InitializeMissionLabel, 0x08017fa9
.global PollMissionContinuation
.thumb_set PollMissionContinuation, 0x0805f2a9
.global SetupMissionContext
.thumb_set SetupMissionContext, 0x0805f589
.global StepMissionCommit
.thumb_set StepMissionCommit, 0x0805f331
.global StepMissionConfirmation
.thumb_set StepMissionConfirmation, 0x0805efed
.global StepMissionDetails
.thumb_set StepMissionDetails, 0x0805d785
.global StepMissionSelection
.thumb_set StepMissionSelection, 0x0805d535
.global StepMissionTransaction
.thumb_set StepMissionTransaction, 0x0805eaa9
.global TickMissionInterface
.thumb_set TickMissionInterface, 0x08011c61
.global gMissionClear
.set gMissionClear, 0x0836d4b8
.global gMissionSave
.set gMissionSave, 0x02000000
.global gMissionSelection
.set gMissionSelection, 0x0200f448
.global gMissionSubtitle
.set gMissionSubtitle, 0x0851ba7a
.global gMissionTitle
.set gMissionTitle, 0x0851ba72
.global gRuntimeInterface
.set gRuntimeInterface, 0x030008b0
.global gSceneActive
.set gSceneActive, 0x0200f390
