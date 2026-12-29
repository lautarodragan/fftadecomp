.syntax unified
.thumb
.global ActorActionCallback
.thumb_set ActorActionCallback, 0x080f4a71
.global BuildNeighborCells
.thumb_set BuildNeighborCells, 0x080d8709
.global CellActionCallback
.thumb_set CellActionCallback, 0x080f4c6d
.global CleanupDefinitionInputs
.thumb_set CleanupDefinitionInputs, 0x080d38b5
.global CreateActionTask
.thumb_set CreateActionTask, 0x08005b6d
.global CreateDefinitionEffectTask
.thumb_set CreateDefinitionEffectTask, 0x080e03f9
.global CreateOffsetMotion
.thumb_set CreateOffsetMotion, 0x080dcfe5
.global CreatePaletteTask
.thumb_set CreatePaletteTask, 0x080d4725
.global CreatePositionedDefinitionTask
.thumb_set CreatePositionedDefinitionTask, 0x080d6099
.global CreateRecordPhaseTask
.thumb_set CreateRecordPhaseTask, 0x080ddf69
.global CreateRecordSequence
.thumb_set CreateRecordSequence, 0x080de4f5
.global CreateSequenceStage
.thumb_set CreateSequenceStage, 0x080dfd8d
.global FindRecordAtCell
.thumb_set FindRecordAtCell, 0x080dd6b9
.global GetTargetRecord
.thumb_set GetTargetRecord, 0x080dd4a5
.global LoadDefinitionResource
.thumb_set LoadDefinitionResource, 0x080d45d1
.global PollActorTask
.thumb_set PollActorTask, 0x080e051d
.global PollDefinitionEffect
.thumb_set PollDefinitionEffect, 0x080e05dd
.global PollDefinitionGroup
.thumb_set PollDefinitionGroup, 0x080e0571
.global PollPalette
.thumb_set PollPalette, 0x080d4775
.global PollPositionedDefinitionTask
.thumb_set PollPositionedDefinitionTask, 0x080d6135
.global PollRecordHandles
.thumb_set PollRecordHandles, 0x080de1f1
.global PollRecordMotion
.thumb_set PollRecordMotion, 0x080dba5d
.global ProjectRecordPosition
.thumb_set ProjectRecordPosition, 0x080dbdc9
.global ReadActorTargetCount
.thumb_set ReadActorTargetCount, 0x080d8859
.global ReadCellEligibility
.thumb_set ReadCellEligibility, 0x080d8d09
.global ReadRecordTileCoordinates
.thumb_set ReadRecordTileCoordinates, 0x080dbd79
.global RefreshRecordDirection
.thumb_set RefreshRecordDirection, 0x080de269
.global SelectRecordFlag
.thumb_set SelectRecordFlag, 0x080de3bd
.global StopRecordMotion
.thumb_set StopRecordMotion, 0x080dba51
.global gOffsetMotion
.set gOffsetMotion, 0x0839b22c
.global gOpening
.set gOpening, 0x0839b1f0
.global gPalette
.set gPalette, 0x0894a9c8
.global gPositionSequence
.set gPositionSequence, 0x0839b214
.global gRecordPhase
.set gRecordPhase, 0x0839b240
.global gRecordSequence
.set gRecordSequence, 0x0839b244
.global gResource
.set gResource, 0x088eaa30
.global gStageFirst
.set gStageFirst, 0x0839b248
.global gStageMode0
.set gStageMode0, 0x0839b250
.global gStageMode1
.set gStageMode1, 0x0839b258
.global gStageMode2
.set gStageMode2, 0x0839b268
