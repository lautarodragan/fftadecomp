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
.global gFlashNumRemainingBytes
.set gFlashNumRemainingBytes, 0x0200f374
.global EraseFlashChip
.set EraseFlashChip, 0x0200f378
.global EraseFlashSector
.set EraseFlashSector, 0x0200f37c
.global gFlashMaxTime
.set gFlashMaxTime, 0x0200f380
.global gSetup512KInfos
.set gSetup512KInfos, 0x0836ce38
