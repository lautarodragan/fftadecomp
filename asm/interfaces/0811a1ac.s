.syntax unified
.thumb
.global AdvanceRamp
.thumb_set AdvanceRamp, 0x080e064d
.global BiosBackgroundAffineSet
.thumb_set BiosBackgroundAffineSet, 0x08141865
.global CleanupDefinitionInputs
.thumb_set CleanupDefinitionInputs, 0x080d38b5
.global ConfigureObjectIndex
.thumb_set ConfigureObjectIndex, 0x0800bc91
.global ConfigureResourceCoordinates
.thumb_set ConfigureResourceCoordinates, 0x080d49fd
.global CreateActorPaletteRequest
.thumb_set CreateActorPaletteRequest, 0x080dc499
.global CreateAuxiliary
.thumb_set CreateAuxiliary, 0x080d3e9d
.global CreateDefinitionEffectTask
.thumb_set CreateDefinitionEffectTask, 0x080e03f9
.global CreatePositionedTask
.thumb_set CreatePositionedTask, 0x080d6099
.global CreateResource
.thumb_set CreateResource, 0x080d4b65
.global CreateSequenceStage
.thumb_set CreateSequenceStage, 0x080dfd8d
.global CreateTargetMotion
.thumb_set CreateTargetMotion, 0x080dcfe5
.global GetDefinitionTarget
.thumb_set GetDefinitionTarget, 0x080dd4a5
.global InitializeRamp
.thumb_set InitializeRamp, 0x080e0609
.global IsRampComplete
.thumb_set IsRampComplete, 0x080e0691
.global MergeDisplayControlByte
.thumb_set MergeDisplayControlByte, 0x08003621
.global PollAndReleaseMotion
.thumb_set PollAndReleaseMotion, 0x080dba5d
.global PollAuxiliary
.thumb_set PollAuxiliary, 0x080d3f09
.global PollDefinitionEffect
.thumb_set PollDefinitionEffect, 0x080e05dd
.global PollPositionedTask
.thumb_set PollPositionedTask, 0x080d6135
.global ProjectTargetActor
.thumb_set ProjectTargetActor, 0x080dd749
.global QueryDefinitionTargetAvailability
.thumb_set QueryDefinitionTargetAvailability, 0x080d8859
.global QueryEffectReadiness
.thumb_set QueryEffectReadiness, 0x080d8b4d
.global ReadDisplayMask
.thumb_set ReadDisplayMask, 0x080035a9
.global RemoveResource
.thumb_set RemoveResource, 0x080d4d15
.global SetDefinitionTargetCoordinateMode
.thumb_set SetDefinitionTargetCoordinateMode, 0x080dc12d
.global SetDisplayShadowBank
.thumb_set SetDisplayShadowBank, 0x080032f9
.global SetResourceEnabled
.thumb_set SetResourceEnabled, 0x0800bda5
.global TestTargetRecordFlag7
.thumb_set TestTargetRecordFlag7, 0x080dd581
.global gAuxiliary
.set gAuxiliary, 0x0894debc
.global gDisplayControl
.set gDisplayControl, 0x03000940
.global gFlaggedStage
.set gFlaggedStage, 0x083a6620
.global gInitialStage
.set gInitialStage, 0x083a6618
.global gOpening
.set gOpening, 0x083a65a4
.global gPositionedSequence
.set gPositionedSequence, 0x083a65d4
.global gResource
.set gResource, 0x088f378c
.global gTargetMotion
.set gTargetMotion, 0x083a6604
