.syntax unified
.thumb
.global AllocateSnapshot
.thumb_set AllocateSnapshot, 0x08022841
.global CallClear
.thumb_set CallClear, 0x0814224d
.global CallCopy
.thumb_set CallCopy, 0x08142251
.global InitializeOtherHighMode
.thumb_set InitializeOtherHighMode, 0x08090bbd
.global InitializeOtherMode
.thumb_set InitializeOtherMode, 0x08090a81
.global InitializeZeroHighMode
.thumb_set InitializeZeroHighMode, 0x08090e35
.global InitializeZeroMode
.thumb_set InitializeZeroMode, 0x08090cf9
.global gBattleState
.set gBattleState, 0x03000940
.global gClearRoutine
.set gClearRoutine, 0x0836d4b8
.global gCopyRoutine
.set gCopyRoutine, 0x0836d4bc
.global gCurrentCopiedState
.set gCurrentCopiedState, 0x03003860
