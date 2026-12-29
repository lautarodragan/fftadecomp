.syntax unified
.thumb
.global AllocateWorkspace
.thumb_set AllocateWorkspace, 0x08022841
.global CallClear
.thumb_set CallClear, 0x0814224d
.global CallCopy
.thumb_set CallCopy, 0x08142251
.global DecodeRecordData
.thumb_set DecodeRecordData, 0x0800543d
.global GetRecordByteSource
.thumb_set GetRecordByteSource, 0x080cbabd
.global QueueRecordTransfer
.thumb_set QueueRecordTransfer, 0x08000a99
.global gClearRoutine
.set gClearRoutine, 0x0836d4b8
.global gCopyRoutine
.set gCopyRoutine, 0x0836d4bc
.global gCurrentRecordBytes
.set gCurrentRecordBytes, 0x03003b20
.global gPackedRecordData
.set gPackedRecordData, 0x083c3454
.global gRecordBank
.set gRecordBank, 0x0841ccb8
.global gRecordMetadata
.set gRecordMetadata, 0x08420774
