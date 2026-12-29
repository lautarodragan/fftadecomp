.syntax unified
.thumb
.global AdvanceRamp
.thumb_set AdvanceRamp, 0x080e064d
.global ApplyObjectCoordinates
.thumb_set ApplyObjectCoordinates, 0x080dac41
.global ApplyRecordValue
.thumb_set ApplyRecordValue, 0x080de10d
.global CleanupDefinitionInputs
.thumb_set CleanupDefinitionInputs, 0x080d38b5
.global ConfigureBackgroundRecord
.thumb_set ConfigureBackgroundRecord, 0x080d7221
.global ConfigureTransferRequest
.thumb_set ConfigureTransferRequest, 0x08000b21
.global CopyBytes
.thumb_set CopyBytes, 0x081443fd
.global CreateActorLayer
.thumb_set CreateActorLayer, 0x080dc269
.global CreateAuxiliaryTask
.thumb_set CreateAuxiliaryTask, 0x080d3e9d
.global CreateDefinitionEffectTask
.thumb_set CreateDefinitionEffectTask, 0x080e03f9
.global CreateDefinitionObject
.thumb_set CreateDefinitionObject, 0x080dab85
.global CreateOffsetMotion
.thumb_set CreateOffsetMotion, 0x080dcfe5
.global CreatePaletteTask
.thumb_set CreatePaletteTask, 0x080d4705
.global CreateRecordPhaseTask
.thumb_set CreateRecordPhaseTask, 0x080ddf69
.global CreateRecordSequence
.thumb_set CreateRecordSequence, 0x080de4f5
.global CreateRowObject
.thumb_set CreateRowObject, 0x080d9915
.global CreateSequenceStage
.thumb_set CreateSequenceStage, 0x080dfd8d
.global GetRowBuffer
.thumb_set GetRowBuffer, 0x080d996d
.global GetTargetRecord
.thumb_set GetTargetRecord, 0x080dd4a5
.global InitializeRamp
.thumb_set InitializeRamp, 0x080e0609
.global IsRampComplete
.thumb_set IsRampComplete, 0x080e0691
.global LoadSceneResource
.thumb_set LoadSceneResource, 0x080d72c9
.global NextTransferRequest
.thumb_set NextTransferRequest, 0x080d3af9
.global PollAuxiliary
.thumb_set PollAuxiliary, 0x080d3f09
.global PollDefinitionEffect
.thumb_set PollDefinitionEffect, 0x080e05dd
.global PollDefinitionObject
.thumb_set PollDefinitionObject, 0x080d9b65
.global PollPalette
.thumb_set PollPalette, 0x080d4775
.global PollPaletteGroup
.thumb_set PollPaletteGroup, 0x080d48dd
.global PollRecordHandles
.thumb_set PollRecordHandles, 0x080de1f1
.global PollRecordMotion
.thumb_set PollRecordMotion, 0x080dba5d
.global ProjectActor
.thumb_set ProjectActor, 0x080dd749
.global ProjectRecordPosition
.thumb_set ProjectRecordPosition, 0x080dbdc9
.global QueryRecordDirection
.thumb_set QueryRecordDirection, 0x080dbc89
.global ReadDisplayMaskWord
.thumb_set ReadDisplayMaskWord, 0x080035a9
.global ReadLowDisplayMask
.thumb_set ReadLowDisplayMask, 0x080035d1
.global ReadRecordFlag20
.thumb_set ReadRecordFlag20, 0x080df8b1
.global ReadRecordState
.thumb_set ReadRecordState, 0x080de4a1
.global ReadSceneBlocked
.thumb_set ReadSceneBlocked, 0x080d3b55
.global RefreshRecordDirection
.thumb_set RefreshRecordDirection, 0x080de269
.global RefreshRowObject
.thumb_set RefreshRowObject, 0x080d9b99
.global SelectRecordFlag
.thumb_set SelectRecordFlag, 0x080de3bd
.global SetDefinitionObjectMode
.thumb_set SetDefinitionObjectMode, 0x080d9ba9
.global SetRecordFlag
.thumb_set SetRecordFlag, 0x080dbeb5
.global StopRecordMotion
.thumb_set StopRecordMotion, 0x080dba51
.global gAuxiliaryA
.set gAuxiliaryA, 0x0894d69c
.global gAuxiliaryB
.set gAuxiliaryB, 0x0894da50
.global gAuxiliaryC
.set gAuxiliaryC, 0x0894dd18
.global gBackground
.set gBackground, 0x088f58e0
.global gDisplayShadow
.set gDisplayShadow, 0x03000940
.global gOffsetMotion
.set gOffsetMotion, 0x083a62a4
.global gOpening
.set gOpening, 0x083a6274
.global gPaletteA
.set gPaletteA, 0x0894bed8
.global gPaletteB
.set gPaletteB, 0x0894bf00
.global gPaletteC
.set gPaletteC, 0x0894ab00
.global gPaletteShadow
.set gPaletteShadow, 0x03003860
.global gRecordPhase
.set gRecordPhase, 0x083a62b8
.global gRecordSequence
.set gRecordSequence, 0x083a62bc
.global gResource
.set gResource, 0x088f46cc
.global gRowSteps
.set gRowSteps, 0x083a62e0
.global gStageA
.set gStageA, 0x083a62c0
.global gStageB
.set gStageB, 0x083a62c8
.global gStageC
.set gStageC, 0x083a62d0
.global gStageD
.set gStageD, 0x083a62d8
.global gThresholds
.set gThresholds, 0x08149f74
