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
.global sTimerNum
.set sTimerNum, 0x03005e40
.global sTimerCount
.set sTimerCount, 0x03005e42
.global gTimerReg
.set gTimerReg, 0x03005e44
.global gSavedIme
.set gSavedIme, 0x03005e48
