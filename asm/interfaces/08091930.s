.syntax unified
.thumb
.global AdvanceOtherSnapshotMode
.thumb_set AdvanceOtherSnapshotMode, 0x080902cd
.global AdvanceZeroSnapshotMode
.thumb_set AdvanceZeroSnapshotMode, 0x08090f71
.global BeginConstantRangeTransition
.thumb_set BeginConstantRangeTransition, 0x081473e5
.global BeginSavedRangeTransition
.thumb_set BeginSavedRangeTransition, 0x08147d2d
.global CallCopy
.thumb_set CallCopy, 0x08142251
.global IsTransitionTokenComplete
.thumb_set IsTransitionTokenComplete, 0x081485d5
.global ReleaseTransitionToken
.thumb_set ReleaseTransitionToken, 0x081484cd
.global gCopyRoutine
.set gCopyRoutine, 0x0836d4bc
.global gLiveCopiedState
.set gLiveCopiedState, 0x03003860
