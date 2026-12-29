.syntax unified
.thumb
.global ApplyUnitTaskVisualBuffer
.thumb_set ApplyUnitTaskVisualBuffer, 0x0802b5a9
.global CreateTaskNode
.thumb_set CreateTaskNode, 0x08005955
.global InvokeTaskCallback
.thumb_set InvokeTaskCallback, 0x08005c05
.global PrepareUnitTaskDisplay
.thumb_set PrepareUnitTaskDisplay, 0x08022b25
.global PrimaryUnitTask
.thumb_set PrimaryUnitTask, 0x0802d0b1
.global ReadTaskState
.thumb_set ReadTaskState, 0x08005bad
.global SecondaryUnitTask
.thumb_set SecondaryUnitTask, 0x0802d551
.global TakeUnitTaskRingRecord
.thumb_set TakeUnitTaskRingRecord, 0x0802ba09
.global WriteTaskState
.thumb_set WriteTaskState, 0x08005ba9
.global gUnitTaskContext
.set gUnitTaskContext, 0x0200f440
