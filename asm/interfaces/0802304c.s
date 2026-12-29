.syntax unified
.thumb
.global ReadMenuMode
.thumb_set ReadMenuMode, 0x080c95a9
.global TriggerMenuTransition
.thumb_set TriggerMenuTransition, 0x08004c41
.global UpdateMenuTransition
.thumb_set UpdateMenuTransition, 0x080c72b1
.global gTransitionGroup
.set gTransitionGroup, 0x03002710
.global gTransitionTimer
.set gTransitionTimer, 0x030028a0
