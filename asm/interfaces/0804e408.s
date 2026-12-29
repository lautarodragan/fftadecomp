.syntax unified
.thumb
.global ExitMessagePanel
.thumb_set ExitMessagePanel, 0x08050de9
.global InitializeMessageMenu
.thumb_set InitializeMessageMenu, 0x0804ed6d
.global QueryMessageContinue
.thumb_set QueryMessageContinue, 0x0804ef91
.global QueryMessageExit
.thumb_set QueryMessageExit, 0x08050e15
.global RefreshMessageSelection
.thumb_set RefreshMessageSelection, 0x08050e1d
.global ResetMessageMenu
.thumb_set ResetMessageMenu, 0x0804f061
.global RestoreMessageMenu
.thumb_set RestoreMessageMenu, 0x08050e29
.global TickMessageMenu
.thumb_set TickMessageMenu, 0x0804f371
.global UpdateMessageInput
.thumb_set UpdateMessageInput, 0x0804f14d
.global WaitMessageMenu
.thumb_set WaitMessageMenu, 0x0804ef69
.global WaitMessageTransition
.thumb_set WaitMessageTransition, 0x0804f0f5
.global gMessageMenuRoot
.set gMessageMenuRoot, 0x0201f548
