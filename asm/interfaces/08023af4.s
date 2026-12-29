.syntax unified
.thumb
.global AllocatePoolBytes
.thumb_set AllocatePoolBytes, 0x08022841
.global BeginMissionModal
.thumb_set BeginMissionModal, 0x08022a05
.global BeginTransition
.thumb_set BeginTransition, 0x080a9549
.global ChangeSceneMode
.thumb_set ChangeSceneMode, 0x0802292d
.global ChoiceCursorFirst
.set ChoiceCursorFirst, 0x0851ba72
.global ChoiceCursorSecond
.set ChoiceCursorSecond, 0x0851ba7a
.global ClearBytes
.set ClearBytes, 0x0836d4b8
.global ContextRules
.set ContextRules, 0x08563a70
.global CopyBytes
.set CopyBytes, 0x0836d4bc
.global DrawMissionIndicators
.thumb_set DrawMissionIndicators, 0x08023e89
.global FindLiveMissionRecord
.thumb_set FindLiveMissionRecord, 0x080d2de1
.global FinishMissionModal
.thumb_set FinishMissionModal, 0x0802317d
.global GameState
.set GameState, 0x02000000
.global GetConsumerContext
.thumb_set GetConsumerContext, 0x08096d7d
.global GetSelectionPalette
.thumb_set GetSelectionPalette, 0x080cba85
.global InitializeDialog
.thumb_set InitializeDialog, 0x0801174d
.global MissionHead
.set MissionHead, 0x020020d0
.global MissionMenu
.set MissionMenu, 0x0200f390
.global PaletteDestination
.set PaletteDestination, 0x030039f8
.global PollDialog
.thumb_set PollDialog, 0x08011861
.global PollMissionChoice
.thumb_set PollMissionChoice, 0x08023dbd
.global ReadSaveByte
.thumb_set ReadSaveByte, 0x080c95a9
.global ReleasePoolAllocation
.thumb_set ReleasePoolAllocation, 0x08022855
.global SetPairCursor
.thumb_set SetPairCursor, 0x08017fa9
.global SetRegistryFlagFromZero
.thumb_set SetRegistryFlagFromZero, 0x0809a261
.global TextLayer
.set TextLayer, 0x03000990
.global TileLayer
.set TileLayer, 0x030008b0
.global TransitionReady
.thumb_set TransitionReady, 0x080a9589
