.syntax unified
.thumb
.global AdvanceDefinitionRamp
.thumb_set AdvanceDefinitionRamp, 0x080e064d
.global ConfigureDefinitionAuxiliary
.thumb_set ConfigureDefinitionAuxiliary, 0x080d3f85
.global ConfigureDefinitionResourceCoordinates
.thumb_set ConfigureDefinitionResourceCoordinates, 0x080d49fd
.global CountDefinitionTargets
.thumb_set CountDefinitionTargets, 0x080d8859
.global CreateDefinitionAuxiliaryTask
.thumb_set CreateDefinitionAuxiliaryTask, 0x080d3e9d
.global CreateDefinitionEffectTask
.thumb_set CreateDefinitionEffectTask, 0x080e03f9
.global CreateDefinitionPaletteTask
.thumb_set CreateDefinitionPaletteTask, 0x080d4705
.global CreateDefinitionResource
.thumb_set CreateDefinitionResource, 0x080d4b65
.global CreateDefinitionStageTask
.thumb_set CreateDefinitionStageTask, 0x080dfd8d
.global CreateDefinitionTask
.thumb_set CreateDefinitionTask, 0x08005b6d
.global CreateParameterizedPaletteTask
.thumb_set CreateParameterizedPaletteTask, 0x080d4725
.global CreatePositionedDefinitionTask
.thumb_set CreatePositionedDefinitionTask, 0x080d6099
.global FinishDefinitionSequence
.thumb_set FinishDefinitionSequence, 0x080d38b5
.global GetDefinitionTargetRecord
.thumb_set GetDefinitionTargetRecord, 0x080dd4a5
.global InitializeDefinitionRamp
.thumb_set InitializeDefinitionRamp, 0x080e0609
.global IsDefinitionRampComplete
.thumb_set IsDefinitionRampComplete, 0x080e0691
.global PlaceDefinitionResource
.thumb_set PlaceDefinitionResource, 0x080d7221
.global PollDefinitionAuxiliary
.thumb_set PollDefinitionAuxiliary, 0x080d3f09
.global PollDefinitionEffectTask
.thumb_set PollDefinitionEffectTask, 0x080e05dd
.global PollDefinitionPalette
.thumb_set PollDefinitionPalette, 0x080d4775
.global PollDefinitionTaskArray
.thumb_set PollDefinitionTaskArray, 0x080e0571
.global PollPaletteArray
.thumb_set PollPaletteArray, 0x080d48dd
.global PollPositionedDefinitionTask
.thumb_set PollPositionedDefinitionTask, 0x080d6135
.global PublishDefinitionResourcePosition
.thumb_set PublishDefinitionResourcePosition, 0x0800bc09
.global ReadDisplayHighMaskWord
.thumb_set ReadDisplayHighMaskWord, 0x080035a9
.global ReleaseDefinitionResource
.thumb_set ReleaseDefinitionResource, 0x080d4d15
.global SetDefinitionResourceEnabled
.thumb_set SetDefinitionResourceEnabled, 0x0800bda5
.global gAuxiliarySequence
.set gAuxiliarySequence, 0x0894d69c
.global gChildEntry
.set gChildEntry, 0x080e7131
.global gFollowModel
.set gFollowModel, 0x088f54a0
.global gFollowPalette0
.set gFollowPalette0, 0x0894959c
.global gFollowPalette1
.set gFollowPalette1, 0x089495fc
.global gFollowPalette2
.set gFollowPalette2, 0x08948684
.global gInitialPalette
.set gInitialPalette, 0x08949574
.global gInitialResource
.set gInitialResource, 0x088ed538
.global gOpeningSequence
.set gOpeningSequence, 0x08397718
.global gPositionedSequence
.set gPositionedSequence, 0x08397760
.global gStageSequence
.set gStageSequence, 0x083977cc
