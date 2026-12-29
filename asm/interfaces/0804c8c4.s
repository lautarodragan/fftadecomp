.syntax unified
.thumb
.global AllocateMenuState
.thumb_set AllocateMenuState, 0x0804ca59
.global AttachMenuTask
.thumb_set AttachMenuTask, 0x08006add
.global ClearMenuMemory
.set ClearMenuMemory, 0x0836d4b8
.global ClearMenuTask
.thumb_set ClearMenuTask, 0x08006b8d
.global ConfigureMenuTasks
.thumb_set ConfigureMenuTasks, 0x08006a7d
.global CopyMenuHalfwords
.thumb_set CopyMenuHalfwords, 0x0814186d
.global InitializeMenuPool
.thumb_set InitializeMenuPool, 0x0804ca01
.global gMenuState
.set gMenuState, 0x0201f540
