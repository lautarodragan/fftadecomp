.syntax unified
.thumb
.global ActivateContentEntry
.thumb_set ActivateContentEntry, 0x08009afd
.global AllocateContentEntryBytes
.thumb_set AllocateContentEntryBytes, 0x08137aed
.global AttachContentEntryTask
.thumb_set AttachContentEntryTask, 0x08006add
.global BindContentEntryDisplay
.thumb_set BindContentEntryDisplay, 0x08137b21
.global ConfigureContentEntryTasks
.thumb_set ConfigureContentEntryTasks, 0x08006a7d
.global DestroyContentEntryArena
.thumb_set DestroyContentEntryArena, 0x08137ad1
.global InitializeContentEntryArena
.thumb_set InitializeContentEntryArena, 0x08137a9d
.global ResetContentEntryDisplayControls
.thumb_set ResetContentEntryDisplayControls, 0x0800363d
.global ResetContentEntryTasks
.thumb_set ResetContentEntryTasks, 0x08006b5d
.global RunContentEntryTasks
.thumb_set RunContentEntryTasks, 0x080069f5
.global SetContentEntryMode
.thumb_set SetContentEntryMode, 0x080038c9
.global StepContentEntryChoice
.thumb_set StepContentEntryChoice, 0x08136085
.global gContentEntryAllocation
.set gContentEntryAllocation, 0x0200f3b8
.global gContentEntryCallbacks
.set gContentEntryCallbacks, 0x0200f3c0
.global gContentEntryChildStates
.set gContentEntryChildStates, 0x0200f3bc
.global gContentEntryContinuation
.set gContentEntryContinuation, 0x0200f390
.global gContentEntryDisplayMode
.set gContentEntryDisplayMode, 0x0300284c
.global gContentEntryTasks
.set gContentEntryTasks, 0x0200f3a0
