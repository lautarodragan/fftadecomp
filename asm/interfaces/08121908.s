.syntax unified
.thumb
.global ApplyQueuedSceneState
.thumb_set ApplyQueuedSceneState, 0x08121a49
.global ClearContentFlag21F
.thumb_set ClearContentFlag21F, 0x08009ff9
.global ClearSceneHandles
.thumb_set ClearSceneHandles, 0x08121f81
.global CopySaveHalfword2194To2192AndSetFlag21F
.thumb_set CopySaveHalfword2194To2192AndSetFlag21F, 0x08009fd1
.global CreateScenePool
.thumb_set CreateScenePool, 0x08121e49
.global CreateSceneScriptTask
.thumb_set CreateSceneScriptTask, 0x0812237d
.global DestroyScenePool
.thumb_set DestroyScenePool, 0x08121e75
.global DestroySceneState
.thumb_set DestroySceneState, 0x08121ef1
.global GetContentFlag21F
.thumb_set GetContentFlag21F, 0x08009fbd
.global InitializeSceneState
.thumb_set InitializeSceneState, 0x08121e9d
.global PollSceneRecordHandle
.thumb_set PollSceneRecordHandle, 0x08121c39
.global ReleaseSceneRecordHandle
.thumb_set ReleaseSceneRecordHandle, 0x08121c19
.global RunSceneTaskGroup
.thumb_set RunSceneTaskGroup, 0x08005a25
.global ShiftSceneContentQueue
.thumb_set ShiftSceneContentQueue, 0x08121f39
.global gSceneContentSave
.set gSceneContentSave, 0x02000000
.global gSceneLifecycle
.set gSceneLifecycle, 0x020159cc
.global gSceneSystem
.set gSceneSystem, 0x0200f390
.global func_08009FF8
.thumb_set func_08009FF8, 0x08009ff9
.global func_08121A48
.thumb_set func_08121A48, 0x08121a49
.global func_08121E74
.thumb_set func_08121E74, 0x08121e75
.global func_08121E9C
.thumb_set func_08121E9C, 0x08121e9d
.global func_0812237C
.thumb_set func_0812237C, 0x0812237d
