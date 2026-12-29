.syntax unified
.thumb
.global BeginMissionOperation
.thumb_set BeginMissionOperation, 0x0805f4d9
.global CloseMissionMenu
.thumb_set CloseMissionMenu, 0x08013365
.global ConfigureMissionMenuRuntime
.thumb_set ConfigureMissionMenuRuntime, 0x08029e49
.global InitializeMissionMenu
.thumb_set InitializeMissionMenu, 0x08061029
.global InitializeMissionOperation
.thumb_set InitializeMissionOperation, 0x0805d23d
.global OpenMissionMenu
.thumb_set OpenMissionMenu, 0x0805f44d
.global PollMissionMenuOperation
.thumb_set PollMissionMenuOperation, 0x0805f4ad
.global ReadMissionSelectedIndex
.thumb_set ReadMissionSelectedIndex, 0x08060dc5
.global ReadMissionSelectionStatus
.thumb_set ReadMissionSelectionStatus, 0x08060dd5
.global ResetMissionMenuInput
.thumb_set ResetMissionMenuInput, 0x08022b25
.global SetMissionMenuMessage
.thumb_set SetMissionMenuMessage, 0x080610f9
.global WaitMissionMenuPanel
.thumb_set WaitMissionMenuPanel, 0x08011861
.global gMissionKeys
.set gMissionKeys, 0x03000000
.global gMissionMenu
.set gMissionMenu, 0x0200f448
.global gMissionRuntime
.set gMissionRuntime, 0x030008b0
