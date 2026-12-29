.syntax unified
.thumb
.global ClearPoolFirstWord
.thumb_set ClearPoolFirstWord, 0x0800718d
.global DestroyGroup
.thumb_set DestroyGroup, 0x08021b55
.global FreeGlobalPoolBytes
.thumb_set FreeGlobalPoolBytes, 0x08022855
.global PrepareUnitTaskTransfer
.thumb_set PrepareUnitTaskTransfer, 0x0802c72d
.global RemoveGroupEntry
.thumb_set RemoveGroupEntry, 0x08021bd5
.global gUnitTaskContext
.set gUnitTaskContext, 0x0200f440
