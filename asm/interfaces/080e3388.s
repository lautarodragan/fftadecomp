.syntax unified
.thumb
.global CleanupDefinitionInputs
.thumb_set CleanupDefinitionInputs, 0x080d38b5
.global ComputeRecordCenter
.thumb_set ComputeRecordCenter, 0x080dc225
.global CreateAuxiliaryTask
.thumb_set CreateAuxiliaryTask, 0x080d3e9d
.global CreateManagedTaskChild
.thumb_set CreateManagedTaskChild, 0x080d7a71
.global CreatePositionedTask
.thumb_set CreatePositionedTask, 0x080d6099
.global CreateSequenceStage
.thumb_set CreateSequenceStage, 0x080dfd8d
.global ExtractFirstControlBits
.thumb_set ExtractFirstControlBits, 0x08003a75
.global ExtractSecondControlBits
.thumb_set ExtractSecondControlBits, 0x08003a81
.global PollAuxiliary
.thumb_set PollAuxiliary, 0x080d3f09
.global PollManagedTaskChild
.thumb_set PollManagedTaskChild, 0x080d7abd
.global PollPositioned
.thumb_set PollPositioned, 0x080d6135
.global PollRecordLayer
.thumb_set PollRecordLayer, 0x080dba5d
.global ProjectRecordPosition
.thumb_set ProjectRecordPosition, 0x080dbdc9
.global ReadDisplayMaskWord
.thumb_set ReadDisplayMaskWord, 0x080035a9
.global ReadRecordPhaseStatus
.thumb_set ReadRecordPhaseStatus, 0x080de489
.global RefreshRecordDirection
.thumb_set RefreshRecordDirection, 0x080de269
.global SetDisplayGroupA
.thumb_set SetDisplayGroupA, 0x080034b9
.global SetDisplayGroupB
.thumb_set SetDisplayGroupB, 0x08003509
.global SetDisplayGroupC
.thumb_set SetDisplayGroupC, 0x08003559
.global SetRecordFlag
.thumb_set SetRecordFlag, 0x080dbeb5
.global StartRecordLayerTask
.thumb_set StartRecordLayerTask, 0x080dc1e9
.global gDisplayControl
.set gDisplayControl, 0x03000940
.global gFirstAuxiliary
.set gFirstAuxiliary, 0x083960f8
.global gOpeningDescriptor
.set gOpeningDescriptor, 0x083960a8
.global gPositionedSequences
.set gPositionedSequences, 0x083960f0
.global gSecondAuxiliary
.set gSecondAuxiliary, 0x08396102
.global gStage
.set gStage, 0x0839610c
