.syntax unified
.thumb
.global KeyState
.set KeyState, 0x03000000
.global MissionChoice
.set MissionChoice, 0x020020d0
.global MissionMenu
.set MissionMenu, 0x0200f390
.global RenderDialogRecord
.thumb_set RenderDialogRecord, 0x08011b31
.global RequestDefinitionRoute
.thumb_set RequestDefinitionRoute, 0x08141571
.global RequestFixedDefinition
.thumb_set RequestFixedDefinition, 0x08141541
.global ResetDialogTextState
.thumb_set ResetDialogTextState, 0x08013365
