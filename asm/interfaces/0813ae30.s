.syntax unified
.thumb
.global CompareBytes
.thumb_set CompareBytes, 0x081443b1
.global ReadFlashSector
.thumb_set ReadFlashSector, 0x08141b15
.global gCurrentSaveSlot
.set gCurrentSaveSlot, 0x030009cc
.global gHighestSaveVersion
.set gHighestSaveVersion, 0x03000860
.global gPresentSaveSlots
.set gPresentSaveSlots, 0x030009c8
.global gSaveSectorMap
.set gSaveSectorMap, 0x030027b0
.global gSaveSignature
.set gSaveSignature, 0x08149ff8
