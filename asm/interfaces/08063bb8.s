.syntax unified
.thumb
.global CloseDialog
.thumb_set CloseDialog, 0x08013365
.global PollDialog
.thumb_set PollDialog, 0x08011861
.global ReadDialogResult
.thumb_set ReadDialogResult, 0x08013381
.global gGame
.set gGame, 0x02000000
.global gSelection
.set gSelection, 0x0200f450
