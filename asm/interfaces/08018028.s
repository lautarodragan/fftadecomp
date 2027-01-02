.syntax unified
.thumb
.global CanUseCurrentContent
.thumb_set CanUseCurrentContent, 0x080ced5d
.global ReadSaveByte
.thumb_set ReadSaveByte, 0x080c95a9
.global gEwramTextState
.set gEwramTextState, 0x02000000
.global gFixedTextPointers
.set gFixedTextPointers, 0x0836d678
