.syntax unified
.thumb
.global CopyChoiceUnit
.thumb_set CopyChoiceUnit, 0x081443fd
.global CpuSetChoice
.thumb_set CpuSetChoice, 0x0814186d
.global EnumerateUnitChoices
.thumb_set EnumerateUnitChoices, 0x080c8ebd
.global GetChoicePalette
.thumb_set GetChoicePalette, 0x080cba15
.global LoadChoiceGraphic
.thumb_set LoadChoiceGraphic, 0x080cb9e1
.global LocateChoiceLayer
.thumb_set LocateChoiceLayer, 0x0808b8e5
.global PlayChoiceSound
.thumb_set PlayChoiceSound, 0x08141541
.global PollChoiceInput
.thumb_set PollChoiceInput, 0x08083fb1
.global PrepareChoiceDisplay
.thumb_set PrepareChoiceDisplay, 0x0807c28d
.global QueryChoiceField
.thumb_set QueryChoiceField, 0x08089d65
.global RefreshChoicePresentation
.thumb_set RefreshChoicePresentation, 0x0807b859
.global ResetChoicePresentation
.thumb_set ResetChoicePresentation, 0x0807ba3d
.global SetChoiceLayerGraphic
.thumb_set SetChoiceLayerGraphic, 0x0808b80d
.global SetChoiceLayerSpan
.thumb_set SetChoiceLayerSpan, 0x0808b859
.global SetChoiceLayerState
.thumb_set SetChoiceLayerState, 0x0808a605
.global SetChoicePresentation
.thumb_set SetChoicePresentation, 0x0807b929
.global SetChoicePresentationDelay
.thumb_set SetChoicePresentationDelay, 0x0807c145
.global UpdateChoiceDisplay
.thumb_set UpdateChoiceDisplay, 0x0808136d
.global gChoiceGraphicBuffer
.set gChoiceGraphicBuffer, 0x02003cb0
.global gChoiceNextState
.set gChoiceNextState, 0x0200f233
.global gChoiceRuntimeSlot
.set gChoiceRuntimeSlot, 0x0200f234
.global gChoiceVram
.set gChoiceVram, 0x0600c560
.global gUnitChoiceContext
.set gUnitChoiceContext, 0x03002818
.global gUnitChoiceRuntime
.set gUnitChoiceRuntime, 0x030009e0
.global gUnitChoiceRuntimeRecords
.set gUnitChoiceRuntimeRecords, 0x030009e0
