.syntax unified
.thumb
.global ClearLegResourceFlag
.thumb_set ClearLegResourceFlag, 0x08011199
.global CreateLegAuxiliary
.thumb_set CreateLegAuxiliary, 0x080dfd8d
.global CreateLegResource
.thumb_set CreateLegResource, 0x080d5dd5
.global CreatePointTransition
.thumb_set CreatePointTransition, 0x080d6285
.global GetDeltaAngle
.thumb_set GetDeltaAngle, 0x08141861
.global IsTransitionComplete
.thumb_set IsTransitionComplete, 0x080d6479
.global IsTransitionReady
.thumb_set IsTransitionReady, 0x080d63c9
.global PollLegResource
.thumb_set PollLegResource, 0x08011485
.global PollTransition
.thumb_set PollTransition, 0x080d6531
.global RemoveLegResource
.thumb_set RemoveLegResource, 0x08011429
.global RequestTransitionAdvance
.thumb_set RequestTransitionAdvance, 0x080d5c21
.global SetLegAnimation
.thumb_set SetLegAnimation, 0x08011015
.global SetLegHidden
.thumb_set SetLegHidden, 0x0801115d
.global SetLegOption
.thumb_set SetLegOption, 0x08011119
.global SetLegSecondaryOption
.thumb_set SetLegSecondaryOption, 0x08011121
.global gLegAnimations
.set gLegAnimations, 0x0839f294
.global gLegAuxiliarySequence
.set gLegAuxiliarySequence, 0x0839f26c
.global gLegOptions
.set gLegOptions, 0x0839f2a4
.global gLegPrimaryDefinition
.set gLegPrimaryDefinition, 0x08502a10
.global gLegSecondaryDefinition
.set gLegSecondaryDefinition, 0x084ff654
.global gLegSecondaryOptions
.set gLegSecondaryOptions, 0x0839f2b4
