.syntax unified
.thumb
.global CreateAuxiliary
.thumb_set CreateAuxiliary, 0x080d3e9d
.global CreatePalette
.thumb_set CreatePalette, 0x080d4705
.global CreatePositioned
.thumb_set CreatePositioned, 0x080d6099
.global CreateStage
.thumb_set CreateStage, 0x080dfd8d
.global GetLayerMask
.thumb_set GetLayerMask, 0x080035a9
.global LoadPositionedResource
.thumb_set LoadPositionedResource, 0x080d7221
.global PollAuxiliary
.thumb_set PollAuxiliary, 0x080d3f09
.global PollPalettes
.thumb_set PollPalettes, 0x080d48dd
.global PollPositioned
.thumb_set PollPositioned, 0x080d6135
.global gAuxiliary
.set gAuxiliary, 0x0894db6c
.global gDisplayControl
.set gDisplayControl, 0x03000940
.global gPalette7
.set gPalette7, 0x0894b914
.global gPalette8First
.set gPalette8First, 0x0894c528
.global gPalette8Second
.set gPalette8Second, 0x0894c578
.global gPaletteCommon
.set gPaletteCommon, 0x0894b964
.global gPaletteDefault
.set gPaletteDefault, 0x0894c424
.global gPositionSequence
.set gPositionSequence, 0x0839a880
.global gResource
.set gResource, 0x088f4e9c
.global gStage9
.set gStage9, 0x0839a8e0
.global gStageDefault
.set gStageDefault, 0x0839a8d8
