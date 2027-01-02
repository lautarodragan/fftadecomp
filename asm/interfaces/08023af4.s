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
.global ContextRules
.set ContextRules, 0x08563a70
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
.global PaletteDestination
.set PaletteDestination, 0x030039f8
.global PollMissionChoice
.thumb_set PollMissionChoice, 0x08023dbd
.global ReadSaveByte
.thumb_set ReadSaveByte, 0x080c95a9
.global ReleasePoolAllocation
.thumb_set ReleasePoolAllocation, 0x08022855
.global SetRegistryFlagFromZero
.thumb_set SetRegistryFlagFromZero, 0x0809a261
.global TransitionReady
.thumb_set TransitionReady, 0x080a9589
