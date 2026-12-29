.syntax unified
.thumb
.global AdvanceRamp
.thumb_set AdvanceRamp, 0x080e064d
.global CleanupDefinitionInputs
.thumb_set CleanupDefinitionInputs, 0x080d38b5
.global ConfigureResourceCoordinates
.thumb_set ConfigureResourceCoordinates, 0x080d49fd
.global CreateAuxiliary
.thumb_set CreateAuxiliary, 0x080d3e9d
.global CreateDefinitionEffectTask
.thumb_set CreateDefinitionEffectTask, 0x080e03f9
.global CreateDefinitionObject
.thumb_set CreateDefinitionObject, 0x080dab85
.global CreateOppositePhaseChild
.thumb_set CreateOppositePhaseChild, 0x08005b6d
.global CreatePaletteSequence
.thumb_set CreatePaletteSequence, 0x080d4705
.global CreateResource
.thumb_set CreateResource, 0x080d4b65
.global CreateSequenceStage
.thumb_set CreateSequenceStage, 0x080dfd8d
.global GetDefinitionObjectData
.thumb_set GetDefinitionObjectData, 0x080dabb5
.global GetDefinitionTarget
.thumb_set GetDefinitionTarget, 0x080dd4a5
.global InitializeRamp
.thumb_set InitializeRamp, 0x080e0609
.global LoadCoordinateResource
.thumb_set LoadCoordinateResource, 0x080d7221
.global PollAuxiliary
.thumb_set PollAuxiliary, 0x080d3f09
.global PollDefinitionEffect
.thumb_set PollDefinitionEffect, 0x080e05dd
.global PollDefinitionObject
.thumb_set PollDefinitionObject, 0x080d9b65
.global PollDefinitionTaskArray
.thumb_set PollDefinitionTaskArray, 0x080e0571
.global PollPaletteArray
.thumb_set PollPaletteArray, 0x080d48dd
.global PollResource
.thumb_set PollResource, 0x080d4d2d
.global QueryDefinitionTargetAvailability
.thumb_set QueryDefinitionTargetAvailability, 0x080d8859
.global QueryDefinitionTargets
.thumb_set QueryDefinitionTargets, 0x080d8925
.global ReadDisplayMask
.thumb_set ReadDisplayMask, 0x080035a9
.global ReadLowDisplayMask
.thumb_set ReadLowDisplayMask, 0x080035d1
.global RunAuthoredTargetOffsetChild
.thumb_set RunAuthoredTargetOffsetChild, 0x08119c89
.global UpdateCoordinateResource
.thumb_set UpdateCoordinateResource, 0x080d7469
.global UpdateDefinitionObject
.thumb_set UpdateDefinitionObject, 0x080d9b99
.global gAuxiliary
.set gAuxiliary, 0x0894dd24
.global gCoordinateResource
.set gCoordinateResource, 0x088f65bc
.global gDisplayShadow
.set gDisplayShadow, 0x03000940
.global gOffsetsA
.set gOffsetsA, 0x0894e5b8
.global gOffsetsB
.set gOffsetsB, 0x0894e63c
.global gOpening
.set gOpening, 0x083a64f4
.global gPaletteA
.set gPaletteA, 0x0894c4d0
.global gPaletteB
.set gPaletteB, 0x0894c4e4
.global gResource
.set gResource, 0x088f16d0
.global gStage
.set gStage, 0x083a655c
