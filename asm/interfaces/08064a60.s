.syntax unified
.thumb
.global InvokeControllerCallback
.thumb_set InvokeControllerCallback, 0x08142249
.global PrepareSaveSlot
.thumb_set PrepareSaveSlot, 0x0813b0d5
.global SetGameFlagInBuffer
.thumb_set SetGameFlagInBuffer, 0x080c960d
.global controller
.set controller, 0x0200f450
.global copy_options
.set copy_options, 0x0836d4bc
.global live_save
.set live_save, 0x02000000
.global snapshot_save
.set snapshot_save, 0x02003cb0
