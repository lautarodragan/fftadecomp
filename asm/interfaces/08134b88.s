.syntax unified
.thumb
.global AcceptAbilityRule
.thumb_set AcceptAbilityRule, 0x81343c9
.global ApplyAbilityRule
.thumb_set ApplyAbilityRule, 0x8134afd
.global ClearRuleCandidate
.set ClearRuleCandidate, 0x836d4b8
.global CountActions
.thumb_set CountActions, 0x80a88e1
.global CountTargetRows
.thumb_set CountTargetRows, 0x80a8831
.global EffectPredicate
.thumb_set EffectPredicate, 0x8130fbd
.global GetAction
.thumb_set GetAction, 0x80a88ed
.global GetActionHeader
.thumb_set GetActionHeader, 0x80a880d
.global GetTargetRow
.thumb_set GetTargetRow, 0x80a8811
.global InitializeEffect
.thumb_set InitializeEffect, 0x812f2a5
.global KeepHigherPriority
.thumb_set KeepHigherPriority, 0x8134b5d
.global MarkEffectSlot
.thumb_set MarkEffectSlot, 0x812f39d
.global ResolutionPredicate
.thumb_set ResolutionPredicate, 0x8131379
.global SelectEffectSlot
.thumb_set SelectEffectSlot, 0x812f329
.global SetEffectTarget
.thumb_set SetEffectTarget, 0x812f34d
.global gEffectState
.set gEffectState, 0x200f3f0
.global gRuleState
.set gRuleState, 0x2000000
.global gRules
.set gRules, 0x8528f34
