.syntax unified
.thumb
.global CalculateMissionCost
.thumb_set CalculateMissionCost, 0x080cec79
.global CollectEligibleUnits
.thumb_set CollectEligibleUnits, 0x080611f1
.global CollectUnlinkedStatusRecords
.thumb_set CollectUnlinkedStatusRecords, 0x080612c9
.global FindStatusRecordForItem
.thumb_set FindStatusRecordForItem, 0x0805dd0d
.global QueryNextMissionState
.thumb_set QueryNextMissionState, 0x0805d1c1
.global ResetSelectionPair
.thumb_set ResetSelectionPair, 0x08060ded
.global gMissionClearEntry
.set gMissionClearEntry, 0x0836d4b8
.global gMissionController
.set gMissionController, 0x0200f448
.global gMissionDataBase
.set gMissionDataBase, 0x02000000
.global gMissionMessage
.set gMissionMessage, 0x020020d0
