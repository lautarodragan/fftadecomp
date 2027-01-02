.syntax unified
.thumb
.global ApplyQueuedSceneState
.thumb_set ApplyQueuedSceneState, 0x08121a49
.global ClearSceneHandles
.thumb_set ClearSceneHandles, 0x08121f81
.global CreateScenePool
.thumb_set CreateScenePool, 0x08121e49
.global CreateSceneScriptTask
.thumb_set CreateSceneScriptTask, 0x0812237d
.global DestroyScenePool
.thumb_set DestroyScenePool, 0x08121e75
.global DestroySceneState
.thumb_set DestroySceneState, 0x08121ef1
.global InitializeSceneState
.thumb_set InitializeSceneState, 0x08121e9d
.global PollSceneRecordHandle
.thumb_set PollSceneRecordHandle, 0x08121c39
.global ReleaseSceneRecordHandle
.thumb_set ReleaseSceneRecordHandle, 0x08121c19
.global ShiftSceneContentQueue
.thumb_set ShiftSceneContentQueue, 0x08121f39
.global gSceneContentSave
.set gSceneContentSave, 0x02000000
.global gSceneLifecycle
.set gSceneLifecycle, 0x020159cc
.global func_08121A48
.thumb_set func_08121A48, 0x08121a49
.global func_08121E74
.thumb_set func_08121E74, 0x08121e75
.global func_08121E9C
.thumb_set func_08121E9C, 0x08121e9d
.global func_0812237C
.thumb_set func_0812237C, 0x0812237d
