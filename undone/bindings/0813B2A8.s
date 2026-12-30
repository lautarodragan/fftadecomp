.syntax unified
.thumb
.global EraseFlashTarget
.set EraseFlashTarget, 0x200f37c
.global ProgramFlashTarget
.set ProgramFlashTarget, 0x200f36c
.global RefreshSaveSectorMap
.thumb_set RefreshSaveSectorMap, 0x813ae31
.global SaveFlashState
.set SaveFlashState, 0x30008e8
.global SaveSequence
.set SaveSequence, 0x3000860
.global CalculateSaveImageChecksum
.thumb_set CalculateSaveImageChecksum, 0x813adf1
.global CollectSaveSectorCandidates
.thumb_set CollectSaveSectorCandidates, 0x813af99
.global InitializeSaveFlash
.thumb_set InitializeSaveFlash, 0x8141985
.global SaveSignature
.set SaveSignature, 0x8149ff8
.global SaveStorageDevice
.set SaveStorageDevice, 0x200f370
.global VerifyFlashSector
.thumb_set VerifyFlashSector, 0x8141be1
