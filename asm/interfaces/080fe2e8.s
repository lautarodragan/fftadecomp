.syntax unified
.thumb
.global AdvanceCurrentSequenceState
.thumb_set AdvanceCurrentSequenceState, 0x080d38b5
.global ApplySourceStage
.thumb_set ApplySourceStage, 0x080d8859
.global ApplySourceTargetStage
.thumb_set ApplySourceTargetStage, 0x080fdee9
.global ConfigureDriverActor
.thumb_set ConfigureDriverActor, 0x0801115d
.global CountSequenceTargets
.thumb_set CountSequenceTargets, 0x080dd495
.global CreateInitialSequence
.thumb_set CreateInitialSequence, 0x080e03f9
.global CreateOppositePhaseTask
.thumb_set CreateOppositePhaseTask, 0x08005b6d
.global CreateReadySequence
.thumb_set CreateReadySequence, 0x080de4b1
.global CreateSecondarySequence
.thumb_set CreateSecondarySequence, 0x080dfd8d
.global CreateSpecialTargetSequence
.thumb_set CreateSpecialTargetSequence, 0x080dfa31
.global DriverSequenceCallback
.thumb_set DriverSequenceCallback, 0x080fdf91
.global InitialSequenceData
.set InitialSequenceData, 0x0839d844
.global IsActorSequenceFinished
.thumb_set IsActorSequenceFinished, 0x080de1f1
.global PollInitialSequence
.thumb_set PollInitialSequence, 0x080e05dd
.global PollSequenceTask
.thumb_set PollSequenceTask, 0x080e051d
.global PollSpecialTargetSequence
.thumb_set PollSpecialTargetSequence, 0x080dba5d
.global ReadActorSignedDirection
.thumb_set ReadActorSignedDirection, 0x080dbc89
.global ReadDriverWork
.thumb_set ReadDriverWork, 0x08005bfd
.global ReadFallbackPosition
.thumb_set ReadFallbackPosition, 0x080d8b7d
.global ReadModelPhysicalPosition
.thumb_set ReadModelPhysicalPosition, 0x080dbd79
.global ReadModelPosition
.thumb_set ReadModelPosition, 0x080dbd5d
.global ReadSequenceTarget
.thumb_set ReadSequenceTarget, 0x080dd4a5
.global ReadSourceSelector
.thumb_set ReadSourceSelector, 0x080dd489
.global ReadSourceUnavailable
.thumb_set ReadSourceUnavailable, 0x080d3b55
.global ReadTargetModel
.thumb_set ReadTargetModel, 0x080dd4b5
.global ReadTargetPosition
.thumb_set ReadTargetPosition, 0x080dbd5d
.global ReadTaskState
.thumb_set ReadTaskState, 0x08005bad
.global ResolveSourceModel
.thumb_set ResolveSourceModel, 0x080dd47d
.global SecondarySequenceData
.set SecondarySequenceData, 0x0839d8b8
.global SetActorSequenceState
.thumb_set SetActorSequenceState, 0x080de10d
.global SetTaskState
.thumb_set SetTaskState, 0x08005ba9
.global StopDriverChannel
.thumb_set StopDriverChannel, 0x080d5c21
.global TargetFollowupCallback
.thumb_set TargetFollowupCallback, 0x080fe235
