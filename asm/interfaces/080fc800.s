.syntax unified
.thumb
.global AdvanceCurrentSequenceState
.thumb_set AdvanceCurrentSequenceState, 0x080d38b5
.global AdvanceDefinitionRamp
.thumb_set AdvanceDefinitionRamp, 0x080e064d
.global ApplySourceTransition
.thumb_set ApplySourceTransition, 0x080dc059
.global BurstResourceData
.set BurstResourceData, 0x084f6bc8
.global CheckSourceStage
.thumb_set CheckSourceStage, 0x080d8859
.global CommitResource
.thumb_set CommitResource, 0x08011199
.global ConfigureResourceOptionA
.thumb_set ConfigureResourceOptionA, 0x08011059
.global ConfigureResourceOptionB
.thumb_set ConfigureResourceOptionB, 0x08011119
.global CopyBytes
.thumb_set CopyBytes, 0x081443fd
.global CreateActorReadySequence
.thumb_set CreateActorReadySequence, 0x080ddf69
.global CreateDefinitionPaletteTask
.thumb_set CreateDefinitionPaletteTask, 0x080d4705
.global CreateInitialSequence
.thumb_set CreateInitialSequence, 0x080e03f9
.global CreatePositionedResource
.thumb_set CreatePositionedResource, 0x080d5cc1
.global CreateSecondarySequence
.thumb_set CreateSecondarySequence, 0x080dfd8d
.global CreateTargetSequence
.thumb_set CreateTargetSequence, 0x080dcfe5
.global FinalResourceData
.set FinalResourceData, 0x085000d8
.global InitialSequenceData
.set InitialSequenceData, 0x0839d420
.global InitializeDefinitionRamp
.thumb_set InitializeDefinitionRamp, 0x080e0609
.global IsActorSequenceFinished
.thumb_set IsActorSequenceFinished, 0x080de1f1
.global IsDefinitionRampComplete
.thumb_set IsDefinitionRampComplete, 0x080e0691
.global PaletteSequenceData
.set PaletteSequenceData, 0x089492dc
.global PollAndReleaseDefinitionWorkset
.thumb_set PollAndReleaseDefinitionWorkset, 0x080d5f25
.global PollFinalResource
.thumb_set PollFinalResource, 0x08011485
.global PollInitialSequence
.thumb_set PollInitialSequence, 0x080e05dd
.global PollPaletteSequence
.thumb_set PollPaletteSequence, 0x080d4775
.global PollTargetSequence
.thumb_set PollTargetSequence, 0x080dba5d
.global PrimaryResourceData
.set PrimaryResourceData, 0x08502da4
.global ProjectActorWithDefaultTransition
.thumb_set ProjectActorWithDefaultTransition, 0x080dd749
.global QueryDefinitionReadiness
.thumb_set QueryDefinitionReadiness, 0x080d8b4d
.global ReadActorFlag15
.thumb_set ReadActorFlag15, 0x080dd73d
.global ReadActorSignedDirection
.thumb_set ReadActorSignedDirection, 0x080dbc89
.global ReadSequenceTarget
.thumb_set ReadSequenceTarget, 0x080dd4a5
.global ReadSourceUnavailable
.thumb_set ReadSourceUnavailable, 0x080d3b55
.global ReadySequenceData
.set ReadySequenceData, 0x0839d464
.global RemoveDefinitionResource
.thumb_set RemoveDefinitionResource, 0x08011429
.global SecondarySequenceData
.set SecondarySequenceData, 0x0839d468
.global SetResourceCoordinates
.thumb_set SetResourceCoordinates, 0x080107d5
.global TargetSequenceData
.set TargetSequenceData, 0x0839d450
.global ThresholdSource
.set ThresholdSource, 0x08149d88
