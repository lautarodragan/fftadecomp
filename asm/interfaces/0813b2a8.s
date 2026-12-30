.syntax unified
.thumb
.global CalculateSaveChecksum
.thumb_set CalculateSaveChecksum, 0x813adf1
.global EraseFlashSector
.set EraseFlashSector, 0x200f37c
.global RefreshSaveSectorMap
.thumb_set RefreshSaveSectorMap, 0x813ae31
.global SetFlashTimerIntr
.thumb_set SetFlashTimerIntr, 0x8141985
.global gFlash
.set gFlash, 0x200f370
.global gFlashTimerIntrSlot
.set gFlashTimerIntrSlot, 0x30008e8
.global gSaveSequence
.set gSaveSequence, 0x3000860
.global ProgramFlashSector
.set ProgramFlashSector, 0x200f36c
.global gSaveSignature
.set gSaveSignature, 0x08149ff8
.global VerifyFlashSector
.thumb_set VerifyFlashSector, 0x08141be1
.global CollectSaveSectorCandidates
.thumb_set CollectSaveSectorCandidates, 0x0813af99
