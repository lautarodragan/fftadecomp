.syntax unified
.thumb
.global AdvanceRamp
.thumb_set AdvanceRamp, 0x080e064d
.global CleanupDefinitionInputs
.thumb_set CleanupDefinitionInputs, 0x080d38b5
.global ClearDefinitionObject
.thumb_set ClearDefinitionObject, 0x080dadfd
.global ConfigureDefinitionObject
.thumb_set ConfigureDefinitionObject, 0x080dac81
.global CopyPaletteGroups
.thumb_set CopyPaletteGroups, 0x080d45d1
.global CreateActorLayer
.thumb_set CreateActorLayer, 0x080dc269
.global CreateDefinitionEffectTask
.thumb_set CreateDefinitionEffectTask, 0x080e03f9
.global CreateDefinitionObject
.thumb_set CreateDefinitionObject, 0x080dab85
.global CreateLayerExit
.thumb_set CreateLayerExit, 0x080dc2f1
.global CreatePaletteSequence
.thumb_set CreatePaletteSequence, 0x080d4705
.global CreateRecordContinuation
.thumb_set CreateRecordContinuation, 0x080fde59
.global CreateSequenceStage
.thumb_set CreateSequenceStage, 0x080dfd8d
.global CreateTargetMotion
.thumb_set CreateTargetMotion, 0x080dcfe5
.global CreateTargetResource
.thumb_set CreateTargetResource, 0x080d5cc1
.global GetDefinitionTarget
.thumb_set GetDefinitionTarget, 0x080dd4a5
.global InitializeRamp
.thumb_set InitializeRamp, 0x080e0609
.global IsRampComplete
.thumb_set IsRampComplete, 0x080e0691
.global LoadLayerResource
.thumb_set LoadLayerResource, 0x080d72c9
.global PollAndReleaseMotion
.thumb_set PollAndReleaseMotion, 0x080dba5d
.global PollDefinitionEffect
.thumb_set PollDefinitionEffect, 0x080e05dd
.global PollDefinitionObject
.thumb_set PollDefinitionObject, 0x080d9b65
.global PollPaletteSequence
.thumb_set PollPaletteSequence, 0x080d4775
.global PollRecordContinuation
.thumb_set PollRecordContinuation, 0x080fdebd
.global PollResourceArray
.thumb_set PollResourceArray, 0x080d5f25
.global ProjectTargetActor
.thumb_set ProjectTargetActor, 0x080dd749
.global ReadCurrentBytePair
.thumb_set ReadCurrentBytePair, 0x0801e611
.global ReadHighDisplayMask
.thumb_set ReadHighDisplayMask, 0x080035a9
.global ReadLowDisplayMask
.thumb_set ReadLowDisplayMask, 0x080035d1
.global UpdateDefinitionObject
.thumb_set UpdateDefinitionObject, 0x080d9b99
.global gDisplayShadow
.set gDisplayShadow, 0x03000940
.global gLayerContext
.set gLayerContext, 0x03003860
.global gLayerResource
.set gLayerResource, 0x088f46cc
.global gOpening
.set gOpening, 0x0839d498
.global gOpeningStage
.set gOpeningStage, 0x0839d4f0
.global gPaletteSequence
.set gPaletteSequence, 0x0894aab0
.global gSpecialPalette
.set gSpecialPalette, 0x088eacd8
.global gTargetMotions
.set gTargetMotions, 0x0839d4c8
.global gTargetResource
.set gTargetResource, 0x08502c00
