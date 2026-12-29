.syntax unified
.thumb
.global Check8280
.thumb_set Check8280, 0x080c8281
.global Check8348
.thumb_set Check8348, 0x080c8349
.global Check8364
.thumb_set Check8364, 0x080c8365
.global CheckD92C
.thumb_set CheckD92C, 0x080cd92d
.global CheckOption
.thumb_set CheckOption, 0x080ced5d
.global FindUnit
.thumb_set FindUnit, 0x080c83cd
.global GetGameFlag
.thumb_set GetGameFlag, 0x080c9541
.global SetGameFlag
.thumb_set SetGameFlag, 0x080c9575
.global TriggerEvent
.thumb_set TriggerEvent, 0x08009afd
.global gGame
.set gGame, 0x02000000
.global gUnits
.set gUnits, 0x02000080
