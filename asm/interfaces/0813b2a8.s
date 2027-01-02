.syntax unified
.thumb
.global EraseFlashSector
.set EraseFlashSector, 0x200f37c
.global gFlashTimerIntrSlot
.set gFlashTimerIntrSlot, 0x30008e8
.global ProgramFlashSector
.set ProgramFlashSector, 0x200f36c
