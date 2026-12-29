.syntax unified
.thumb
.global AllocateBuffer
.thumb_set AllocateBuffer, 0x08005b01
.global CopyTrampoline
.thumb_set CopyTrampoline, 0x08142251
.global FillRecords
.thumb_set FillRecords, 0x080d29d5
.global FreeBuffer
.thumb_set FreeBuffer, 0x08005b0d
.global GetGameFlag
.thumb_set GetGameFlag, 0x080c9541
.global SetGameFlag
.thumb_set SetGameFlag, 0x080c9575
.global gContext
.set gContext, 0x0200f454
.global gCopyRoutine
.set gCopyRoutine, 0x0836d4bc
