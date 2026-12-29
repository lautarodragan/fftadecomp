.syntax unified
.thumb
.global ConfigureMissionRuntime
.thumb_set ConfigureMissionRuntime, 0x08029e49
.global EnumerateMissionOperations
.thumb_set EnumerateMissionOperations, 0x080d0591
.global OpenMissionChooser
.thumb_set OpenMissionChooser, 0x0805f44d
.global ResetSelectedMission
.thumb_set ResetSelectedMission, 0x0805dd65
.global SetMissionChooserEntries
.thumb_set SetMissionChooserEntries, 0x0805f541
.global SetMissionDisplayOptions
.thumb_set SetMissionDisplayOptions, 0x0802a2c1
.global gMissionOperation
.set gMissionOperation, 0x0200f448
.global gMissionRuntime
.set gMissionRuntime, 0x030008b0
.global gMissionSave
.set gMissionSave, 0x02000000
