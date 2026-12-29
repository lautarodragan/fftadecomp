.syntax unified
.thumb
.global CallbackA
.thumb_set CallbackA, 0x0813c0ed
.global CallbackB
.thumb_set CallbackB, 0x0813db35
.global ChangeMode
.thumb_set ChangeMode, 0x080038c9
.global CheckCompletion
.thumb_set CheckCompletion, 0x0800395d
.global ContinueEvent
.thumb_set ContinueEvent, 0x08009fd1
.global FinishMode
.thumb_set FinishMode, 0x08003919
.global GetGameFlag
.thumb_set GetGameFlag, 0x080c9541
.global InitTask
.thumb_set InitTask, 0x08006a7d
.global PollTask
.thumb_set PollTask, 0x080069f5
.global SetTaskCallback
.thumb_set SetTaskCallback, 0x08006add
.global Setup
.thumb_set Setup, 0x0813c065
.global Teardown
.thumb_set Teardown, 0x0813c0a9
.global TriggerEvent
.thumb_set TriggerEvent, 0x08009afd
.global gLocalFlag
.set gLocalFlag, 0x0300280c
.global gPhase
.set gPhase, 0x0200f390
.global gTask
.set gTask, 0x0200f3a0
.global gTaskData
.set gTaskData, 0x0200f3b8
.global gTaskWork
.set gTaskWork, 0x0200f3b4
