.syntax unified
.thumb
.global ClearMenuRow
.thumb_set ClearMenuRow, 0x08013a89
.global DrawText
.thumb_set DrawText, 0x08015111
.global PrepareRowBuffer
.thumb_set PrepareRowBuffer, 0x08050735
.global ResolveMenuRowTile
.thumb_set ResolveMenuRowTile, 0x08017b9d
.global ResolveMenuSelection
.thumb_set ResolveMenuSelection, 0x08017b69
.global ResolveRowCaption
.thumb_set ResolveRowCaption, 0x0805064d
.global gDisplayControl
.set gDisplayControl, 0x030008b0
