.syntax unified
.thumb
.global CanUseCurrentContent
.thumb_set CanUseCurrentContent, 0x080ced5d
.global LookupCodeText
.thumb_set LookupCodeText, 0x08009a25
.global ReadSaveByte
.thumb_set ReadSaveByte, 0x080c95a9
.global RemapCode
.thumb_set RemapCode, 0x08009a91
.global gEwramTextState
.set gEwramTextState, 0x02000000
.global gFixedTextPointers
.set gFixedTextPointers, 0x0836d678
.global gMissionTextContext
.set gMissionTextContext, 0x020020d0
