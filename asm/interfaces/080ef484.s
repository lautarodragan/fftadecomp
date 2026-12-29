.syntax unified
.thumb
.global AdvanceInterpolation
.thumb_set AdvanceInterpolation, 0x080e064d
.global BeginInterpolation
.thumb_set BeginInterpolation, 0x080e0609
.global ConfigureResource
.thumb_set ConfigureResource, 0x080d49fd
.global CreateAuxiliary
.thumb_set CreateAuxiliary, 0x080d3e9d
.global CreateResource
.thumb_set CreateResource, 0x080d4b65
.global CreateScanlineTask
.thumb_set CreateScanlineTask, 0x080d9915
.global CreateStage
.thumb_set CreateStage, 0x080dfd8d
.global GetLayerMask
.thumb_set GetLayerMask, 0x080035a9
.global GetScanlineBuffer
.thumb_set GetScanlineBuffer, 0x080d996d
.global InterpolationFinished
.thumb_set InterpolationFinished, 0x080e0691
.global PollAuxiliary
.thumb_set PollAuxiliary, 0x080d3f09
.global PollResource
.thumb_set PollResource, 0x080d4d2d
.global PollScanline
.thumb_set PollScanline, 0x080d9b65
.global ReadResourcePosition
.thumb_set ReadResourcePosition, 0x080d499d
.global SetLayerPosition
.thumb_set SetLayerPosition, 0x0800bc09
.global SetScanlineFlagFour
.thumb_set SetScanlineFlagFour, 0x080d9ba9
.global gAuxiliary
.set gAuxiliary, 0x0894d804
.global gDisplayControl
.set gDisplayControl, 0x03000940
.global gResource
.set gResource, 0x088ed8cc
.global gStageSequence
.set gStageSequence, 0x08399b2c
