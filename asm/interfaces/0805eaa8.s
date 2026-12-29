.syntax unified
.thumb
.global AdvanceMissionChoice
.thumb_set AdvanceMissionChoice, 0x0805e865
.global AdvanceMissionCommit
.thumb_set AdvanceMissionCommit, 0x0805ea0d
.global AdvanceMissionDetail
.thumb_set AdvanceMissionDetail, 0x0805e925
.global AdvanceMode5
.thumb_set AdvanceMode5, 0x0805e355
.global AdvanceMode6
.thumb_set AdvanceMode6, 0x0805e5c1
.global AdvanceSelection
.thumb_set AdvanceSelection, 0x0805d4ed
.global AssignMission
.thumb_set AssignMission, 0x080d0b49
.global CloseMessage
.thumb_set CloseMessage, 0x08013365
.global DrawMissionPane
.thumb_set DrawMissionPane, 0x08029e49
.global ForgetMission
.thumb_set ForgetMission, 0x0805d13d
.global GetConfirmation
.thumb_set GetConfirmation, 0x08013381
.global GetPanelMode
.thumb_set GetPanelMode, 0x08060de1
.global HandleSelection
.thumb_set HandleSelection, 0x0805daa9
.global InitializeMissionChoice
.thumb_set InitializeMissionChoice, 0x0805e799
.global NextSpecialMission
.thumb_set NextSpecialMission, 0x080d2d55
.global PollMessage
.thumb_set PollMessage, 0x08011861
.global PollPanel
.thumb_set PollPanel, 0x0805f4ad
.global PollSelection
.thumb_set PollSelection, 0x0805da11
.global PopulatePanel
.thumb_set PopulatePanel, 0x0805f541
.global RememberMission
.thumb_set RememberMission, 0x0805d109
.global RemoveMission
.thumb_set RemoveMission, 0x080d0ed5
.global ResetPane
.thumb_set ResetPane, 0x0802a2c1
.global SelectContinuation
.thumb_set SelectContinuation, 0x0805df95
.global SetGameFlag
.thumb_set SetGameFlag, 0x080c9575
.global SetMessageRoot
.thumb_set SetMessageRoot, 0x08013391
.global SetPanelMode
.thumb_set SetPanelMode, 0x0805f44d
.global SetPanelRequest
.thumb_set SetPanelRequest, 0x08060ded
.global ShowContextMessage
.thumb_set ShowContextMessage, 0x08061519
.global ShowMessage
.thumb_set ShowMessage, 0x080610f9
.global ShowRootMessage
.thumb_set ShowRootMessage, 0x08061029
.global UpdateSelection
.thumb_set UpdateSelection, 0x0805d949
.global keys
.set keys, 0x03000000
.global mission_context
.set mission_context, 0x020020d0
.global mission_display
.set mission_display, 0x030008b0
.global mission_root
.set mission_root, 0x0200f448
.global mission_save
.set mission_save, 0x02000000
