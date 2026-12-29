.syntax unified
.thumb
.global AttachAbilityChoiceCallback
.thumb_set AttachAbilityChoiceCallback, 0x08006add
.global BeginAbilityWindowOperation
.thumb_set BeginAbilityWindowOperation, 0x0808a605
.global PrepareAbilityCategory
.thumb_set PrepareAbilityCategory, 0x0807d96d
.global ResetAbilitySelectionDisplay
.thumb_set ResetAbilitySelectionDisplay, 0x0807b859
.global StepAbilityCategoryChoices
.thumb_set StepAbilityCategoryChoices, 0x0807c7e9
.global gAbilityChoiceTasks
.set gAbilityChoiceTasks, 0x03002730
.global gAbilitySelection
.set gAbilitySelection, 0x03002818
.global gAbilitySelectionWindows
.set gAbilitySelectionWindows, 0x030009e0
.global gAbilityWaitContinuation
.set gAbilityWaitContinuation, 0x0200f23a
.global gAbilityWaitWindowIndex
.set gAbilityWaitWindowIndex, 0x0200f23b
