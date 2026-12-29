.syntax unified
.thumb
.global AllocateSnapshot
.thumb_set AllocateSnapshot, 0x08022841
.global CallClear
.thumb_set CallClear, 0x0814224d
.global CallCopy
.thumb_set CallCopy, 0x08142251
.global GetPaletteBank
.thumb_set GetPaletteBank, 0x080cbabd
.global LoadSnapshotContent
.thumb_set LoadSnapshotContent, 0x08005319
.global StageDmaChannelTransfer
.thumb_set StageDmaChannelTransfer, 0x08000d49
.global gBattleState
.set gBattleState, 0x03000940
.global gCategoryFivePhaseTable
.set gCategoryFivePhaseTable, 0x08394096
.global gClearRoutine
.set gClearRoutine, 0x0836d4b8
.global gCopyRoutine
.set gCopyRoutine, 0x0836d4bc
.global gDefaultPhaseTable
.set gDefaultPhaseTable, 0x08394088
.global gPaletteDestination
.set gPaletteDestination, 0x03003920
.global gSequenceMetadata
.set gSequenceMetadata, 0x08394070
.global gSequenceSources
.set gSequenceSources, 0x08394058
.global gSnapshotContentBank
.set gSnapshotContentBank, 0x083c1834
.global gTransferState
.set gTransferState, 0x030008b0
