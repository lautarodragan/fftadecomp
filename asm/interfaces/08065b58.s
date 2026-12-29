.syntax unified
.thumb
.global AllocateChoiceWork
.thumb_set AllocateChoiceWork, 0x08005b29
.global ClearChoiceViewport
.thumb_set ClearChoiceViewport, 0x0802a2c1
.global FreeChoiceWork
.thumb_set FreeChoiceWork, 0x08005b41
.global InitializeDialogContext
.thumb_set InitializeDialogContext, 0x080185c9
.global OpenChoiceDialog
.thumb_set OpenChoiceDialog, 0x08018625
.global PollChoiceDialog
.thumb_set PollChoiceDialog, 0x08018791
.global RequestDefinitionRoute
.thumb_set RequestDefinitionRoute, 0x08141571
.global RequestFixedDefinition
.thumb_set RequestFixedDefinition, 0x08141541
.global SetDialogFlag1
.thumb_set SetDialogFlag1, 0x08018aa9
.global choice_owner
.set choice_owner, 0x0200f454
.global choice_text_bank
.set choice_text_bank, 0x084c3e60
.global dialog_auxiliary
.set dialog_auxiliary, 0x03000990
.global dialog_resource
.set dialog_resource, 0x030008b0
.global message_state
.set message_state, 0x020020d0
