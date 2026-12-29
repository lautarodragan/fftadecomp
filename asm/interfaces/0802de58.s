.syntax unified
.thumb
.global GetBattleContext
.thumb_set GetBattleContext, 0x08096d7d
.global GetContextUnit
.thumb_set GetContextUnit, 0x0809a9c1
.global ReadSaveByte
.thumb_set ReadSaveByte, 0x080c95a9
.global gPrimaryUnits
.set gPrimaryUnits, 0x02000080
.global gSecondaryUnits
.set gSecondaryUnits, 0x02002fc4
