.syntax unified
.thumb
.global CalculateSaveImageChecksum
.thumb_set CalculateSaveImageChecksum, 0x0813adf1
.global GetSlotSectors
.thumb_set GetSlotSectors, 0x0813b061
.global LastReadSaveSlot
.set LastReadSaveSlot, 0x030009cc
.global MemDiff
.thumb_set MemDiff, 0x081443b1
.global ReadFlashSector
.thumb_set ReadFlashSector, 0x08141b15
.global SaveSignature
.set SaveSignature, 0x08149ff8
.global SaveStorageDevice
.set SaveStorageDevice, 0x0200f370
