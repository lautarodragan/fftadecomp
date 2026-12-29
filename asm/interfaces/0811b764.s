.syntax unified
.thumb
.global ConfigureBackgroundRecord
.thumb_set ConfigureBackgroundRecord, 0x080d7221
.global CpuSet
.thumb_set CpuSet, 0x0814186d
.global CreateAuxiliaryTask
.thumb_set CreateAuxiliaryTask, 0x080d3e9d
.global CreateDefinitionObject
.thumb_set CreateDefinitionObject, 0x080d98d5
.global CreateManagedTaskChild
.thumb_set CreateManagedTaskChild, 0x080d7a71
.global CreatePaletteTask
.thumb_set CreatePaletteTask, 0x080d4705
.global PollAuxiliary
.thumb_set PollAuxiliary, 0x080d3f09
.global PollDefinitionObject
.thumb_set PollDefinitionObject, 0x080d9b65
.global PollManagedTaskChild
.thumb_set PollManagedTaskChild, 0x080d7abd
.global PollPalette
.thumb_set PollPalette, 0x080d4775
.global ReadDisplayMaskWord
.thumb_set ReadDisplayMaskWord, 0x080035a9
.global RestoreSceneStage
.thumb_set RestoreSceneStage, 0x080d35d9
.global SetSceneMode
.thumb_set SetSceneMode, 0x080d3ac1
.global gAuxiliarySequence
.set gAuxiliarySequence, 0x0894d69c
.global gDisplayShadow
.set gDisplayShadow, 0x03000940
.global gObjectSequence
.set gObjectSequence, 0x083a6acc
.global gOpeningDescriptor
.set gOpeningDescriptor, 0x083a6ab4
.global gPaletteSequence
.set gPaletteSequence, 0x0894c770
.global gPaletteShadow
.set gPaletteShadow, 0x03003920
.global gPositionRecord
.set gPositionRecord, 0x088f4d34
