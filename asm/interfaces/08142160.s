.syntax unified
.thumb
.global gFlashTimeoutFlag
.set gFlashTimeoutFlag, 0x0200f360
.global PollFlashStatus
.set PollFlashStatus, 0x0200f364
.global WaitForFlashWrite
.set WaitForFlashWrite, 0x0200f368
.global ProgramFlashSector
.set ProgramFlashSector, 0x0200f36c
.global gFlash
.set gFlash, 0x0200f370
.global gFlashNumRemainingBytes
.set gFlashNumRemainingBytes, 0x0200f374
.global EraseFlashChip
.set EraseFlashChip, 0x0200f378
.global EraseFlashSector
.set EraseFlashSector, 0x0200f37c
.global gFlashMaxTime
.set gFlashMaxTime, 0x0200f380
.global SetReadFlash1
.thumb_set SetReadFlash1, 0x08141ab1
.global EraseFlashSector_LE
.thumb_set EraseFlashSector_LE, 0x08141f2d
.global ProgramByte
.thumb_set ProgramByte, 0x08141fc9
