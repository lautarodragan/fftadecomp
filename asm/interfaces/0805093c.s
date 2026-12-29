.syntax unified
.thumb
.global CanShiftSelection
.thumb_set CanShiftSelection, 0x08017a91
.global GetDataEndRaw
.thumb_set GetDataEndRaw, 0x08017be9
.global GetVisibleCount
.thumb_set GetVisibleCount, 0x08017b51
.global MarkMenuRow
.thumb_set MarkMenuRow, 0x08050bf1
.global MoveMenuCursor
.thumb_set MoveMenuCursor, 0x08050a8d
.global MoveMenuPage
.thumb_set MoveMenuPage, 0x08050af5
.global QueryClampedRow
.thumb_set QueryClampedRow, 0x08017b69
.global RequestMenuFeedback
.thumb_set RequestMenuFeedback, 0x08141541
.global ResetInputRepeat
.thumb_set ResetInputRepeat, 0x080023d1
.global gInputState
.set gInputState, 0x03000000
